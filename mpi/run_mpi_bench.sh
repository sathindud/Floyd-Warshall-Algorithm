#!/bin/bash

# Initialize JSON file
echo "{" > results.json
echo "  \"benchmarks\": [" >> results.json

PROCS=(1 2 4 8 16)
NUM_RUNS=${#PROCS[@]}
T1_TIME=0

echo "Starting MPI Benchmark..."
echo "--------------------------------------------------"
printf "%-10s | %-15s | %-10s\n" "Procs" "Time (seconds)" "Speedup"
echo "--------------------------------------------------"

for i in "${!PROCS[@]}"; do
    p=${PROCS[$i]}
    
    RAW_OUTPUT=$(mpirun --oversubscribe -np $p ./mpi)

    TIME=$(echo "$RAW_OUTPUT" | grep -oE '[0-9]+\.[0-9]+' | tail -n 1)

    # set the speed up time from the serial program.
    T1_TIME=0.8049

    SPEEDUP=$(awk "BEGIN {printf \"%.4f\", $T1_TIME / $TIME}")

    printf "%-10d | %-15.4f | %-10.2fx\n" "$p" "$TIME" "$SPEEDUP"

    echo "    {" >> results.json
    echo "      \"threads\": $p," >> results.json
    echo "      \"execution_time\": $TIME," >> results.json
    echo "      \"speedup\": $SPEEDUP" >> results.json
    
    if [ $i -eq $((NUM_RUNS-1)) ]; then
        echo "    }" >> results.json
    else
        echo "    }," >> results.json
    fi
done

echo "  ]" >> results.json
echo "}" >> results.json

echo "--------------------------------------------------"
