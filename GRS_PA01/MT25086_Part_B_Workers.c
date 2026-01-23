#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "MT25086_Part_B_Workers.h"


#pragma region CPU WORKER
// cpu_worker: strongly CPU‑BOUND logic to measure resource utilization
void cpu_worker(int count)
{
    volatile double acc = 0.0;

    for (int i = 0; i < count * 50; i++) { 
        for (int j = 1; j < 2000; j++) {
            acc += sqrt((double)j) * sin((double)j) / (cos((double)j) + 1.000001);
        }
    }
}



#pragma region MEMORY WORKER
// mem_worker: strongly MEMORY‑BOUND logic to measure resource utilization
void mem_worker(int count)
{
    // Scale memory size based on input count
    size_t n = (size_t)count * 15000;

    // Allocate memory on heap
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        return; // Allocation failed
    }

    // Initialize array with a predictable 16-bit pattern
    for (size_t i = 0; i < n; i++) {
        arr[i] = (int)(i & 0xFFFF); //0xFFFF = 65535
    }

    // Volatile to prevent compiler from optimizing the loop away
    volatile long long sum = 0;

    // Multiple passes to amplify memory access cost
    for (int pass = 0; pass < 8; pass++) {
        for (size_t i = 0; i < n; i += 16) {
            sum += arr[i];
        }
    }

    // Keep process alive for observation (CPU/memory usage)
    sleep(1);

    // Free allocated memory
    free(arr);
}





#pragma region IO WORKER
// IO_worker: strongly IO‑BOUND logic to measure resource utilization
void io_worker(int count)
{
    // 1. Unique .txt filename per process
    pid_t pid = getpid();
    char filename[64];
    snprintf(filename, sizeof(filename), "io_worker_test_%d.txt", (int)pid);

    // 2. Open file
    FILE *fp = fopen(filename, "w+");
    if (!fp) {
        perror("fopen failed in io_worker");
        return;
    }

    // 3. WRITE PHASE:
    //    lines = count * 50  => as count=6000,So total of 300k lines
    int lines = count * 50;
    char buffer[256];

    for (int i = 0; i < lines; i++) {
        int n = snprintf(buffer, sizeof(buffer),
                         "Line %d: This is some IO test data to stress disk.\n", i);
        if (n < 0 || fputs(buffer, fp) == EOF) {
            perror("write failed in io_worker");
            fclose(fp);
            remove(filename);
            return;
        }

        // Every few thousand lines, flush to push data out more often
        if (i % 2000 == 0) {
            fflush(fp);
        }
    }

    // Final flush + fsync to make data hit disk, not only cache
    fflush(fp);
    int fd = fileno(fp);
    if (fd != -1) {
        fsync(fd);
    }

    // 4. READ PHASE: rewind and read back everything
    rewind(fp);
    long long total_bytes_read = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        total_bytes_read += (long long)strlen(buffer);
    }

    if (total_bytes_read == -1) {
        printf("Impossible value: %lld\n", total_bytes_read);
    }

    // 5. Close and delete file
    fclose(fp);
    remove(filename);
}