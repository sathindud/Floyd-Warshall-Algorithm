#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>

#define INF 1e9

int N;
double **dist;

void floyd_warshall()
{
    for (int k = 0; k < N; k++)
    {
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

void read_input(const char *filename)
{
    FILE *fin = fopen(filename, "r");
    if (!fin)
    {
        fprintf(stderr, "Error: cannot open %s\n", filename);
        exit(1);
    }

    if (fscanf(fin, "%d", &N) != 1)
    {
        fprintf(stderr, "Error: failed to read N\n");
        fclose(fin);
        exit(1);
    }

    // Allocate dynamic 2D array now that N is known
    dist = (double **)malloc(N * sizeof(double *));
    for (int i = 0; i < N; i++)
        dist[i] = (double *)malloc(N * sizeof(double));

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (fscanf(fin, "%lf", &dist[i][j]) != 1)
            {
                fprintf(stderr, "Error: failed to read element [%d][%d]\n", i, j);
                fclose(fin);
                exit(1);
            }
        }
    }

    fclose(fin);
    printf("Matrix loaded from '%s' (N=%d)\n", filename, N);
}

void write_output(const char *filename)
{
    FILE *fout = fopen(filename, "w");
    if (!fout)
    {
        fprintf(stderr, "Error: cannot open %s for writing\n", filename);
        exit(1);
    }

    fprintf(fout, "%d\n", N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (dist[i][j] >= INF)
                fprintf(fout, "INF");
            else
                fprintf(fout, "%.4f", dist[i][j]);
            if (j < N - 1)
                fprintf(fout, " ");
        }
        fprintf(fout, "\n");
    }

    fclose(fout);
    printf("Result matrix saved to '%s'\n", filename);
}

int main()
{
    read_input("../input.txt");

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    floyd_warshall();

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) +
                     (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Serial Floyd-Warshall: N=%d, Time=%.4f seconds\n", N, elapsed);

    write_output("../output.txt");

    for (int i = 0; i < N; i++)
        free(dist[i]);
    free(dist);

    return 0;
}