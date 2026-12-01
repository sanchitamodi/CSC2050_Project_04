#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

void limit_fork(rlim_t max_procs){
        struct rlimit rl;

        if (getrlimit(RLIMIT_NPROC, &rl)){
                perror("getrlimit");
                exit(-1);
        }

        rl.rlim_cur = max_procs;

        if (setrlimit(RLIMIT_NPROC, &rl)){
                perror("setrlimit");
                exit(-1);
        }
}

int parse_line(char *line, char **out_filename, char **url, char **max_time) {
    char *ptr = strchr(line, '\n'); //strip newline from end of line
    if (ptr){
        *ptr = '\0'; //replace where '\n' was with null terminator
    }

    *out_filename = line; //output filename starts at the beginning of the string
    char *ptr2 = strchr(line, ' '); //filename ends at the first space
    if (!ptr2){ //there is no space in the line so we cannot form valid arguments for curl
        return -1;
    } 
    *ptr2 = '\0';//end of filename

    *url = ptr2 + 1; //url starts at the next character, after the \0 we just inserted
    *max_time = NULL; //start w max_time as null and only change it if there is actually a 3rd argument

    ptr2 = strchr(*url, ' '); //check for a second space, if it exists then there is a max_time argument

    if (ptr2) { //there is a max_time argument so we add a \0 to the url and continue the max_time from the next char
        *ptr2 = '\0';
        *max_time = ptr2 + 1; //store max time, if any
    }

    return 0;
}

void run_curl(char *out_filename, char *url, char *max_time) { //run different versions of curl based on if max_time was present or not
    if (max_time){ //there was a max_time argument in the line
        execlp("curl", "curl", "-m", max_time, "-o", out_filename, "-s", url, NULL);
    }
    else{ //there wasn't a max_time argument so just curl with output filename and url
        execlp("curl", "curl", "-o", out_filename, "-s", url, NULL);
    }
    //exec command failed
    perror("execlp failed");
    exit(-1);
}

int main(int argc, char *argv[]){
    limit_fork(50);

    //two command line arguments: 
    //1. filename w downloads to be processed 
    //2. int indicating max # of processes executing at one time
    if(argc != 3){
            printf("Enter one command line argument indicating the filename and another argument indicating the max of processes\n");
            return -1;
    }


    //assign command line arguments to variables
    char *filename = argv[1]; //filename w downloads
    int max_p = (int)strtol(argv[2], NULL, 10); //max # of processes
    if(max_p < 1){ //exit if max_p is negative or non-numeric
        printf("ERROR: the max processes must be a positive integer\n");
        return -1;
    }

    //open entered file for reading
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        printf("ERROR: fopen failed\n");
        return -1;
    }

    int line_num = 0; //count which line we are on
    int num_running = 0; //number of child processes currently running
    //for getline:
    char *buffer = NULL;
    size_t buffer_size = 0;

    while(getline(&buffer, &buffer_size, fp) != -1){//continue until there are lines in the file
        line_num++; //for each line you read, increment the line number (for the parent to print later)
        char *out_filename;
        char *url;
        char *max_time;

        //parse_line returns 0 on success, so if return is not zero then the line couldn't be parsed
        if(parse_line(buffer, &out_filename, &url, &max_time) != 0){
            printf("ERROR: failed to parse line %d\n", line_num);
            continue; //continue to the next line
        }

        if(num_running >= max_p){//if there are more download requests than max_p, wait until earier processes are finished
            wait(NULL); //once this returns, it means that a process finished running so the number of processes is one less than max_p
            //so we decrement num_running and we can continue
            num_running--;
        }

        //we have enough room to create another process
        pid_t pid = fork();
        if(pid < 0){
            printf("ERROR: fork failed\n");
            break;
        }
        else if(pid == 0){ //child process runs curl
            run_curl(out_filename, url, max_time);
        }
        //process was created so there is an additional process running
        num_running++;
        //parent prints:
        printf("process %d processing line #%d\n", pid, line_num);
    }

    //deal w potential zombie processes
    while(num_running > 0){ //run while there are still processes running
        wait(NULL); //wait until a process finishes running
        num_running--; //decreemnt total number of processes running
    }

    //clean up memory
    free(buffer);
    fclose(fp);


    return 0;
}

