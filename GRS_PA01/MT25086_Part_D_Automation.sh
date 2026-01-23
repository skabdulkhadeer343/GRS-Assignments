#!/bin/bash

# ---------------------------------
# CONFIGURATION
# ---------------------------------
ROLL="MT25086"
CSV_FILE="${ROLL}_Part_D_CSV.csv"

PROG_A="./process_program"
PROG_B="./thread_program"

POLL_INTERVAL=0.2

# ---------------------------------
# BUILD
# ---------------------------------
make rebuild || exit 1

# ---------------------------------
# CSV HEADER
# ---------------------------------
echo "Program+Worker+Instances,CPU_peak(%),CPU_avg(%),Mem_peak(%),Mem_avg(%),IO_read_avg(kB/s),IO_write_avg(kB/s)" > "$CSV_FILE"

# ---------------------------------
# METRIC COLLECTION FUNCTION
# ---------------------------------
collect_metrics() {
    local exec=$1
    local worker=$2
    local n=$3
    local label=$4

    echo "--------------------------------------------"
    echo "Running: $label | Worker=$worker | Count=$n"

    # ---------------------------------
    # START PROGRAM (PIN CPU 0,1)
    # ---------------------------------
    taskset -c 0,1 $exec "$worker" "$n" &
    MAIN_PID=$!

    # ---------------------------------
    # INIT METRICS
    # ---------------------------------
    CPU_PEAK=0
    MEM_PEAK=0
    CPU_SUM=0
    MEM_SUM=0
    SAMPLE_COUNT=0

    IO_R_PEAK=0
    IO_W_PEAK=0
    IO_R_SUM=0
    IO_W_SUM=0
    IO_SAMPLE_COUNT=0

    # ---------------------------------
    # POLLING LOOP
    # ---------------------------------
    while kill -0 "$MAIN_PID" 2>/dev/null; do

        # ---------- CPU & MEM ----------
        CHILD_PIDS=$(pgrep -P "$MAIN_PID" | tr '\n' ',' | sed 's/,$//')
        PIDS_TO_MONITOR="${MAIN_PID}${CHILD_PIDS:+,}${CHILD_PIDS}"

        STATS=$(top -b -n 1 -p "$PIDS_TO_MONITOR" | awk '
            BEGIN { cpu=0; mem=0 }
            $1 ~ /^[0-9]+$/ {
                cpu += $9;    # %CPU
                mem += $10;   # %MEM
            }
            END { print cpu "," mem }
        ')

        CURR_CPU=$(echo "$STATS" | cut -d',' -f1)
        CURR_MEM=$(echo "$STATS" | cut -d',' -f2)

        CURR_CPU=${CURR_CPU:-0}
        CURR_MEM=${CURR_MEM:-0}

        # Peaks
        (( $(echo "$CURR_CPU > $CPU_PEAK" | bc -l) )) && CPU_PEAK=$CURR_CPU
        (( $(echo "$CURR_MEM > $MEM_PEAK" | bc -l) )) && MEM_PEAK=$CURR_MEM

        # Averages
        CPU_SUM=$(echo "$CPU_SUM + $CURR_CPU" | bc -l)
        MEM_SUM=$(echo "$MEM_SUM + $CURR_MEM" | bc -l)
        SAMPLE_COUNT=$((SAMPLE_COUNT + 1))

        # ---------- IO (INTEGRATED) ----------
        IO_STATS=$(iostat -d -y 1 1 | awk '
            NR>6 && $1 ~ /^[a-zA-Z]/ {
                r += $3;   # rkB/s
                w += $4;   # wkB/s
            }
            END { print r "," w }
        ')

        CURR_IO_R=$(echo "$IO_STATS" | cut -d',' -f1)
        CURR_IO_W=$(echo "$IO_STATS" | cut -d',' -f2)

        CURR_IO_R=${CURR_IO_R:-0}
        CURR_IO_W=${CURR_IO_W:-0}

        # IO Peaks
        (( $(echo "$CURR_IO_R > $IO_R_PEAK" | bc -l) )) && IO_R_PEAK=$CURR_IO_R
        (( $(echo "$CURR_IO_W > $IO_W_PEAK" | bc -l) )) && IO_W_PEAK=$CURR_IO_W

        # IO Averages
        IO_R_SUM=$(echo "$IO_R_SUM + $CURR_IO_R" | bc -l)
        IO_W_SUM=$(echo "$IO_W_SUM + $CURR_IO_W" | bc -l)
        IO_SAMPLE_COUNT=$((IO_SAMPLE_COUNT + 1))

        sleep "$POLL_INTERVAL"
    done

    wait "$MAIN_PID"

    # ---------------------------------
    # FINAL AVERAGES
    # ---------------------------------
    CPU_AVG=$(echo "scale=2; $CPU_SUM / $SAMPLE_COUNT" | bc -l)
    MEM_AVG=$(echo "scale=2; $MEM_SUM / $SAMPLE_COUNT" | bc -l)

    IO_R_AVG=$(echo "scale=2; $IO_R_SUM / $IO_SAMPLE_COUNT" | bc -l)
    IO_W_AVG=$(echo "scale=2; $IO_W_SUM / $IO_SAMPLE_COUNT" | bc -l)

    # ---------------------------------
    # CSV APPEND
    # ---------------------------------
    echo "${label}+${worker}+${n},${CPU_PEAK},${CPU_AVG},${MEM_PEAK},${MEM_AVG},${IO_R_AVG},${IO_W_AVG}" >> "$CSV_FILE"

    echo "Done → CPU(avg=${CPU_AVG}%, peak=${CPU_PEAK}%) MEM(avg=${MEM_AVG}%, peak=${MEM_PEAK}%) IO(r=${IO_R_AVG}, w=${IO_W_AVG})"
}

# ---------------------------------
# EXECUTION LOOPS
# ---------------------------------
WORKERS=("cpu" "mem" "io")

# Program A: Processes (2–5)
for worker in "${WORKERS[@]}"; do
    for i in {2..5}; do
        collect_metrics "$PROG_A" "$worker" "$i" "ProgramA"
    done
done

# Program B: Threads (2–8)
for worker in "${WORKERS[@]}"; do
    for i in {2..8}; do
        collect_metrics "$PROG_B" "$worker" "$i" "ProgramB"
    done
done

# ---------------------------------
# ANALYSIS OF RESOURCES MEASURE
# ---------------------------------
[[ -f "${ROLL}_Part_D_Plotter.py" ]] && python3 "${ROLL}_Part_D_Plotter.py"
