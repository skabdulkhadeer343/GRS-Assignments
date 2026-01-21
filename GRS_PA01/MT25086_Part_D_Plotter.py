import pandas as pd
import matplotlib.pyplot as plt

def generate_plots():
    csv_file = "MT25086_Part_D_CSV.csv"

    try:
        df = pd.read_csv(csv_file)

        # Split combined column
        split_data = df['Program+Worker+Instances'].str.split('+', expand=True)
        df['Program'] = split_data[0]
        df['Worker'] = split_data[1]
        df['Instances'] = pd.to_numeric(split_data[2])

    except Exception as e:
        print(f"Error loading CSV: {e}")
        return

    # Create 4 subplots
    fig, axes = plt.subplots(4, 1, figsize=(11, 18))
    fig.tight_layout(pad=6.0)

    workers = ['cpu', 'mem', 'io']
    programs = ['ProgramA', 'ProgramB']
    colors = {'ProgramA': 'blue', 'ProgramB': 'green'}

    # ---------------- CPU ----------------
    ax = axes[0]
    for prog in programs:
        cpu_df = df[(df['Worker'] == 'cpu') & (df['Program'] == prog)].sort_values('Instances')
        ax.plot(cpu_df['Instances'], cpu_df['CPU_avg(%)'],
                marker='o', color=colors[prog], label=f"{prog} Avg")
        ax.plot(cpu_df['Instances'], cpu_df['CPU_peak(%)'],
                linestyle='--', color=colors[prog], label=f"{prog} Peak")

    ax.axhline(y=200, color='red', linestyle=':', label='2-Core Limit')
    ax.set_title("CPU Scaling Analysis")
    ax.set_xlabel("Number of Instances")
    ax.set_ylabel("CPU Usage (%)")
    ax.legend()
    ax.grid(alpha=0.3)

    # ---------------- MEMORY ----------------
    ax = axes[1]
    for prog in programs:
        mem_df = df[(df['Worker'] == 'mem') & (df['Program'] == prog)].sort_values('Instances')
        ax.plot(mem_df['Instances'], mem_df['Mem_avg(%)'],
                marker='o', color=colors[prog], label=f"{prog} Avg")
        ax.plot(mem_df['Instances'], mem_df['Mem_peak(%)'],
                linestyle='--', color=colors[prog], label=f"{prog} Peak")

    ax.set_title("Memory Scaling Analysis")
    ax.set_xlabel("Number of Instances")
    ax.set_ylabel("Memory Usage (%)")
    ax.legend()
    ax.grid(alpha=0.3)

    # ---------------- IO READ ----------------
    ax = axes[2]
    for prog in programs:
        io_df = df[(df['Worker'] == 'io') & (df['Program'] == prog)].sort_values('Instances')
        ax.plot(io_df['Instances'], io_df['IO_read_avg(kB/s)'],
                marker='o', color=colors[prog], label=f"{prog}")

    ax.set_title("Disk IO Read Throughput")
    ax.set_xlabel("Number of Instances")
    ax.set_ylabel("Read Throughput (kB/s)")
    ax.legend()
    ax.grid(alpha=0.3)

    # ---------------- IO WRITE ----------------
    ax = axes[3]
    for prog in programs:
        io_df = df[(df['Worker'] == 'io') & (df['Program'] == prog)].sort_values('Instances')
        ax.plot(io_df['Instances'], io_df['IO_write_avg(kB/s)'],
                marker='o', color=colors[prog], label=f"{prog}")

    ax.set_title("Disk IO Write Throughput")
    ax.set_xlabel("Number of Instances")
    ax.set_ylabel("Write Throughput (kB/s)")
    ax.legend()
    ax.grid(alpha=0.3)

    plt.savefig("MT25086_Part_D_Analysis.png", dpi=300)
    print("✅ Success: Analysis plot saved as MT25086_Part_D_Analysis.png")


if __name__ == "__main__":
    generate_plots()
