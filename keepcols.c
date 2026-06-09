/* keepcols:  copies an old file to a new file, while keeping
              only a specified number of cols stating from the
              left of an old file.

   To compile: cc -o keepcols keepcols.c

   Program use: infile, outfile, #first_cols_to_keep
   Example: ./keepcols infile outfile 3

   where infile is the original file, outfile is the new file
   created, and #first_cols_to_keep  is the number of cols to
   keep starting from the left of the original file.

   Warning:  some of following array lengths are of fixed length.
             Modify them if necessary:
             char a[100], b[100] : infile and outfile names can be up to
                                   100 characters.
*/


#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

main (int argc, char *argv[]) { 

FILE *infile;
FILE *outfile;
char file_character,tmp[2], *inputfilename, *outputfilename;
int first_keep, i, k;
char a[100], b[100];

if (argc < 4) {
	printf ("\nProgram use: infile, outfile, #first_cols_to_keep\n");
	printf ("Example: ./keepcols infile outfile 3\n\n");
	exit (1);
}

inputfilename = argv[1];
outputfilename = argv[2]; 
sscanf (argv[3], "%d", &first_keep);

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


file_character = fgetc (infile);
tmp[0] = tmp[1] = file_character;
i = 0;


while (file_character != -1) {
	/* calculate i = Nth word in a line */
	/* watch out ' ' = spacebar, '	' = tab */
	if ((tmp[0] != '\n') && (tmp[0] != ' ') && (tmp[0] != '	')
 		&& ((tmp[1] == ' ') || (tmp[1] == '\n') || (tmp[1] == '	'))) {
		++i;
        }
	
	/* write characters to output-file: keep first Nth words   */
	if (i < first_keep) {
		fputc(file_character, outfile);
	}
	if ((file_character == '\n') && ( i >= first_keep) && (first_keep != 0)) {
                fputc('\n', outfile);
        } 

	/* reset i=0  when beginning a new line */
	if (file_character == '\n') {
		k = i;                          /* cout how many cols in a line */
		i = 0;
        }
	
	tmp[0] = file_character;            /* previous character */
	file_character = fgetc (infile);    /* read each characters from input-file */
	tmp[1] = file_character;            /* next character */
} 

fclose (infile);
fclose (outfile);

if (k < first_keep) {
	printf ("There are only %d cols in a row\n", k);
	printf ("Keep the first %d cols.\n", k);
}else { 
	printf ("Keep the first %d columns.\n", first_keep);
}

return (0);

}
