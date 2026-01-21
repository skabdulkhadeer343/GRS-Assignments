#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "MT25086_Part_B_Workers.h"

void io_worker(int count)
{
    // 1. Unique .txt filename per process
    pid_t pid = getpid();
    char filename[64];
    snprintf(filename, sizeof(filename), "io_%d.txt", (int)pid);

    // 2. Open file for read + write (create/truncate)
    FILE *fp = fopen(filename, "w+");
    if (!fp) {
        perror("fopen failed in io_worker");
        return;
    }

    // 3. WRITE PHASE: write a lot of data
    //    lines = count * 50  => if count=6000, that's 300k lines (tune if heavy)
    int lines = count * 50;
    char buffer[256];

    for (int i = 0; i < lines; i++) {
        // ~60–70 bytes per line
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

    // Final flush + fsync: make data hit disk, not only cache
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
        // Optional: simulate processing
        // if (buffer[0] == 'X') { ... }
    }

    // Use total_bytes_read so compiler keeps the read loop
    if (total_bytes_read == -1) {
        printf("Impossible value: %lld\n", total_bytes_read);
    }

    // 5. Close and delete file
    fclose(fp);
    remove(filename);
}



// cpu_worker: strongly CPU‑bound [web:50][web:53]
void cpu_worker(int count)
{
    volatile double acc = 0.0;

    for (int i = 0; i < count * 50; i++) {   // scale up work
        for (int j = 1; j < 2000; j++) {
            acc += sqrt((double)j) * sin((double)j) / (cos((double)j) + 1.000001);
        }
    }
}


void mem_worker(int count)
{
    size_t n = (size_t)count * 15000;
    int *arr = malloc(n * sizeof(int));
    if (!arr) return;

    for (size_t i = 0; i < n; i++) {
        arr[i] = (int)(i & 0xFFFF);
    }

    volatile long long sum = 0;
    // More passes = longer lifetime in RAM
    for (int pass = 0; pass < 8; pass++) {
        for (size_t i = 0; i < n; i += 16) {
            sum += arr[i];
        }
    }

    sleep(1);  // keep memory resident a bit so top can see it
    free((void *)arr);
}
