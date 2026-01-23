#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "MT25086_Part_B_Workers.h"

#define ROLL_LAST_DIGIT 6
#define COUNT (ROLL_LAST_DIGIT * 1000)


#pragma region Processes Creation
//Helper function to create Child Process
void processes_Creation(int no_of_processes, char* worker)
{
    pid_t id;
    for(int i = 0 ; i < no_of_processes; i++)
    {
        //child process
        if((id = fork()) == 0)
        {
            if(strcmp(worker, "cpu") == 0) cpu_worker(COUNT);
            else if (strcmp(worker, "io") == 0) io_worker(COUNT);
            else if (strcmp(worker, "mem") == 0) mem_worker(COUNT);
            else exit(EXIT_FAILURE);
            exit(0);
        }
        
    }

    // Waiting for process
    
    for(int i = 0; i < no_of_processes; i++)
    {
        wait(NULL);
    }

    
}


#pragma region main
// Main Function
int main(int argc, char* argv[])
{
    //Command line Argument Validation
    if(argc < 3)
    {
        printf("To Run this process we need 2 arguments worker function and no of processes");
        printf("Example Usage: %s <cpu|io|mem> <no_of_processes>",argv[0]);
        return 0;
    }

    int total_processes = atoi(argv[2]);
    char* worker_function = argv[1];

    //helper function call
    processes_Creation(total_processes, worker_function);
}