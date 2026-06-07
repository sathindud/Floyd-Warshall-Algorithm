% % writefile cuda_floyd_warshall.cu
#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>

#define INF 1e9f
#define N 1024

        // GPU kernel: each thread handles one (i,j) pair
        __global__ void fw_kernel(float *dist, int k, int n)
{
    int i = blockIdx.y * blockDim.y + threadIdx.y;
    int j = blockIdx.x * blockDim.x + threadIdx.x;

    if (i >= n || j >= n)
        return;

    float via_k = dist[i * n + k] + dist[k * n + j];
    if (via_k < dist[i * n + j])
        dist[i * n + j] = via_k;
}

int main()
{
    int block_size = 64;

    // Allocate and initialize on CPU
    float *h_dist = (float *)malloc(N * N * sizeof(float));
    srand(42);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            if (i == j)
                h_dist[i * N + j] = 0;
            else if (rand() % 3 == 0)
                h_dist[i * N + j] = (rand() % 100) + 1.0f;
            else
                h_dist[i * N + j] = INF;
        }

    // Allocate on GPU
    float *d_dist;
    cudaMalloc(&d_dist, N * N * sizeof(float));

    // Copy to GPU
    cudaMemcpy(d_dist, h_dist, N * N * sizeof(float), cudaMemcpyHostToDevice);

    dim3 block(block_size, block_size);
    dim3 grid((N + block_size - 1) / block_size,
              (N + block_size - 1) / block_size);

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);
    cudaEventRecord(start);

    for (int k = 0; k < N; k++)
    {
        fw_kernel<<<grid, block>>>(d_dist, k, N);
        cudaDeviceSynchronize();
    }

    cudaEventRecord(stop);
    cudaEventSynchronize(stop);
    float ms;
    cudaEventElapsedTime(&ms, start, stop);

    // Copy result back
    cudaMemcpy(h_dist, d_dist, N * N * sizeof(float), cudaMemcpyDeviceToHost);

    printf("CUDA Floyd-Warshall: N=%d, block=%dx%d, Time=%.4f s\n",
           N, block_size, block_size, ms / 1000.0f);

    cudaFree(d_dist);
    free(h_dist);
    return 0;
}