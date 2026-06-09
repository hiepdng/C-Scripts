#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
   Hiep, 01/12/2017

   catcols: .Copy an old file to a new file, while keeping only cols specified by users.
            .Columns are space separated.

   To compile: cc -o catcols catcols.c

   Usage: 
   catcols  outfile  infile1:2,3  infile2:1,3,4 ...
	 catcols  outfile  infile1:2,3  infile2 infile3 ...

   Where outfile: is the new file created
         intfile: .infile:col,col,col...
                  .if no col is specified, all cols will be included.


   Note: .The program will skip/ignore any column that is not existed.
         .The order of columns in the <outfile> is the same as the order of
          cols you specified.
*/


int main ( int argc, char *argv[] ) {
	FILE * infile[argc-2];
	FILE * outfile;
	char * line = NULL;
	char * word = NULL;
	size_t len = 0;
	ssize_t bytes_read;
	char ***array;
	int num_infiles, num_cols=0, maxstring=0; //numner of infiles, number of cols, max string length
	int i, j;
	int array_max_col[argc-2]; // number of cols specified for each infile
	int line_number=1;



	//checking error
	if (argc <= 2) {
		printf ("\nUsage:\n");
		printf ("catcols  outfile  infile1:2,3  infile2:1,3,4 ... \n");
	  printf ("catcols  outfile  infile1:2,3  infile2 infile3 ... \n");
		printf ("Where outfile: the new file created\n");
		printf ("      intfile: .infile:col,col,col...\n");
		printf ("               .if no col is specified, all cols of that infile will be included.\n\n");
		exit(1);
	}

	if (strcmp (argv[1], argv[2]) == 0) {
		printf ("\n%s Error:\n", argv[0]);
		printf ("Infile should not be the same as outfile.\n\n");
		exit (1);
	}
	if (!(outfile = fopen(argv[1], "w"))) {
		printf ("\n%s Error:\n", argv[0]);
		printf ("Cannot create \"%s\" file.\n\n", argv[1]);
		exit (1);
	}

	//find max string length of cols and find max number of cols
	for (i=2; i<argc; i++) {
		char * temp;
		temp = malloc((strlen(argv[i]) +1) * sizeof(char));
		strcpy (temp, argv[i]);
		word = strtok(temp, ":");         //word=infilename
		int col_count=0;
		num_cols=0;
		word = strtok(NULL, ",");         //word=col number
		while( word != NULL ){
			//val = atoi(word);               //convert string to int
			if (maxstring < strlen(word)) { //find max string length of cols
				maxstring = strlen(word);
			}
			word = strtok(NULL, ",");
			col_count++;
		}
		if (num_cols < col_count) { //find max number of cols
			num_cols = col_count;
		}
		array_max_col[i-2]=num_cols;
	}







	//Request memory for the array
	array=(char***)malloc((argc-2) * sizeof(char**));    //this is for number of infiles
	for (i=0; i<argc-2; i++) {
		array[i]=(char**)malloc(array_max_col[i]*sizeof(char*));   //this is for cols, including infilename
		for (j=1; j<=array_max_col[i]; j++) {
			array[i][j]=(char*)malloc((maxstring+1)*sizeof(char)); //this is for string
		}
	}


	//open infiles and record cols of each infile to an array
	for (i=0; i<argc-2; i++) {                    //i is an array of infiles 
		//open infiles
		word = strtok(argv[i+2], ":");              //word=infilename
		if (!(infile[i] = fopen(word, "r"))) {
			printf ("\n%s Error:\n", argv[0]);
			printf ("Cannot open \"%s\" file.\n\n", word);
			exit (1);
		}

		j=1;                                        //j is an array of cols
		word = strtok(NULL, ",");                   //word=col number
		while( word != NULL ){
			strcpy (array[i][j], word);
			word = strtok(NULL, ",");
			j++;
		}
	}
	
	//check if all infiles have the same number of lines
	int lines_count[argc-2];
	int ch=0;
	for (i=0; i<argc-2; i++) { 
		lines_count[i]=0;
 		while ((ch = fgetc(infile[i])) != EOF) {
			if (ch == '\n') {
				lines_count[i]++;
			}
		}
		rewind(infile[i]);
	}
	for (i=0; i<argc-2; i++) {
		if (lines_count[0] != lines_count[i]) {
			printf ("\n%s Error:\n", argv[0]);
			printf ("All infiles must have the same number of lines.\n");
			printf ("Exit program...\n\n");
			exit(1);
		}
	}





	//main is here
	while (bytes_read != -1) {
		for (i=0; i<argc-2; i++) {
			bytes_read = getline(&line, &len, infile[i]);
			line[strcspn(line, "\r\n")] = 0;                  //remove newline character
			line[strcspn(line, "\n")] = 0;                    //remove newline character
			char * line_temp;
			line_temp = malloc((strlen(line) +1) * sizeof(char));

			if (bytes_read == -1) { break; } //exist at EOF

			//print all cols if no cols specified
			if (array_max_col[i] == 0) {
				if (i == argc -3) {
					fprintf (outfile, "%s\n", line);
					break;
				}else {
					fprintf (outfile, "%s ", line);
				}
			}



			for (j=1; j<=array_max_col[i]; j++) {
				strcpy (line_temp, line);
				word = strtok(line_temp, " "); //word=col
				int col = 1;

				while( word != NULL ){
					if (col == atoi(array[i][j])) {
						if ((i == argc - 3) && (j == array_max_col[i])) {
							fprintf (outfile, "%s\n", word);
						}else {
							fprintf (outfile, "%s ", word);
						}
						break;
					}

					word = strtok(NULL, " ");
					if ((word == NULL) && (col < atoi(array[i][j]))) {
						printf ("Infile \"%s\": line %d has only %d cols. Ignoring Col %d.\n", argv[i+2], line_number, col, atoi(array[i][j]));
					}
					if ((i == argc - 3) && (j == array_max_col[i]) && (word == NULL)) {
						fseek(outfile, -1, SEEK_CUR); //move back 1 character
						fprintf (outfile, "\n");
						break;
					}
					col++;
				}
			}

		}
		line_number++;
  }




}

