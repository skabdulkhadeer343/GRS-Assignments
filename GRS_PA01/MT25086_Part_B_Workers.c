#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "MT25086_Part_B_Workers.h"

void cpu_worker(int count)
{
    double result = 0.0;
    for(int i = 0; i < count; i++)
    {
        for (int j = 0; j < 100000; j++) {
            result += sqrt(j) * tan(j);
        }
    }
    printf("%lf\n", result);
    printf("CPU Worker successfully completed\n");

}

void io_worker(int count)
{
    FILE* fp = fopen("test.txt", "w");
    if (!fp) {
        return;
    }

    for (int i = 0; i < count; i++)
        fprintf(fp, "Line %d\n", i);

    printf("IO Worker successfully completed");
    fclose(fp);
}

void mem_worker(int count)
{
    int* arr = (int*) malloc(sizeof(int)*count);

    for(int i = 0 ; i < count; i++)
    {
        *(arr+i) = i;
    }
    printf("Memory Worker successfully completed");
    free(arr);
}
