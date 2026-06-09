/*	Hiep, 11/13/2019
	Description:
	.This program is for a huge infile that doesn't fit in your computer memory.

	.This program will transpose a matrix file into a new matrix file. Each thread
	 will transpose a column into a row. Each thread can read a column in advance,
	 but must wait for its turn to write to the outfile.

	.You can increase number or threads run depending on how fast is your hard
	 drive. Too many threads run is useless if your hard drive is slow.

	.Maximun number of threads = 101 threads. See line 42, 43, 44.

	.This program does not require memory.

	Usage:
	$ matrix_transpose infile outfile (int)number_of_theads
	 Where: .infile: a matrix file
          .outfile: transposed matrix of infile
					.(int)number_of_theads: number of theads run
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

struct my_struct { //used to pass multi arguments
	char * infilename;    // filename
	FILE * outfilename;   // filehandle
	int * read;           // infile read permission
	int * write;          // outfile write permission
	int * all_threads;    // total threads
	int * all_cols;       // total cols
	int  * col_number;    // col number to read
};

void *read_one_col_from_infile( void *ptr );

main(int argc, char *argv[] ) {
	pthread_t thread[100];             //Max number of threads = 101
	int  iret[100];
	void * retval[100];
	FILE * OUT;
	int read_allow=1;                 //thread1=1, thread2=2...
	int write_allow=1;                //thread1=1, thread2=2...
	int total_threads=atoi (argv[3]); //total threads (convert string to int)
	int col_to_read=0, i;             //col=col to read, i=number of cols
	FILE * IN;
	char tmp, file_character;
	int total_cols=0;

	if (argc != 4) {
		printf ("\nUsage: matrix_transpose  infile  outfile (int)number_of_theads\n");
		printf ("  Where: .infile: a square matrix file\n");
		printf ("         .outfile: transposed matrix of infile\n");
		printf ("          .(int)number_of_theads: number of theads run\n\n");
		exit (1);
	}
	  /* check errors ---------------------------------------------- */
	if (strcmp (argv[1], argv[2]) == 0) {
		printf ("\n%s ERROR:\n", argv[0]);
		printf ("infilename should not be the same as outfilename.\n\n");
		exit (1);
	}
	if (total_threads == 0) {
		printf ("\n%s ERROR:\n", argv[0]);
		printf ("Number of threads must be an integer and greater than zero.\n\n");
		exit (1);
	}


	//open outfile
	if (!(OUT = fopen(argv[2], "w"))) {
		printf ("\n%s Error:\n", argv[0]);
		printf ("Cannot open outfile \"%s\" file.\n\n", argv[2]);
		exit (1);
	}

	//declare struc and its variables
	struct my_struct * my_struct_main;
	struct my_struct my_struct_main_ref = {argv[1], OUT, &read_allow, &write_allow, &total_threads, &total_cols, &col_to_read};
	my_struct_main = &my_struct_main_ref;

	//find number of columns from infile
	if (!(IN = fopen(argv[1], "r"))) {
    printf ("\n%s Error:\n", argv[0]);
    printf ("Cannot open infile \"%s\" file.\n\n", argv[1]);
    exit (1);
  }
	file_character = fgetc (IN);
	tmp=file_character;
	while (file_character != -1) {
		if ((tmp != '\n') && (tmp != ' ') && (tmp != '\t') &&
				((file_character == '\n') || (file_character == ' ') || (file_character == '\t')) ) {
				total_cols++;
				if (file_character == '\n') {
					fclose(IN);
				}
		}else if (((tmp == ' ') || (tmp == '\t')) &&
			((file_character == '\n') || (file_character == ' ') || (file_character == '\t')) ) {
						//skip extra dilimiter characters
		}
		tmp=file_character;               //previous character
		file_character = fgetc (IN);      // read current each characters from input-file
	}

	//reduce total_threads = total_cols if users specify total_threads > total_cols
	if (total_threads > total_cols) {
		total_threads = total_cols;
	}

	//create pthreads
	for (i=1; i<=total_threads; i++){
		while (1) {
			if (read_allow == i) { //wait until read_allow=i
				iret[i] = pthread_create( &thread[i], NULL, read_one_col_from_infile, (void *) my_struct_main);
				break;
			}
			usleep(1000);
		}
	}



	//Terminale threads
	for (i=1; i<=total_threads; i++) {
		pthread_join( thread[i], &retval[i]);
		printf("Thread %d returns: %d\n", i, (int*)retval[i]);
		//pthread_exit(retval[i]);
	}
	fclose(OUT);
}





//==============================================================================
// Functions

void *read_one_col_from_infile( void *ptr ){
	struct my_struct * my_struct_sub;
	char *infile;
	FILE * IN, * OUT;
	int *read_allow;
	int *write_allow;
	int *total_threads;
	int *total_cols;
	int *col_to_read;    //column to read
	int coln=1;          //a col being read
	int threadNth;
	char *my_memory;     //memory reserved
	char a_character[2], file_character, file_c_tmp;
	char tmp;
	int local_col_to_read;

	//get values from reference
	my_struct_sub = (struct my_struct *) ptr;
	infile = my_struct_sub->infilename;
	OUT = my_struct_sub->outfilename;
	read_allow = my_struct_sub->read;
	write_allow = my_struct_sub->write;
	total_threads = my_struct_sub->all_threads;
	total_cols = my_struct_sub->all_cols;
	col_to_read = my_struct_sub->col_number;
	threadNth = *read_allow;


	//Initial
	if ((*read_allow == 1) && (*col_to_read == 0)) {
		*col_to_read = 1;
	}


	//Open infile and process each col at a time
	if (!(IN = fopen(infile, "r"))) {
		printf ("\n%s Error:\n", infile);
		printf ("Cannot open infile \"%s\" file.........\n\n", infile);
		exit (1);
	}


	LABEL1:
		//Condition to let next thread to read
		while (1) {
			if (threadNth == *read_allow) {
				local_col_to_read = *col_to_read;
				if (*read_allow == *total_threads) {
					*read_allow=1;
				}else {
					++*read_allow;
				}
				++*col_to_read;
				break;
			}
			usleep(1000);
		}

		//exit pthread if no more col to read
		if (local_col_to_read > *total_cols) {
			goto LABEL2;
		}

		rewind(IN);
		file_character = fgetc (IN);
		tmp=file_character;
		my_memory = (char *)calloc(0, sizeof(char)); //Request memory
		while (file_character != -1) {
			// calculate n = Nth word in a line
			// watch out ' ' = spacebar, '  ' = tab
			if ((tmp != ' ') && (tmp != '\t') &&
				((file_character == ' ') || (file_character == '\t')) ) {
					coln++;

					//skip until a new line
					if (coln > local_col_to_read) {
						while ( (file_c_tmp = fgetc (IN)) != EOF ) {
							if ( file_c_tmp == '\n' ){
								fseek(IN, -1, SEEK_CUR); //move cur 1-character back, just before \n
								break;
							}
						}
					}

			}else if (((tmp == ' ') || (tmp == '\t')) &&
				((file_character == ' ') || (file_character == '\t')) ) {
							//skip extra dilimiter characters

			} else if (file_character == '\n') {
				coln=1;
				my_memory = (char *) realloc(my_memory, strlen(my_memory)*sizeof(char) + 2 * sizeof(char));
				strcat(my_memory, " ");

			} else if (coln == local_col_to_read) { //col to read is here
				a_character[0] = file_character;
				a_character[1]= '\0';           // null character
				my_memory = (char *) realloc(my_memory, strlen(my_memory)*sizeof(char) + 2 * sizeof(char));
				strcat(my_memory, a_character); // string concatinate
			}
			tmp=file_character;               //previous character
			file_character = fgetc (IN);      // read current each characters from input-file
		}
		my_memory = (char *) realloc(my_memory, strlen(my_memory)*sizeof(char) + 2 * sizeof(char));
		my_memory[(strlen(my_memory)-1)]=0; //remove the last character of my_memory
		strcat(my_memory, "\n");

		//write to outfile
		while(1) {
			if (*write_allow == threadNth){
				//printf("%s", my_memory);
				fprintf(OUT,"%s", my_memory);
				free(my_memory);
				break;
			}
			usleep(1000);
		}


		//set write permission for next thread
		if (*write_allow == *total_threads){
			*write_allow=1;
		}else {
			++*write_allow;
		}

		//go back a read more cols
		if (local_col_to_read < *total_cols) {
			goto LABEL1;
		}


	LABEL2:
		fclose(IN);
		pthread_exit(NULL);
}
