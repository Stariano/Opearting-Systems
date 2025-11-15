#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>



int main(int argc, char *argv[]) {
	FILE *fileptr;

	if (argc != 3) {
		fprintf(stderr, "Error in arguments number.");
		return -1;
	}

	fileptr = fopen(argv[1], "r");
	if (fileptr != NULL) { // Check if file opening failed
        	fclose(fileptr);
		fprintf(stderr, "Error: File '%s' already exsits.\n", argv[1]);
        	return -1;
    	}
	else {
		fileptr = fopen(argv[1], "w");
		if (fileptr == NULL) {
			fprintf(stderr, "Error: File '%s' already exsits.\n", argv[1]);
			return -1;
		}
		fprintf(fileptr, "This file is created successfully.");
		printf("File '%s' created successfully.", argv[1]);
		fclose(fileptr);
	}
	return 0 ;



}


