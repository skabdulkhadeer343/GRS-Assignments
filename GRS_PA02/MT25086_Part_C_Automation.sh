#!/bin/bash

DURATION=10
SERVER_IP="127.0.0.1"
# Message sizes: 1KB, 32KB, 256KB, 1MB
SIZES=(1024 32768 262144 1048576) 
THREADS=(1 2 4 8)
OUTPUT_FILE="MT25086_Experiment_Results.csv"

make clean -f MT25086_Makefile
make all -f MT25086_Makefile

echo "Implementation,MsgSize,Threads,Throughput_Gbps,Latency_us,Cycles,L1_Misses,LLC_Misses,CS" > $OUTPUT_FILE

run_experiment() {
    IMPL_NAME=$1
    SERVER_BIN=$2
    CLIENT_BIN=$3
    
    echo "Starting experiments for $IMPL_NAME..."

    for SZ in "${SIZES[@]}"; do
        for TH in "${THREADS[@]}"; do
            echo "Running: $IMPL_NAME | Size: $SZ | Threads: $TH"
            
            ./$SERVER_BIN $SZ > /dev/null 2>&1 &
            SERVER_PID=$!
            sleep 1 

            ./$CLIENT_BIN $SERVER_IP $SZ $TH $DURATION > client_output.tmp &
            CLIENT_PID=$!

            perf stat -e cycles,L1-dcache-load-misses,LLC-load-misses,cs \
                -p $SERVER_PID sleep $(($DURATION - 1)) > perf_output.tmp 2>&1
            
            wait $CLIENT_PID
            
            TP=$(grep "TOTAL_THROUGHPUT" client_output.tmp | awk '{print $2}')
            LAT=$(grep "AVERAGE_LATENCY" client_output.tmp | awk '{print $2}')
            
            CYCLES=$(grep "cycles" perf_output.tmp | awk '{print $1}' | tr -d ',')
            L1=$(grep "L1-dcache-load-misses" perf_output.tmp | awk '{print $1}' | tr -d ',')
            LLC=$(grep "LLC-load-misses" perf_output.tmp | awk '{print $1}' | tr -d ',')
            CS=$(grep -w "cs" perf_output.tmp | awk '{print $1}' | tr -d ',')

            [[ "$CYCLES" =~ ^[0-9]+$ ]] || CYCLES=0
            [[ "$L1" =~ ^[0-9]+$ ]] || L1=0
            [[ "$LLC" =~ ^[0-9]+$ ]] || LLC=0
            [[ "$CS" =~ ^[0-9]+$ ]] || CS=0
            TP=${TP:-0}
            LAT=${LAT:-0}

            echo "$IMPL_NAME,$SZ,$TH,$TP,$LAT,$CYCLES,$L1,$LLC,$CS" >> $OUTPUT_FILE
            
            kill -9 $SERVER_PID 2>/dev/null
            wait $SERVER_PID 2>/dev/null
            sleep 1
        done
    done
}

run_experiment "A1_TwoCopy" "MT25086_Part_A1_Server" "MT25086_Part_A_Client"
run_experiment "A2_OneCopy" "MT25086_Part_A2_Server" "MT25086_Part_A_Client"
run_experiment "A3_ZeroCopy" "MT25086_Part_A3_Server" "MT25086_Part_A_Client"

echo "Experiments Completed. Results in $OUTPUT_FILE"
rm *.tmp

if [ -f "MT25086_Part_D_Plots.py" ]; then
    echo "Generating Plots..."
    python3 MT25086_Part_D_Plots.py
fi