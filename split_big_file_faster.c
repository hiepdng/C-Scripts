/*
Hiep 07/23/2013

Description: .split a large file into one or more smaller files
              (you can use unix "split" command instead)
             .This version runs faster than other version

Compilation Note: if your infile is too large and error appears:
                  "Cannot open "(null)" file",
		  try to compile as below:
		  $ gcc -D_LARGEFILE_SOURCE -D_FILE_OFFSET_BITS=64  split_big_file_faster.c
		  

Usage:
$ split_big_file.c  infile  outfile  lower_number  upper_numnber  
Where: .infile: infile
       .outfile: outfile prefix, will add numeric suffixes to small files
	   .lower_number: if no upper_number is specified,
	                  put this number lines per outfile
	   .upper_number: if both lower_number and upper_number are specified, put
	                  put this range of lines to one outfile
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>




main (int argc, char *argv[])
{
	FILE *infile, *outfile;
	char *infilename, *outfilename;
	char file_character;
	char a[100], b[100];
	int count = 1; /* line number */
	

	if (argc < 4) {
		Usage:
		printf ("split_big_file.c  infile  outfile  lower_number  upper_numnber\n");
		printf ("Where: .infile: infile.\n");
		printf ("       .outfile: outfile prefix, will add numeric suffixes to small files.\n");
		printf ("       .lower_number: if no upper_number is specified,\n");
		printf ("                      put this number lines per outfile.\n");
		printf ("       .upper_number: if both lower_number and upper_number are specified,\n");
		printf ("                      this range of lines to one outfile.\n\n");
        printf ("Example: split_big_file  infile  outfile 100\n");
		printf ("Example: split_big_file  infile  outfile 100 200\n\n");
        exit (1);
	}



	
	infilename = argv[1];
	outfilename = argv[2]; 

	sscanf (infilename, "%s", &a);
	sscanf (outfilename, "%s", &b);

	int h = 0, line_number[2];
	line_number[0]=0;
	line_number[1]=0;
	while (!(argv[h + 3] == NULL)) {                                            
        sscanf (argv[h + 3], "%d", &line_number[h]);  /* line_number[] are line range to keep */
        ++h;
	}            

	
	
/* check errors ---------------------------------------------- */
	if (strcmp (a, b) == 0) {                                        
		printf ("\nUSER ERROR:\n");                              
		printf ("Infilename should not be the same as outfilename.\n\n");
		exit (1);                                                        
	}                                                                        
	if (!(infile = fopen(infilename, "r"))) {                                
		printf ("\nUSER ERROR:\n");                                      
		printf ("Cannot open \"%s\" file...........\n\n", infile);                 
		exit (1);                                                        
	}                                                                      


	char *line = NULL;
	size_t len = 0;
	
	
	/* if user want all small outfiles */
	if (line_number[1] == 0) {
		int count2 = 1;
		char outfile_temp[100], string[4];
		sscanf (outfilename, "%s", &outfile_temp);
		sprintf(string,"%03d",count2);
		strcat (outfile_temp, "_");
		strcat (outfile_temp, string);
		if (!(outfile = fopen(outfile_temp, "w"))) {                              
			printf ("\nUSER ERROR:\n");                                      
			printf ("Cannot create \"%s\" file.\n\n", outfile);              
			exit (1);
		}
		
		while ((getline(&line, &len, infile)) != -1) {
			fprintf(outfile,"%s", line);
			
			if (count == line_number[0]*count2) {
				count2++;
				
				sscanf (outfilename, "%s", &outfile_temp); /* initialize outfile_temp */
				sprintf(string,"%03d",count2);             /* reformat count2 to 3 digit */
				strcat (outfile_temp, "_");
				strcat (outfile_temp, string);
				
				fclose (outfile);
				if (!(outfile = fopen(outfile_temp, "w"))) {                              
					printf ("\nUSER ERROR:\n");                                      
					printf ("Cannot create \"%s\" file.\n\n", outfile);              
					exit (1);
				}
			}
			
			count++;
		}
		fclose (outfile);
	}
	
	
	/* if users want one outfile with a range of lines */
	else {
		
		if (!(outfile = fopen(outfilename, "w"))) {                              
			printf ("\nUSER ERROR:\n");                                      
			printf ("Cannot create \"%s\" file.\n\n", outfile);              
			exit (1);                                                        
		}
		
		while ((getline(&line, &len, infile)) != -1) {
			
			if ((count >= line_number[0]) && (count <= line_number[1])) {
				fprintf(outfile,"%s", line);
				
			}else if (count > line_number[1]) {	
				fclose (outfile);
				break;
			}
			
			count++;
		}
	}
	
	
}

