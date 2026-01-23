# Performance Analysis of Processes and Threads

## Overview
This project analyzes and compares the performance of **process-based** and **thread-based** programs under different workloads.  
The focus is on understanding how **CPU**, **memory**, and **disk I/O** resources behave for:
- CPU-intensive tasks  
- Memory-intensive tasks  
- I/O-intensive tasks  
- Scaling with multiple processes and threads  

The experiments were automated using scripts, and performance metrics were collected and visualized using plots.

---

## Project Structure
```
└── GRS_PA01
    ├── MT25086_Part_A_Program_A.c
    ├── MT25086_Part_A_Program_B.c
    ├── MT25086_Part_B_Workers.c
    ├── MT25086_Part_B_Workers.h
    ├── MT25086_Part_C_Automation.sh
    ├── MT25086_Part_C_CSV.csv
    ├── MT25086_Part_D_Analysis.png
    ├── MT25086_Part_D_Automation.sh
    ├── MT25086_Part_D_CSV.csv
    ├── MT25086_Part_D_Plotter.py
    ├── MT25086_Report.pdf
    ├── Makefile
    └── README.md
```


---

## Workloads Implemented
- **CPU-intensive**: Heavy computations to stress CPU usage
- **Memory-intensive**: Large memory allocation and access patterns
- **I/O-intensive**: Frequent disk read/write operations

---

## Experiment Configuration

### Part C: Resource Utilization
- Compared **processes vs threads**
- Measured:
  - CPU usage (%)
  - Memory usage
  - Disk I/O 

---

### Part D: Scaling Analysis
**Scaling configurations tested:**
- **Program A (Processes)**: 2, 3, 4, 5 processes  
- **Program B (Threads)**: 2, 3, 4, 5, 6, 7, 8 threads  

Metrics were collected for each configuration and visualized using plots.

---

## Observations (Summary)

### CPU
- Threads showed better CPU utilization due to lower context-switch overhead.
- Processes scaled less efficiently as the number increased.

### Memory
- Process-based execution consumed more memory due to separate address spaces.
- Threads shared memory, resulting in lower overall usage.

### Disk I/O
- I/O performance improved initially with scaling.
- At higher concurrency, contention caused diminishing returns.

---

## Tools & Technologies
- **Language**: C
- **Automation**: Bash scripting
- **Profiling**: `time`, `top`, `iostat`
- **Plots**: Python / GNUplot
- **Report**: LaTeX

---

## How to Run

1. Compile the programs:
```bash
make process_program <worker_function> <no_of_proccesses> 
make thread_program <worker_function> <no_of_threads>

```
Run experiments:
```bash 
./MT25086_Part_C_Automation.sh
./MT25086_Part_D_Automation.sh
```
Generate plots and include them in the LaTeX report.

## Conclusion
This project demonstrates how threads generally outperform processes in terms of CPU and memory efficiency, while both models show limitations under high I/O contention. Scaling improves performance only up to a point, after which resource contention dominates.

Author
Abdul Khadeer Shaik
M.Tech, IIIT Delhi
