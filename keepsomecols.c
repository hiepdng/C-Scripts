/* keepsomecols: copies an old file to a new file, while keeping
                 only every nth col specified by users.

   To compile: cc -o keepsomecols keepsomecols.c

   Program use: infile, outfile, int col_to_keep, int col_to_keep...
   Example: ./keepsomecols infile outfile 3 4 8 2 6

   where infile is the original file, outfile is the new file created,
   col_to_keep is the Nth col to be kept. User can specify as many
   cols to keep as they want.

   Warning:  some of following array lengths are of fixed length.
             Modify them if necessary:
             int keep_col[10000]   : maximun of 10000 cols in a file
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
int keep_col[10000], h, i, j, k, m;
int g = 10000;
char a[100], b[100];

if (argc < 4) {
        printf ("\nProgram use: infile, outfile, int col_to_keep, int col_to_keep...\n");
        printf ("Example: ./keepsomecols infile outfile 3 4 2 6\n");
	printf ("(This will keep cols 3  4  8  2  6)\n\n");
        exit (1);
}

inputfilename = argv[1];
outputfilename = argv[2];

/* Take as many inputs as user enter: these inputs are Nth cols to keep */
h = 0;
printf ("Keep cols: ");
while (!(argv[h + 3] == NULL)) {
        sscanf (argv[h + 3], "%d", &keep_col[h]);    /* keep_col[] are cols to be kept  */
	printf ("%d  ", keep_col[h]);
	++h;                                             /* h is number of cols to be kept */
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
		}else if (keep_col[j] == keep_col[m]) {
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
		if (i == keep_col[j]) {
			let_write = 'y';
			break;                                    /* exit this for-loop */	
		}
		let_write = 'n';
	}
	for (j = 0; j < h; j++) {
                if (g > keep_col[j]) {
                        g = keep_col[j];              /* g is the smallest col to be deleted */
                }
	}


	/* write characters to output-file: write specified cols   */
	if (file_character != '\n') {
		if ((let_write == 'n') || ((i == g ) && (file_character == ' '))) {
			/* Do nothing: just don't want to write any  */
			/* character to the outfile.                 */
		}else {
			fputc(file_character, outfile);
		}
	} 
	if (file_character == '\n') {
                fputc('\n', outfile);
        } 


	/* reset i  when meeting the  beginning a new line */
	if (file_character == '\n') {
		k = i;                      /* count how many cols in a line */
		i = 1;                      /* reset i = 0 when meet '\n' at the end of line */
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
        sscanf (argv[h + 3], "%d", &keep_col[h]);
        if (keep_col[h] > k) {
			printf ("There are only %d cols, cannot keep col %d.\n", k, keep_col[h]);
		}
		++h;
}

return (0);

}
