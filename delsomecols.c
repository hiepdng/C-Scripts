/*
  Hiep 07/16/2013: fixed some bugs
  delsomecols:  copies an old file to a new file, while keeping
                 only every nth col which is NOT specified by users

   To compile: cc -o delsomecols delsomecols.c

   Program use: infile, outfile, int col_to_del, int col_to_del...
   Example: ./delsomecols infile outfile 3 4 2 8 9 11

   where infile is the original file, outfile is the new file created,
   col_to_del is the Nth col to be deleted. User can specify as many
   cols to delete as they want.

   Warning:  some of following array lengths are of fixed length.
             Modify them if necessary:
             int del_col[10000]    : maximun of 10000 cols in a file
             int g = 10000         : maximun of 10000 cols in a file
             char a[100], b[100]   : infile and outfile names can be up to
                                     100 characters.
*/


#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

main (int argc, char *argv[]) { 

FILE *infile;
FILE *outfile;
char file_character,tmp[2], *inputfilename, *outputfilename;
char let_write;
char have_written = 'n'; /* prevent from writing spaces in front of the line */
int del_col[10000], h, i, j, k, m;
int g = 10000;
char a[100], b[100];

if (argc < 4) {
        printf ("\nProgram use: infile, outfile, int col_to_del, int col_to_del...\n");
        printf ("Example: ./delsomecols infile outfile 3 4 2 8 9 11\n");
	printf ("(This will delete cols 3  4  2  8  9  11)\n\n");
        exit (1);
}

inputfilename = argv[1];
outputfilename = argv[2];

/* Take as many inputs as user enter: these inputs are Nth cols to delete */
h = 0;
printf ("Delete cols: ");
while (!(argv[h + 3] == NULL)) {
        sscanf (argv[h + 3], "%d", &del_col[h]);         /* del_col[] are cols to be deleted  */ 
	printf ("%d  ", del_col[h]);
	++h;                                             /* h is number of cols to be deleted */
}
printf ("\n");

sscanf (inputfilename, "%s", &a);
sscanf (outputfilename, "%s", &b);


/* check errors ----------------------------------------------- */
if (strcmp (a, b) == 0) {
        printf ("\nUSER ERROR:\n");
        printf ("Infile should not be the same as outfile.\n\n");
        exit (1);
} 
if (!(infile = fopen(inputfilename, "r"))) {
	printf ("\nUSER ERROR:\n");
	printf ("Cannot open \"%s\" file.\n\n", inputfilename);
	exit (1);
}
if (!(outfile = fopen(outputfilename, "w"))) {
	printf ("\nUSER ERROR:\n");
	printf ("Cannot create \"%s\" file.\n\n", outputfilename);
	exit (1);
}  
for (j = 0; j < h; j++) {
	for (m = 0; m < h; m++) {
		if (j == m) {
		}else if (del_col[j] == del_col[m]) {
			printf ("\nUSER ERROR:\n");
			printf ("Please DO NOT repeat the same column.\n\n");
			exit (1);
		}
	}
}



file_character = fgetc (infile);    /* read each character from the input file */
tmp[0] = tmp[1] = file_character;
i = 1;


while (file_character != -1) {
	/* calculate i = Nth word in a line     */
	/* watch out ' ' = spacebar, '	' = tab */
	if ((tmp[0] != '\n') && (tmp[0] != ' ') && (tmp[0] != '	')
 		&& ((tmp[1] == ' ') || (tmp[1] == '\n') || (tmp[1] == '	'))) {

		++i;
	}
	

	/* control writing to outfile */	
	for (j = 0; j < h; j++) {
		if (i == del_col[j]) {
			let_write = 'n';
			break;                       /* exit this for-loop */	
		}
		let_write = 'y';
	}
	for (j = 0; j < h; j++) {
		if (g > del_col[j]) {
			g = del_col[j];              /* g is the smallest col to be deleted */
		}
		if ( g + 1== del_col[j + 1]) {
			g = del_col[j + 1];          /* g is the col next to the first col  */
		}                                /* to be written to outfile            */
	}


	/* write characters to output-file: Don't write specified cols   */
	if (file_character != '\n') {
		if ((let_write == 'n') ||
			((i == g + 1) && ((file_character == ' ') || (file_character == '	')) && (del_col[j] == 1) ) ||
			((have_written == 'n') && ((file_character == ' ') || (file_character == '	')))) { 
			/* Do nothing: just don't want to write any  */
			/* character to the outfile.                 */
		}else {
			fputc(file_character, outfile);
			have_written = 'y';
		}
	} 
	if (file_character == '\n') {
		fputc('\n', outfile);
	} 
	
	
	/* reset i  when meeting the  beginning a new line */
	if (file_character == '\n') {
		k = i;                      /* count how many cols in a line */
		i = 1;                      /* reset i = 0 when meet '\n' at the end of line */
		have_written = 'n';
	}
	
	
	tmp[0] = file_character;            /* previous character */
	file_character = fgetc (infile);    /* read each characters from input-file */
	tmp[1] = file_character;            /* next character */
} 

fclose (outfile);
fclose (infile);



h = 0;
--k;
while (!(argv[h + 3] == NULL)) {
	sscanf (argv[h + 3], "%d", &del_col[h]);
	if (del_col[h] > k) {
		printf ("There are only %d cols, cannot delete col %d.\n", k, del_col[h]);
	}
	++h;
}

return (0);

}
