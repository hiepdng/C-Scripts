/*
  Hiep - 03/19/2014

  Description: The script will transpose a matrix to a new matrix
               The script will detect number of lines, number of 
               columns, and the maximum string lenght of the elelents 
               of the matrix.

  Note: If your infile is big, split the infile into many small
        files. Use this program to transpose the small files, then
        use paste command to merge all the small outfiles into one.

  Usage: transpose_marker  infile  outfile
  Where: .infile: a matrix file
         .outfile: transposed matrix of infile

*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>




main (int argc, char *argv[])
{
	int m=0, n=0, row=0, col=0, charcount=0, maxstring=0; /* row, col */
	int colcount = 0, i,j,k,l;
	FILE *infile;
	FILE *outfile;
	char v[2], tmp[2], *infilename, *outfilename;
	char file_character;
	char a[100], b[100], string[100]="";
	char ***matrix;

	if (argc != 3) {
		printf ("\nUsage: transpose_marker  infile  outfile\n");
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



	//count number of row, number of col, max string length
	file_character = fgetc (infile);
	tmp[0] = tmp[1] = file_character;
	while (file_character != -1) {
		// calculate n = Nth word in a line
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
			row++;
			col = colcount;
			colcount=0;
			charcount = 0;
		}
		tmp[0] = file_character;            // previous character
		file_character = fgetc (infile);    // read each characters from input-file
		tmp[1] =  file_character;           // next character 
	}


	//printf ("%d %d %d------\n", row,col,maxstring);
	//return 1;

	//Request memory for the array
	matrix=(char***)malloc(row*sizeof(char**));  //this is for rows
	for (i=0; i<=row; i++) {
		matrix[i]=(char**)malloc(col*sizeof(char*)); //this is for cols
		for (j=0; j<=col; j++) {
			matrix[i][j]=(char*)malloc((maxstring+20)*sizeof(char)); //this is for string
		}
	}


	rewind(infile);
	file_character = fgetc (infile);
	tmp[0] = tmp[1] = file_character;
	while (file_character != -1) {
		// calculate n = Nth word in a line
		// watch out ' ' = spacebar, '  ' = tab
		if ((tmp[0] != '\n') && (tmp[0] != ' ') && (tmp[0] != '\t')
			&& ((tmp[1] == '\n') || (tmp[1] == ' ') || (tmp[1] == '\t'))) {

			//matrix[m][n]=string;
			strcpy(matrix[m][n], string);
			n++;
			*string = 0; /* initialize strtemp */
			
		} else if (file_character != '\n') {
			v[0] = file_character;
			v[1]= '\0';        // null character
			strcat(string, v); // string concatinate
		}

		// reset n=1  when beginning a new line
		if (file_character == '\n') {
			m++;
			n=0;
		}
				
		tmp[0] = file_character;            // previous character
		file_character = fgetc (infile);    // read each characters from input-file
		tmp[1] =  file_character;           // next character 
	}


	//print to outfile 
	for( k = 0 ; k < col; k++ ) {
		for( l = 0 ; l < row; l++) {
			if (l == row - 1) {
				fprintf(outfile,"%s",matrix[l][k]);
			} else {
				fprintf(outfile,"%s ",matrix[l][k]);
			}
		}
		fprintf(outfile,"\n");
	}
	return 0;
}
