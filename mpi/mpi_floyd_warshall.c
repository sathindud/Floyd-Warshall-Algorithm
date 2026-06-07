#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define INF 1e9

// Setting the graph size
#define N 1000

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int rows_per_proc = N / size;
    int start_row = rank * rows_per_proc;
    int end_row = (rank == size - 1) ? N : start_row + rows_per_proc;

    static double dist[N][N];
    static double row_k[N];

    // Rank 0 loads the full matrix from input.txt
    if (rank == 0)
    {
        FILE *fp = fopen("../input.txt", "r");
        if (fp == NULL)
        {
            printf("Error: could not open '../input.txt'\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        int n;
        if (fscanf(fp, "%d", &n) != 1 || n != N)
        {
            printf("Error: expected %d x %d matrix in '../input.txt', got size %d\n", N, N, n);
            fclose(fp);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if (fscanf(fp, "%lf", &dist[i][j]) != 1)
                {
                    printf("Error: failed to read element [%d][%d]\n", i, j);
                    fclose(fp);
                    MPI_Abort(MPI_COMM_WORLD, 1);
                }

        fclose(fp);
        printf("Graph loaded from '../input.txt' (%d x %d matrix)\n", N, N);
    }

    // Broadcast the full matrix to all processes
    MPI_Bcast(dist, N * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double t_start = MPI_Wtime();

    for (int k = 0; k < N; k++)
    {
        int owner = k / rows_per_proc;
        if (owner >= size)
            owner = size - 1;

        if (rank == owner)
            for (int j = 0; j < N; j++)
                row_k[j] = dist[k][j];

        // Broadcast row k for each iteration
        MPI_Bcast(row_k, N, MPI_DOUBLE, owner, MPI_COMM_WORLD);

        for (int i = start_row; i < end_row; i++)
        {
            if (dist[i][k] == INF)
                continue;
            for (int j = 0; j < N; j++)
            {
                double via_k = dist[i][k] + row_k[j];
                if (via_k < dist[i][j])
                    dist[i][j] = via_k;
            }
        }
    }

    if (rank == 0)
    {
        for (int p = 1; p < size; p++)
        {
            int p_start = p * rows_per_proc;
            int p_rows = (p == size - 1) ? N - p_start : rows_per_proc;

            // Receive the computed rows from each process
            MPI_Recv(dist[p_start], p_rows * N, MPI_DOUBLE, p, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    }
    else
    {
        // Send computed rows back to root
        int my_rows = end_row - start_row;
        MPI_Ssend(dist[start_row], my_rows * N, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    }

    double t_end = MPI_Wtime();

    // Rank 0 saves the result matrix to result_matrix_<size>.txt
    if (rank == 0)
    {
        printf("%.6f\n", t_end - t_start);

        char filename[64];
        snprintf(filename, sizeof(filename), "output/result_matrix_%d.txt", size);

        FILE *fp = fopen(filename, "w");
        if (fp == NULL)
        {
            printf("Error: could not open '%s' for writing\n", filename);
        }
        else
        {
            fprintf(fp, "%d\n", N);
            for (int i = 0; i < N; i++)
            {
                for (int j = 0; j < N; j++)
                {
                    if (dist[i][j] >= INF)
                        fprintf(fp, "INF");
                    else
                        fprintf(fp, "%.4f", dist[i][j]);

                    if (j < N - 1)
                        fprintf(fp, " ");
                }
                fprintf(fp, "\n");
            }
            fclose(fp);
            printf("Result matrix saved to '%s'\n", filename);
        }
    }

    MPI_Finalize();
    return 0;
}