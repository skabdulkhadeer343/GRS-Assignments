import matplotlib.pyplot as plt

# --- SYSTEM CONFIGURATION ---
SYSTEM_CONFIG = "System: Ubuntu 22.04 | 8-core CPU | TCP localhost | perf stat"

sizes_kb = [1, 32, 256, 1024]

# ===============================
# 8-THREAD DATA FOR ALL METRICS
# ===============================

# Throughput (Gbps) – 8 Threads
tp_a1 = [20.21, 45.91, 40.60, 25.89]
tp_a2 = [13.87, 45.54, 41.09, 25.93]
tp_a3 = [3.20, 48.51, 27.99, 18.49]

# latency (µs) – 8 Threads
lat_a1 = [3.24, 45.67, 413.19, 2591.93]
lat_a2 = [4.72, 46.05, 408.29, 2587.15]
lat_a3 = [20.44, 43.23, 599.26, 3628.12]

# LLC Cache Misses – 8 Threads
llc_a1 = [5169472, 31405265, 187694259, 308482785]
llc_a2 = [2305295, 30166054, 231379561, 308975533]
llc_a3 = [476117, 3259491, 5849853, 47428179]

# CPU Cycles – 8 Threads
cycles_a1 = [86509308630, 60145444632, 69817273196, 62836225402]
cycles_a2 = [86507703008, 62184897156, 76218412900, 63254225221]
cycles_a3 = [98398271824, 34495291892, 8314194705, 33052381441]



sizes_bytes = [1024, 32768, 262144, 1048576]

cpb_a1 = [cycles_a1[i] / sizes_bytes[i] for i in range(4)]
cpb_a2 = [cycles_a2[i] / sizes_bytes[i] for i in range(4)]
cpb_a3 = [cycles_a3[i] / sizes_bytes[i] for i in range(4)]

# --- PLOTTING FUNCTION ---
def finalize_plot(title, xlabel, ylabel, filename):
    plt.title(title, fontsize=12, fontweight='bold')
    plt.xlabel(xlabel)
    plt.ylabel(ylabel)
    plt.legend()
    plt.grid(True, linestyle='--', alpha=0.4)
    plt.figtext(0.5, 0.01, SYSTEM_CONFIG, ha='center', fontsize=8, color='gray')
    plt.tight_layout(rect=[0, 0.05, 1, 1])
    plt.savefig(filename)
    plt.close()

# ===============================
# Plot 1: Throughput
# ===============================
plt.figure(figsize=(8, 5))
plt.plot(sizes_kb, tp_a1, marker='s', label='A1: Two-Copy')
plt.plot(sizes_kb, tp_a2, marker='o', label='A2: One-Copy')
plt.plot(sizes_kb, tp_a3, marker='^', label='A3: Zero-Copy')
finalize_plot(
    "Throughput vs Message Size (8 Threads)",
    "Message Size (KB)",
    "Throughput (Gbps)",
    "1_Throughput.png"
)

# ===============================
# Plot 2: Latency
# ===============================
plt.figure(figsize=(8, 5))
plt.plot(sizes_kb, lat_a1, marker='s', label='A1: Two-Copy')
plt.plot(sizes_kb, lat_a2, marker='o', label='A2: One-Copy')
plt.plot(sizes_kb, lat_a3, marker='^', label='A3: Zero-Copy')
finalize_plot(
    "Latency vs Message Size (8 Threads)",
    "Message Size (KB)",
    "Latency (us)",
    "2_Latency.png"
)

# ===============================
# Plot 3: LLC Misses
# ===============================
plt.figure(figsize=(8, 5))
plt.plot(sizes_kb, llc_a1, marker='s', label='A1: Two-Copy')
plt.plot(sizes_kb, llc_a2, marker='o', label='A2: One-Copy')
plt.plot(sizes_kb, llc_a3, marker='^', label='A3: Zero-Copy')
finalize_plot(
    "LLC Cache Misses vs Message Size (8 Threads)",
    "Message Size (KB)",
    "LLC Misses",
    "3_Cache_Misses.png"
)

# ===============================
# Plot 4: Cycles Per Byte
# ===============================
plt.figure(figsize=(8, 5))
plt.plot(sizes_kb, cpb_a1, marker='s', label='A1: Two-Copy')
plt.plot(sizes_kb, cpb_a2, marker='o', label='A2: One-Copy')
plt.plot(sizes_kb, cpb_a3, marker='^', label='A3: Zero-Copy')
finalize_plot(
    "CPU Cycles per Byte vs Message Size (8 Threads)",
    "Message Size (KB)",
    "Cycles / Byte",
    "4_Efficiency.png"
)

print("Generated 4 plots using 8-thread data for all message sizes.")
