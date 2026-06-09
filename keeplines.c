/*  keeplines: copies an old file to a new file, while keeping
               only a specified number of lines at the top of
               a file (duplicates head used with a redirect).

   To compile: cc -o keeplines keeplines.c

   Program use: infile, outfile, #first_lines_to_keep
   Example: ./keeplines infile outfile 100

   where infile is the original file, outfile is the new file
   created, and #first_lines_to_keep is the number of lines to
   keep at the top of the original file.

   Warning:  some of following array lengths are of fixed length.
             Modify them if necessary:
             char a[100], b[100] : infile and outfile names can be up to
                                   100 characters
*/



#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

main (int argc, char *argv[]) { 

FILE *infile;
FILE *outfile;
char c, *inputfilename, *outputfilename;
int top_keep, i;
char a[100], b[100];

if (argc < 4) {
	printf ("\nProgram use: infile, outfile, #first_lines_to_keep\n");
	printf ("Example: ./keeplines infile outfile 100\n\n");
	exit (1);
}

inputfilename = argv[1];
outputfilename = argv[2]; 
sscanf (argv[3], "%d", &top_keep);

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

c = fgetc (infile);
i = 1;

while (c != -1) {
	if (i <= top_keep) {
		fputc(c, outfile);    /* write characters to output-file */
	}

	if (c == '\n') {
        ++i;                  /* i is line number */
        }

	c = fgetc (infile);       /* read each characters from input-file */
} 

fclose (infile);
fclose (outfile);

if (--i < top_keep) {
        printf ("There are only %d lines.\n", i);
        printf ("Keep the first %d lines.\n", i);
}else {
        printf ("Keep the first %d lines.\n", top_keep);
}

return (0);

}
