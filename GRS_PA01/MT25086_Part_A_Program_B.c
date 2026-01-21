#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include "MT25086_Part_B_Workers.h"


#define ROLL_LAST_DIGIT 6
#define COUNT (ROLL_LAST_DIGIT * 1000)

void* thread_fuction(void* arg)
{
    char* worker_function = (char*) arg;
    printf("worker function = %s\n",worker_function);
    if(strcmp(worker_function, "cpu") == 0) cpu_worker(COUNT);
    else if (strcmp(worker_function, "io") == 0) io_worker(COUNT);
    else if (strcmp(worker_function, "mem") == 0) mem_worker(COUNT);
    else printf("Invalid worker function");
    return NULL;
}

void threads_creation(int no_of_threads, char* worker_function)
{
    pthread_t thread_array[no_of_threads];

    for(int i = 0; i < no_of_threads; i++)
    {
        pthread_create( (thread_array + i), NULL, thread_fuction, worker_function);
    }

    for(int i = 0; i < no_of_threads; i++)
    {
        pthread_join(thread_array[i], NULL);
    }
}

int main(int argc, char* argv[])
{
    if(argc < 3)
    {
        printf("Require no of threads and worker function \n ");
        printf("Example: %s <cpu|io|mem> <no_of_threads>",argv[0]);
        return 0;
    }
    int total_threads = atoi(argv[2]);
    char* worker_function = argv[1];
    printf("total_threads = %d, worker_function = %s \n", total_threads, worker_function);
    threads_creation(total_threads, worker_function);
}