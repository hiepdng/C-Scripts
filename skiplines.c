/* skiplines:  copies an old file to a new file, while keeping
               only every nth line in the old file with an
               option to start saving at the first line, or not
               til the first instance of the nth line.

   To compile: cc -o skiplines skiplines.c

   Program use: infile, outfile, int save_every_Nth_line, char save_first_line
   Example: ./skiplines infile outfile 100 y

   where infile is the original file, outfile is the new file created,
   save_every_Nth_line is how often to save a record from the old file,
   and save_first_line is an optional character (y or Y) which indicates
   whether or not the first line is to be kept before starting to count
   off on which lines to keep or not.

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
char c, *inputfilename, *outputfilename;
char option = 'n';
int skip_range, i, j;
char a[100], b[100];

if (argc < 4) {
	printf ("\nProgram use: infile, outfile, int save_every_Nth_line, char save_first_line\n");
	printf ("Example: ./skiplines infile outfile 3 y        ('y' is optional)\n\n");
	exit (1);
}

inputfilename = argv[1];
outputfilename = argv[2];

if (!(argv[4] == NULL)) {                /* if users don't enter 'y' or 'Y',  */
	sscanf (argv[4], "%c", &option);     /* it will not scanf argv[4] and the */
}                                        /* default option = 'n'              */
sscanf (argv[3], "%d", &skip_range);

sscanf (inputfilename, "%s", &a);
sscanf (outputfilename, "%s", &b);

/* check errot ----------------------------------------------- */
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
	printf ("\"save_every_Nth_line\" parameter must be > 1.\n\n");
	exit (1);
}

j = skip_range - 1 ;
if ((option == 'y') || (option == 'Y')){
        j = 0;
}else {
        j = skip_range - 1;
}


c = fgetc (infile);
i = 0;

while (c != -1) {
	if (i == j) {
		fputc(c, outfile);            /* write characters to output-file */
		if (c == '\n') {
			j = j + skip_range;
		}
	}

	if (c == '\n') {
        ++i;                          /* i is line number */
        }

	c = fgetc (infile);               /* get each chracter from input-file */
} 

fclose (infile);
fclose (outfile);

if ((option == 'y') || (option == 'Y')) {
	printf ("Save the 1st line.\n");
}
printf ("Save every %dth line.\n", skip_range);

return (0);

}
