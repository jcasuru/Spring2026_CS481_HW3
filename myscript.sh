#!/bin/bash

# Clean environment
module purge
module load openmpi/4.1.7-gcc12

# Compile
mpicc HW3.c -o HW3

# Scratch directory
SCRATCH_DIR=/scratch/$USER/hw3_outputs
mkdir -p $SCRATCH_DIR

# Input parameters
BOARD_SIZE=5120
MAX_GEN=5000

# Process counts
procs=(1 2 4 8 16 32)

echo "Starting all MPI runs..."

for p in "${procs[@]}"
do
    echo "=============================="
    echo "Running with $p processes"
    echo "=============================="

    for run in 1 2 3
    do
        echo "Run $run with $p processes"

        OUTPUT_FILE=$SCRATCH_DIR/output_${p}_${run}.txt
        LOG_FILE=$SCRATCH_DIR/log_${p}_${run}.txt

        mpiexec -n $p ./HW3 $BOARD_SIZE $MAX_GEN $OUTPUT_FILE > $LOG_FILE 2>&1
    done
done

echo "All runs completed."
