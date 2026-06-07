#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>
#include <omp.h>

#define INF 1e9

// Setting the graph size
#define N 1000

double base_dist[N][N];
double dist[N][N];

void floyd_warshall_omp(int num_threads)
{
    omp_set_num_threads(num_threads);

    for (int k = 0; k < N; k++)
    {
#pragma omp parallel for schedule(dynamic, 16)
        for (int i = 0; i < N; i++)
        {
            if (dist[i][k] == INF)
                continue;
            for (int j = 0; j < N; j++)
            {
                double via_k = dist[i][k] + dist[k][j];
                if (via_k < dist[i][j])
                    dist[i][j] = via_k;
            }
        }
    }
}

// Load graph from input.txt
int load_graph(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error: could not open '%s'\n", filename);
        return 0;
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1 || n != N)
    {
        printf("Error: expected %d x %d matrix in '%s', got size %d\n", N, N, filename, n);
        fclose(fp);
        return 0;
    }

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (fscanf(fp, "%lf", &base_dist[i][j]) != 1)
            {
                printf("Error: failed to read element [%d][%d]\n", i, j);
                fclose(fp);
                return 0;
            }
        }
    }

    fclose(fp);
    printf("Graph loaded from '%s' (%d x %d matrix)\n", filename, N, N);
    return 1;
}

// Reset the working graph for the next thread count
void reset_graph()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            dist[i][j] = base_dist[i][j];
        }
    }
}

void save_result_matrix(int threads)
{
    char filename[64];
    snprintf(filename, sizeof(filename), "output/result_matrix_%d.txt", threads);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error: could not open '%s' for writing\n", filename);
        return;
    }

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

int main()
{
    int thread_counts[] = {1, 2, 4, 8, 16};
    int num_runs = 5;
    double t1_time = 0.0;

    if (!load_graph("../input.txt"))
        return 1;

    // Open JSON file for analysing
    FILE *fp = fopen("results.json", "w");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return 1;
    }

    fprintf(fp, "{\n  \"benchmarks\": [\n");

    printf("Starting Benchmark for N=%d...\n", N);
    printf("--------------------------------------------------\n");
    printf("%-10s | %-15s | %-10s\n", "Threads", "Time (seconds)", "Speedup");
    printf("--------------------------------------------------\n");

    for (int r = 0; r < num_runs; r++)
    {
        int threads = thread_counts[r];
        reset_graph();

        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);

        floyd_warshall_omp(threads);

        clock_gettime(CLOCK_MONOTONIC, &end);
        double elapsed = (end.tv_sec - start.tv_sec) +
                         (end.tv_nsec - start.tv_nsec) / 1e9;

        // Setting the serial execution time to calucate the speedup
        t1_time = 0.8049;

        double speedup = t1_time / elapsed;

        printf("%-10d | %-15.4f | %-10.2fx\n", threads, elapsed, speedup);

        // Save the result matrix for this thread count
        save_result_matrix(threads);

        fprintf(fp, "    {\n");
        fprintf(fp, "      \"threads\": %d,\n", threads);
        fprintf(fp, "      \"execution_time\": %.4f,\n", elapsed);
        fprintf(fp, "      \"speedup\": %.4f\n", speedup);
        fprintf(fp, "    }%s\n", (r == num_runs - 1) ? "" : ",");
    }

    fprintf(fp, "  ]\n}\n");
    fclose(fp);

    printf("--------------------------------------------------\n");

    return 0;
}