#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
	//REQUIREMENT 1
	//two command line arguments: 
	//1. filename w downloads to be processed 
	//2. int indicating max # of processes executing at one time
	if(argc != 3){
		printf("Enter one command line argument indicating the filename and another argument 
				indicating the max # of processes");
		return -1;
	}

	char filename[] = argv[1]; //filename w downloads
	int max_p = argv[2]; //max processes
	
	//REQUIREMENT 2
	//each line in file contains information relavant to downloading a file:
	//desired output filename, url, and optimal max # of seconds for download
	//these values are separated by a single char and each line contains valid url
	
	//REQUIREMNT 3
	//spawn single process per download, only up to max_p
	//each process executes appropriate curl command
	//if there are more download requests than max_p then additional requests must be satisfied as each 
	//process completes
	//don't spawn only a single process at a time, multiple processes up to max_p must be used
	
	//REQUIREMENT 4
	//parent should print when a download process is starting
	//ex. "process 3287 processing line #1"
	
	//REQUIREMENT 5
	//properly manage resources to avoid running out of processes
	

	//determine # of lines for how many files need to be downloaded
	//create child processes up to max_p:
	//- if # of lines < max_p then we only need to create line # of processes (to use fewer resources)
	//- if # of lines > max_p then create more child processes as earlier processes finish 
	//parent prints which download process is starting
	//parse through each line determining the details for downloading
	//execute approppriate curl command based on details for downloading from the corresponding line


	return 0;
}
