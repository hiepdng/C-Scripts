/*
  Hiep - 03/21/2014

  Description: The script will transpose a matrix to a new matrix
               The script will detect number of lines, number of 
               columns.

 Note: If your infile is big, split the infile into many small
       files. Use this program to transpose the small files, then
       use paste command to merge all the small outfiles into one.

  Usage: transpose_allele  infile  outfile
  Where: .infile: a matrix file
         .outfile: transposed matrix of infile

*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>




main (int argc, char *argv[])
{
	int m=0, n=0, i=0, j=0, row=0, col=0; /* row, col */
	FILE *infile;
	FILE *outfile;
	char *infilename, *outfilename;
	char file_character;
	char a[100], b[100];
	char **matrix;


	if (argc != 3) {
		printf ("\nUsage: transpose_allele  infile  outfile\n");
		printf ("  Where: .infile: a square matrix file\n");
		printf ("         .outfile: transposed matrix of infile\n\n");
		exit (1);
	}

	infilename = argv[1];
	outfilename = argv[2]; 
	
	sscanf (infilename, "%s", &a);
	sscanf (outfilename, "%s", &b);


	/* check errors ---------------------------------------------- */
	if (strcmp (a, b) == 0) {
		printf ("\nUSER ERROR:\n");
		printf ("Infilename should not be the same as outfilename.\n\n");
		exit (1);
	}
	if (!(infile = fopen(infilename, "r"))) {
		printf ("\nUSER ERROR:\n");
		printf ("Cannot open \"%s\" file.\n\n", infile);
		exit (1);
	}
	if (!(outfile = fopen(outfilename, "w"))) {
		printf ("\nUSER ERROR:\n");
		printf ("Cannot create \"%s\" file.\n\n", outfile);
		exit (1);
	}



	//count number of rows
	char cmd[300];
	char cmdout[20];
	sprintf(cmd,"wc -l %s |cut -d ' ' -f 1", infilename );
	FILE *command = popen(cmd, "r");
	fscanf(command, "%s",cmdout);
	row = atoi (cmdout); //convert string to int
	pclose(command);
	//count number of cols
	sprintf(cmd,"head -1 %s| wc -w |cut -d ' ' -f 1", infilename );
	command = popen(cmd, "r");
	fscanf(command, "%s",cmdout);
	col = atoi (cmdout);
	pclose(command);

	//return 1;

	//check if number of cols are even number
	if (col % 2) {
		printf ("Error: ");
		printf ("Number of cols must be an even number.\n");
		return 1;
	}

	//Request memory for the array
	matrix=(char**)malloc(row*sizeof(char*));  //this is for rows
	for (i=0; i<=row; i++) {
		matrix[i]=(char*)malloc(col*sizeof(char)); //this is for cols
	}

printf ("---------%d\n", col);
	//writing to the array
	while (fscanf(infile, " %c ", &file_character) != EOF) {
		if (n == col) {
			n=0;
			m++;
		}
		matrix[m][n]=file_character;
		n++;
	}
	fclose(infile);

	
	//print to outfile 
	for( j=0 ; j<col; j=j+2 ) {
		for( i=0 ; i<row; i++) {
			if (i == row - 1) {
				fprintf(outfile,"%c %c",matrix[i][j], matrix[i][j+1]);
			} else {
				fprintf(outfile,"%c %c ",matrix[i][j], matrix[i][j+1]);
			}
		}  
		fprintf(outfile,"\n");
	}
	return 0;
}
