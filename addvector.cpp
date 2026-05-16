%%writefile vector_add_compare.cu

#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <omp.h>

__global__ void vectorAdd(float *a, float *b, float *c, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if(i < n)
    {
        c[i] = a[i] + b[i];
    }
}

#define CHECK_CUDA_ERROR(call)                           \
do                                                       \
{                                                        \
    cudaError_t err = call;                              \
                                                         \
    if(err != cudaSuccess)                               \
    {                                                    \
        fprintf(stderr,                                   \
        "CUDA Error in %s at line %d : %s\n",            \
        __FILE__, __LINE__, cudaGetErrorString(err));    \
                                                         \
        return 1;                                        \
    }                                                    \
} while(0)

int main()
{
    int n = 1 << 20;

    size_t size = n * sizeof(float);

    float *h_a = (float*)malloc(size);
    float *h_b = (float*)malloc(size);

    float *h_c_seq = (float*)malloc(size);

    float *h_c_cuda = (float*)malloc(size);

    for(int i = 0; i < n; i++)
    {
        h_a[i] = i;

        h_b[i] = i * 2;
    }

    // Sequential Vector Addition

    double seq_start = omp_get_wtime();

    for(int i = 0; i < n; i++)
    {
        h_c_seq[i] = h_a[i] + h_b[i];
    }

    double seq_end = omp_get_wtime();

    // CUDA Parallel Vector Addition

    float *d_a, *d_b, *d_c;

    CHECK_CUDA_ERROR(cudaMalloc((void**)&d_a, size));

    CHECK_CUDA_ERROR(cudaMalloc((void**)&d_b, size));

    CHECK_CUDA_ERROR(cudaMalloc((void**)&d_c, size));

    CHECK_CUDA_ERROR(
        cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice)
    );

    CHECK_CUDA_ERROR(
        cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice)
    );

    cudaEvent_t start, stop;

    cudaEventCreate(&start);

    cudaEventCreate(&stop);

    cudaEventRecord(start);

    int threadsPerBlock = 256;

    int blocksPerGrid =
        (n + threadsPerBlock - 1) / threadsPerBlock;

    vectorAdd<<<blocksPerGrid, threadsPerBlock>>>
    (d_a, d_b, d_c, n);

    CHECK_CUDA_ERROR(cudaGetLastError());

    cudaEventRecord(stop);

    cudaEventSynchronize(stop);

    float cuda_time = 0;

    cudaEventElapsedTime(&cuda_time, start, stop);

    CHECK_CUDA_ERROR(
        cudaMemcpy(h_c_cuda, d_c, size, cudaMemcpyDeviceToHost)
    );

    printf("\n===== Sequential Output =====\n");

    for(int i = 0; i < 5; i++)
    {
        printf("c[%d] = %f\n", i, h_c_seq[i]);
    }

    printf("\nSequential Time : %f seconds\n",
           seq_end - seq_start);

    printf("\n===== CUDA Parallel Output =====\n");

    for(int i = 0; i < 5; i++)
    {
        printf("c[%d] = %f\n", i, h_c_cuda[i]);
    }

    printf("\nCUDA Parallel Time : %f ms\n",
           cuda_time);

    cudaFree(d_a);

    cudaFree(d_b);

    cudaFree(d_c);

    free(h_a);

    free(h_b);

    free(h_c_seq);

    free(h_c_cuda);

    return 0;
}




//        !nvcc -Xcompiler -fopenmp vector_add_compare.cu -o vector


//          !./vector


//