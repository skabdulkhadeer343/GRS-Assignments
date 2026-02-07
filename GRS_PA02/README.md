# PA02: Analysis of Network I/O Primitives using "perf"

## Project Overview
This project explores the performance and micro-architectural impact of different network I/O paradigms in a Linux environment. By implementing a multithreaded server-client model, we compare three socket primitives:
1.  **A1: Two-Copy (Baseline)** - Standard `send()`/`recv()`.
2.  **A2: One-Copy (Gather I/O)** - Optimized using `sendmsg()` with `iovec`.
3.  **A3: Zero-Copy (Memory Pinning)** - High-performance I/O using `MSG_ZEROCOPY`.

The objective is to analyze how these primitives scale with message sizes (1KB to 1MB) and thread counts (1 to 8) using the Linux `perf` tool for hardware-level profiling.

## Repository Structure
- `/src`: Implementation of the multithreaded server and client.
- `/scripts`: Automation runner (`MT25086_Part_C_Runner.sh`) for batch experiments.
- `/results`: Raw CSV data and generated visualization plots.
- `Report_MT25086.pdf`: Detailed technical analysis and conclusion.

## Key Findings
Based on the experimental data collected on an Intel i5-1135G7 system:

### 1. Throughput Dynamics
* **Zero-Copy (A3)** dominates for payloads between **32KB and 256KB**, peaking near **90+ Gbps** on localhost tests.
* For small messages (**1KB**), **Two-Copy (A1)** is significantly faster (**20.21 Gbps**) than A3 (**3.20 Gbps**) due to the high administrative overhead of page pinning in the kernel.

### 2. Micro-architectural Benefits
* **Cache Integrity**: A3 (Zero-Copy) maintains a flat LLC miss profile (peaking at **~0.47e8** misses) because it bypasses the CPU cache via DMA. In contrast, A1 and A2 flush the cache, causing misses to exceed **3.0e8** for 1MB messages.
* **CPU Efficiency**: At 1MB, A3 is roughly **47% more efficient** than A1, consuming only **3.3e10 cycles** compared to A1's **6.2e10 cycles**.



### 3. Latency & Scalability
* Latency increases linearly with thread count across all implementations.
* **A3 Context Switch Spike**: At 8 threads and 1KB messages, A3 triggered **777,398 context switches**, an order of magnitude higher than A1's **74,266**. This is due to threads yielding while waiting for completion notifications from the kernel error queue.



## How to Run
1.  **Compile**:
    ```bash
    gcc -pthread server.c -o server
    gcc -pthread client.c -o client
    ```
2.  **Automated Profiling**:
    Ensure `perf` is installed and permissions are set (`kernel.perf_event_paranoid=-1`).
    ```bash
    ./scripts/MT25086_Part_C_Runner.sh
    ```
3.  **Visualize**:
    The results will be stored in `results.csv`. Use the provided Python script to generate the plots.

## Conclusion
Use **Two-Copy (A1)** for high-frequency, small-packet workloads to minimize software overhead. Use **Zero-Copy (A3)** for bulk data transfers to maximize CPU efficiency and prevent cache thrashing.

---
**Author:** Roll No: MT25086  
**Course:** Graduate Systems (CSE638)