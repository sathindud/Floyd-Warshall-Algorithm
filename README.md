# Parallel Floyd-Warshall Algorithm Implementations

This project provides four different implementations of paralizing the Floyd-Warshall algorithm for finding all-pairs shortest paths in a weighted directed graph:

- **Serial:** A standard, single-threaded implementation.
- **OpenMP:** A parallel implementation using OpenMP for shared-memory parallelism.
- **MPI:** A parallel implementation using MPI for distributed-memory parallelism.
- **CUDA:** A parallel implementation using CUDA for GPU-based parallelism.

## Project Structure

The project is organized into the following directories:

```
.
├── comparitive_results
│   ├── Justification.txt
│   └── plot_benchmarks.py
├── cuda
│   ├── cuda_floyd_warshall.c
│   └── ...
├── input.txt
├── mpi
│   ├── Makefile
│   ├── mpi_floyd_warshall.c
│   └── ...
├── openMP
│   ├── Makefile
│   ├── openmp_floyd_warshall.c
│   └── ...
└── serial
    ├── floyd_warshall_serial.c
    └── ...
```

- `input.txt`: The input file containing the adjacency matrix of the graph.
- `serial/`: Contains the serial implementation.
- `openMP/`: Contains the OpenMP implementation.
- `mpi/`: Contains the MPI implementation.
- `cuda/`: Contains the CUDA implementation.
- `comparitive_results/`: Contains scripts for comparative analysis of the results.

## Building and Running

### Input Format

The `input.txt` file should contain the adjacency matrix of the graph. The first line should be the number of vertices, followed by the matrix. Use a large number (e.g., 99999) to represent infinity (no direct path).

Example `input.txt` for a 4-vertex graph:

```
4
0 5 99999 10
99999 0 3 99999
99999 99999 0 1
99999 99999 99999 0
```

### Serial Implementation

1.  **Navigate to the `serial` directory:**
    ```bash
    cd serial
    ```
2.  **Compile the code:**
    ```bash
    gcc -o serial floyd_warshall_serial.c
    ```
3.  **Run the executable:**
    ```bash
    ./serial
    ```
    The output will be saved in `../output.txt`.

### OpenMP Implementation

1.  **Navigate to the `openMP` directory:**
    ```bash
    cd openMP
    ```
2.  **Build using the Makefile:**
    ```bash
    make
    ```
3.  **Run the executable:**

    ```bash
    make run
    ```

    This will generate result matrices in the `output/` directory.

    **Test the generated output is correct:**

    ```bash
    make test
    ```

    This will compare each bench mark resulting matrix with the serial implementation output matrix using a python script.

    **Gerenate the Plots**

    ```bash
    make plot
    ```

### MPI Implementation

1.  **Navigate to the `mpi` directory:**
    ```bash
    cd mpi
    ```
2.  **Build using the Makefile:**
    ```bash
    make
    ```
3.  **Run using `mpirun`:**

    ```bash
    make run
    ```

    **Test the generated output is correct:**

    ```bash
    make test
    ```

    This will compare each bench mark resulting matrix with the serial implementation output matrix using a python script.

    **Gerenate the Plots**

    ```bash
    make plot
    ```

### CUDA Implementation

CUDA implemetation was done in google colab envirionment. folder contains the notebook file which downloaded from the collab.

To get the same output.

1. Upload the notebook file to the google collab
2. Uplad the input and output text files from the root folder to run test cases.
3. Change the run time to T4 GPU
4. Press Run all.

Note: foldet contains a result.json file which I downloaded after executing the file to run the comparitive analysis.

## Comparative Analysis

The `comparitive_results/plot_benchmarks.py` script generates plots to compare the execution times and speedups of the different implementations.

`Justification.txt` has my justification about why cuda is the best implementation and strengths and weakness for each implemetntation.

1.  **Make sure you have run all the implementations** to generate the `results.json` files in their respective directories (`openMP`, `mpi`, `cuda`). The serial execution time is read from the `serial/` directory's `output.txt`.

2.  **Navigate to the `comparitive_results` directory:**

    ```bash
    cd comparitive_results
    ```

3.  **Run the Python script:**
    ```bash
    python3 plot_benchmarks.py
    ```

This will generate `execution_time.png` and `speedup.png` in the `comparitive_results` directory, showing the performance comparison.
