#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include "MT25086_Part_B_Workers.h"

#define ROLL_LAST_DIGIT 6
#define COUNT (ROLL_LAST_DIGIT * 1000)

void* thread_function(void* arg)
{
    char* worker_function = (char*) arg;

    if(strcmp(worker_function, "cpu") == 0)
        cpu_worker(COUNT);
    else if (strcmp(worker_function, "io") == 0)
        io_worker(COUNT);
    else if (strcmp(worker_function, "mem") == 0)
        mem_worker(COUNT);
    else
        printf("Invalid worker function\n");

    return NULL;
}


#pragma region Thread Creation
//Thread Creation helper function 
void threads_creation(int no_of_threads, char* worker_function)
{

    pthread_t thread_array[no_of_threads];

    for(int i = 0; i < no_of_threads; i++)
        pthread_create(&thread_array[i], NULL, thread_function, worker_function);

    for(int i = 0; i < no_of_threads; i++)
        pthread_join(thread_array[i], NULL);
}


#pragma region main
// main method
int main(int argc, char* argv[])
{
    //validating arguments
    if(argc < 3)
    {
        printf("Require no of threads and worker function\n");
        printf("Example: %s <cpu|io|mem> <no_of_threads>\n", argv[0]);
        return 0;
    }

    int total_threads = atoi(argv[2]);
    char* worker_function = argv[1];

    //helper function call to create threads
    threads_creation(total_threads, worker_function);

    return 0;
}
