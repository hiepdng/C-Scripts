/* skipcols:  copies an old file to a new file, while keeping
              only every nth col in the old file with an option
              to start saving at the first col, or not til the
              first instance of the nth col.

   To compile: cc -o skipcols skipcols.c

   Program use: infile, outfile, int save_every_Nth_col, char save_first_col
   Example: ./skipcols infile outfile 4 y        (y is optional)

   where infile is the original file, outfile is the new file created,
   save_every_Nth_col is how often to save a record from the old file,
   and save_first_col is an optional character (y or Y) which indicates
   whether or not the first col is to be kept before starting to count
   off on which cols to keep or not.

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
char option ='n';
int skip_range, i, j, k;
char a[100], b[100];

if (argc < 4) {
        printf ("\nProgram use: infile, outfile, int save_every_Nth_col, char save_first_col\n");
        printf ("Example: ./skipcols infile outfile 3 y      (y is optional)\n\n");
        exit (1);
}

inputfilename = argv[1];
outputfilename = argv[2];
sscanf (argv[3], "%d", &skip_range);

if (!(argv[4] == NULL)) {                    /* if users don't enter 'y' or 'Y',  */
        sscanf (argv[4], "%c", &option);     /* it will not scanf argv[4] and the */
}                                            /* default option = 'n'              */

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
if (skip_range < 1) {
	printf ("\nUSER ERROR:\n");
	printf ("\"save_every_Nth_col\" parameter must be > 1.\n\n");
	exit (1);
}

skip_range =  skip_range - 1;
j = skip_range;
if ((option == 'y') || (option == 'Y')){
        j = 0;
}else {
        j = skip_range;
}


file_character = fgetc (infile);    /* read each character from the input file */
tmp[0] = tmp[1] = file_character;
i = 0;


while (file_character != -1) {
	/* calculate i = Nth word in a line     */
	/* watch out ' ' = spacebar, '	' = tab */
	if ((tmp[0] != '\n') && (tmp[0] != ' ') && (tmp[0] != '	')
 		&& ((tmp[1] == ' ') || (tmp[1] == '\n') || (tmp[1] == '	'))) {
		++i;
        } 
	
	/* j is the Nth col to be written */	
	if (i > j) {
		j = j + skip_range + 1;
	}
	
	/* write characters to output-file: Don't write skip_range cols   */
	if ((i == j) && (file_character != '\n')) {
		if ((i == skip_range) && ((file_character == ' ') || (file_character == '	'))) {
			/* do nothing, just don't want to write ' ' at */
			/* the begining of each line.                  */
		}else {
			fputc(file_character, outfile);
		}
	}
	if (file_character == '\n') {
                fputc('\n', outfile);
        } 

	/* reset i and j  when meeting the  beginning a new line */
	if (file_character == '\n') {
		k = i;                      /* count how many cols in a line */
		i = 0;                      /* reset i = 0 when meet '\n' at the end of line */
		if ((option == 'y') || (option == 'Y')){
        		j = 0;
		}else {
        		j = skip_range;
		} 
        }
	
	tmp[0] = file_character;            /* previous character */
	file_character = fgetc (infile);    /* read each characters from input-file */
	tmp[1] = file_character;            /* next character */
} 

fclose (infile);
fclose (outfile);

if ((option == 'y') || (option == 'Y')) {
        printf ("Save the 1st column.\n");
}else {
	printf ("Do not save the first col.\n");
}
printf ("Save every %dth col.\n", skip_range + 1);
return (0);

}
