/*
  Hiep - 05/02/2017

  Description: The script will transpose a matrix to a new matrix

  Note: If your infile is huge, and can't fit in memory, you could specify 
        col_range (number of cols) to let the script transpose col_range at each
        time. If no col_range is specified, the default is 10,000.

        You should re-try diferent col_range several times. If col_range is big, 
        the script will crash because of out-of-memory. If col_range is too small, 
        it will take very long time to finish.

 Note: Other option to transpose a huge file is to chop that huge file into many   ***
       small files by a range of columns. Transpose each new file then concatinate
       all transposed files back to a huge file.


  Usage: transpose_marker  infile  outfile  col_range
  Where: .infile: a matrix file
         .outfile: transposed matrix of infile
         .col_range: Optional, will transpose at this column range at a time to
                     avoid out-of-memory error. The default col_range=10,000.


*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>




int main (int argc, char *argv[]) 
{
	int m=0, n=0, row_total=0, col_total=0, charcount=0, maxstring=0; /* row, col */
	int colcount = 0, i,j,k,l;
	FILE *infile;
	FILE *outfile;
	char v[2], tmp[2];
	char file_character;
	char string[100]="";
	char ***matrix;
	int col_range=10000; //col range to run each loop: DEFAULT: 100000x10000x2
	int col_start=0;     //col to start at each loop
	int col_read=0;      //

	if ((argc < 3) || (argc > 4)) {
		printf ("\nUsage: transpose_marker  infile  outfile col_range\n");
		printf ("  Where: .infile: a square matrix file\n");
		printf ("         .outfile: transposed matrix of infile\n");
		printf ("         .col_range: Optional, will transpose at this column range at a time to  \n");
		printf ("                     avoid out-of-memory error. The default col_range=10,000.\n\n");
		exit (1);
	}

	if (argv[3]) {
		col_range = atoi(argv[3]); //Convert string to integer
	}

	/* check errors ---------------------------------------------- */
	if (strcmp (argv[1], argv[2]) == 0) {
		printf ("\nUSER ERROR:\n");
		printf ("Infilename should not be the same as outfilename.\n\n");
		exit (1);
	}
	if (!(infile = fopen(argv[1], "r"))) {
		printf ("\nUSER ERROR:\n");
		printf ("Cannot open \"%s\" file.\n\n", argv[1]);
		exit (1);
	}
	if (!(outfile = fopen(argv[2], "w"))) {
		printf ("\nUSER ERROR:\n");
		printf ("Cannot create \"%s\" file.\n\n", argv[2]);
		exit (1);
	}



	//count number of row, number of cols, max string length
	file_character = fgetc (infile);
	tmp[0] = tmp[1] = file_character;
	while (file_character != -1) {
		// calculate n = Nth word/col in a line
		// watch out ' ' = spacebar, '  ' = tab
		if ((tmp[0] != '\n') && (tmp[0] != ' ') && (tmp[0] != '\t')
			&& ((tmp[1] == '\n') || (tmp[1] == ' ') || (tmp[1] == '\t'))) {
			if (maxstring < charcount) {
				maxstring = charcount; //max string length
			}
			colcount++;
			charcount = 0;
		} else {
			charcount++;
		}
		// reset n=1  when beginning a new line
		if (file_character == '\n') {
			row_total++;
			col_total = colcount;
			colcount=0;
			charcount = 0;
		}
		tmp[0] = file_character;            // previous character
		file_character = fgetc (infile);    // read each characters from input-file
		tmp[1] =  file_character;           // next character 
	}

	long int row_position[row_total];     //current position of each row


	//Request memory for the array
	matrix=(char***)malloc(row_total*sizeof(char**));  //this is for rows
	for (i=0; i<=row_total; i++) {
		matrix[i]=(char**)malloc(col_range*sizeof(char*)); //this is for cols
		for (j=0; j<=col_range; j++) {
			matrix[i][j]=(char*)malloc((maxstring+20)*sizeof(char)); //this is for string
		}
	}




	//main is here
	for (col_start=0; col_start<col_total; col_start=col_start+col_range) { //run each col_range at a time
		rewind(infile);
		file_character = fgetc (infile);
		tmp[0] = tmp[1] = file_character;

		while (file_character != -1) {
			// calculate n = Nth word/col in a line
			// watch out ' ' = spacebar, '  ' = tab
		 if ((tmp[0] != '\n') && (tmp[0] != ' ') && (tmp[0] != '\t')
				&& ((tmp[1] == '\n') || (tmp[1] == ' ') || (tmp[1] == '\t'))) {

				if ((col_start <= n) && (n < col_start + col_range)) {
					col_read = n - col_start;            //col_read=start from 0 to col_range-1
					strcpy(matrix[m][col_read], string); //matrix[m][nn]=string;
				}
				n++;
				*string = 0;                  // initialize strtemp

			
			} else if (file_character != '\n') {
				v[0] = file_character;
				v[1]= '\0';        // null character
				strcat(string, v); // string concatinate
				if (n>= col_start + col_range) {
					while (file_character != '\n') {
						file_character = fgetc (infile);
					}
					*string = 0;                  // initialize strtemp
				}
			}

			// reset n (col)  when beginning a new line
			if (file_character == '\n') {
				m++;
				n=0;
			}
			tmp[0] = file_character;            // previous character	
			file_character = fgetc (infile);    // read each characters from input-file
			tmp[1] =  file_character;           // next character 
		}


		//print to outfile 
		for( k = 0 ; k <= col_read; k++ ) {
			for( l = 0 ; l < row_total; l++) {
				if (l == row_total - 1) {
					fprintf(outfile,"%s",matrix[l][k]);
				}else {
					fprintf(outfile,"%s ",matrix[l][k]);
				}
			}

			fprintf(outfile,"\n");
		}
		m=0; //reset row
		n=0; //reset col
	}

	return 0;
}





