%%writefile matrix_mul_compare.cu

#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <omp.h>

#define N 16

// ---------------- CUDA KERNEL ----------------

__global__ void matrixMulKernel(float *A,
                                float *B,
                                float *C,
                                int n)
{
    int row =
        blockIdx.y * blockDim.y + threadIdx.y;

    int col =
        blockIdx.x * blockDim.x + threadIdx.x;

    if(row < n && col < n)
    {
        float sum = 0.0f;

        for(int k = 0; k < n; k++)
        {
            sum +=
                A[row * n + k] *
                B[k * n + col];
        }

        C[row * n + col] = sum;
    }
}

// ---------------- MAIN ----------------

int main()
{
    int size = N * N * sizeof(float);

    // ---------- HOST MEMORY ----------

    float *h_A = (float*)malloc(size);

    float *h_B = (float*)malloc(size);

    float *h_C_seq = (float*)malloc(size);

    float *h_C_cuda = (float*)malloc(size);

    // ---------- INITIALIZATION ----------

    for(int i = 0; i < N * N; i++)
    {
        h_A[i] = 1.0f;

        h_B[i] = 2.0f;
    }

    // ====================================================
    //           SEQUENTIAL MATRIX MULTIPLICATION
    // ====================================================

    double seq_start = omp_get_wtime();

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            float sum = 0.0f;

            for(int k = 0; k < N; k++)
            {
                sum +=
                    h_A[i * N + k] *
                    h_B[k * N + j];
            }

            h_C_seq[i * N + j] = sum;
        }
    }

    double seq_end = omp_get_wtime();

    // ====================================================
    //              CUDA MATRIX MULTIPLICATION
    // ====================================================

    float *d_A, *d_B, *d_C;

    cudaMalloc((void**)&d_A, size);

    cudaMalloc((void**)&d_B, size);

    cudaMalloc((void**)&d_C, size);

    cudaMemcpy(d_A,
               h_A,
               size,
               cudaMemcpyHostToDevice);

    cudaMemcpy(d_B,
               h_B,
               size,
               cudaMemcpyHostToDevice);

    // CUDA TIMER

    cudaEvent_t start, stop;

    cudaEventCreate(&start);

    cudaEventCreate(&stop);

    cudaEventRecord(start);

    // Kernel Launch

    dim3 threadsPerBlock(16, 16);

    dim3 blocksPerGrid(
        (N + 15) / 16,
        (N + 15) / 16
    );

    matrixMulKernel<<<blocksPerGrid,
                      threadsPerBlock>>>
                      (d_A, d_B, d_C, N);

    cudaEventRecord(stop);

    cudaEventSynchronize(stop);

    float cuda_time = 0;

    cudaEventElapsedTime(&cuda_time,
                         start,
                         stop);

    cudaMemcpy(h_C_cuda,
               d_C,
               size,
               cudaMemcpyDeviceToHost);

    // ====================================================
    //                    OUTPUT
    // ====================================================

    printf("\n===== Sequential Result =====\n");

    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            printf("%.1f ",
                   h_C_seq[i * N + j]);
        }

        printf("\n");
    }

    printf("\nSequential Time : %f seconds\n",
           seq_end - seq_start);

    printf("\n===== CUDA Parallel Result =====\n");

    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            printf("%.1f ",
                   h_C_cuda[i * N + j]);
        }

        printf("\n");
    }

    printf("\nCUDA Parallel Time : %f ms\n",
           cuda_time);

    // ====================================================
    //                  FREE MEMORY
    // ====================================================

    cudaFree(d_A);

    cudaFree(d_B);

    cudaFree(d_C);

    free(h_A);

    free(h_B);

    free(h_C_seq);

    free(h_C_cuda);

    return 0;
}



//    !nvcc -Xcompiler -fopenmp matrix_mul_compare.cu -o matrix


 //       !./matrix









 %%writefile matrix_mul_compare.cu   // Jupyter/Colab command to save file as .cu

#include <stdio.h>                  // Standard input/output library (printf)
#include <stdlib.h>                 // Memory allocation (malloc, free)
#include <cuda_runtime.h>           // CUDA runtime functions (cudaMalloc, cudaMemcpy, etc.)
#include <omp.h>                    // OpenMP library for CPU timing (omp_get_wtime)

// Define matrix size (N x N)
#define N 16

// ====================================================
//              CUDA KERNEL FUNCTION
// ====================================================
// __global__ means this function runs on GPU
__global__ void matrixMulKernel(float *A, float *B, float *C, int n)
{
    // Calculate row index using block + thread index
    int row = blockIdx.y * blockDim.y + threadIdx.y;

    // Calculate column index using block + thread index
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    // Check boundary condition (avoid out-of-range threads)
    if(row < n && col < n)
    {
        float sum = 0.0f;   // Temporary variable for dot product

        // Standard matrix multiplication logic
        for(int k = 0; k < n; k++)
        {
            sum += A[row * n + k] * B[k * n + col];
        }

        // Store computed value in result matrix C
        C[row * n + col] = sum;
    }
}

// ====================================================
//                      MAIN FUNCTION
// ====================================================
int main()
{
    // Total memory needed for NxN matrix
    int size = N * N * sizeof(float);

    // ====================================================
    //              HOST MEMORY (CPU SIDE)
    // ====================================================

    float *h_A = (float*)malloc(size);      // Matrix A on CPU
    float *h_B = (float*)malloc(size);      // Matrix B on CPU
    float *h_C_seq = (float*)malloc(size);  // Result (Sequential CPU)
    float *h_C_cuda = (float*)malloc(size); // Result (GPU CUDA)

    // ====================================================
    //              INITIALIZE MATRICES
    // ====================================================
    // Fill matrix A with 1.0 and B with 2.0
    for(int i = 0; i < N * N; i++)
    {
        h_A[i] = 1.0f;
        h_B[i] = 2.0f;
    }

    // ====================================================
    //        SEQUENTIAL MATRIX MULTIPLICATION (CPU)
    // ====================================================
    // Start timer for CPU computation
    double seq_start = omp_get_wtime();

    // Loop for row
    for(int i = 0; i < N; i++)
    {
        // Loop for column
        for(int j = 0; j < N; j++)
        {
            float sum = 0.0f;

            // Dot product calculation
            for(int k = 0; k < N; k++)
            {
                sum += h_A[i * N + k] * h_B[k * N + j];
            }

            // Store result in CPU result matrix
            h_C_seq[i * N + j] = sum;
        }
    }

    // End CPU timer
    double seq_end = omp_get_wtime();

    // ====================================================
    //              CUDA MATRIX MULTIPLICATION
    // ====================================================

    float *d_A, *d_B, *d_C;   // Device pointers (GPU memory)

    // Allocate GPU memory for A
    cudaMalloc((void**)&d_A, size);

    // Allocate GPU memory for B
    cudaMalloc((void**)&d_B, size);

    // Allocate GPU memory for result C
    cudaMalloc((void**)&d_C, size);

    // Copy matrix A from CPU → GPU
    cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);

    // Copy matrix B from CPU → GPU
    cudaMemcpy(d_B, h_B, size, cudaMemcpyHostToDevice);

    // ====================================================
    //                  CUDA TIMER SETUP
    // ====================================================
    cudaEvent_t start, stop;      // GPU timing events

    cudaEventCreate(&start);      // Create start event
    cudaEventCreate(&stop);       // Create stop event

    cudaEventRecord(start);       // Start GPU timer

    // ====================================================
    //                  KERNEL LAUNCH
    // ====================================================

    // Each block has 16x16 = 256 threads
    dim3 threadsPerBlock(16, 16);

    // Number of blocks required to cover NxN matrix
    dim3 blocksPerGrid(
        (N + 15) / 16,
        (N + 15) / 16
    );

    // Launch CUDA kernel
    matrixMulKernel<<<blocksPerGrid, threadsPerBlock>>>(d_A, d_B, d_C, N);

    cudaEventRecord(stop);        // Stop GPU timer
    cudaEventSynchronize(stop);   // Wait until GPU finishes

    float cuda_time = 0;

    // Calculate elapsed time in milliseconds
    cudaEventElapsedTime(&cuda_time, start, stop);

    // Copy result from GPU → CPU
    cudaMemcpy(h_C_cuda, d_C, size, cudaMemcpyDeviceToHost);

    // ====================================================
    //                  OUTPUT RESULTS
    // ====================================================

    printf("\n===== Sequential Result =====\n");

    // Print first 4x4 matrix from CPU result
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            printf("%.1f ", h_C_seq[i * N + j]);
        }
        printf("\n");
    }

    // Print CPU execution time
    printf("\nSequential Time : %f seconds\n", seq_end - seq_start);

    printf("\n===== CUDA Parallel Result =====\n");

    // Print first 4x4 matrix from GPU result
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            printf("%.1f ", h_C_cuda[i * N + j]);
        }
        printf("\n");
    }

    // Print GPU execution time
    printf("\nCUDA Parallel Time : %f ms\n", cuda_time);

    // ====================================================
    //              FREE MEMORY (CLEANUP)
    // ====================================================

    cudaFree(d_A);   // Free GPU memory A
    cudaFree(d_B);   // Free GPU memory B
    cudaFree(d_C);   // Free GPU memory C

    free(h_A);       // Free CPU memory A
    free(h_B);       // Free CPU memory B
    free(h_C_seq);   // Free CPU memory result (CPU)
    free(h_C_cuda);  // Free CPU memory result (GPU)

    return 0;        // End program
}



🚀 1. Normal (Sequential) vs Parallel Time Difference
🧠 Sequential (Normal CPU)
Runs one task at a time
Example: matrix multiplication using loops
⏱ Time Complexity:

For matrix multiplication:

O(N³)
Example:

If N = 1000:

CPU does ~1 billion operations step by step

👉 Time is high (slow execution)

⚡ Parallel (GPU CUDA / Multi-core)
Many tasks run at the same time
Each thread handles one part of work
⏱ Time Complexity:

Still mathematically:

O(N³)

BUT actual time becomes:

O(N³ / number_of_threads)

👉 Real execution time is much smaller

🔥 2. Example Time Comparison

Let’s assume:

Method	Time Taken
CPU (normal)	10 seconds
GPU (CUDA parallel)	0.5 seconds
🚀 Speedup Factor:
Speedup = CPU Time / GPU Time
Speedup = 10 / 0.5 = 20x faster

👉 GPU is 20 times faster

🧠 3. What Happens Internally?
🖥 CPU (Normal Execution)
One core
Executes loops step-by-step

Example:

for i → for j → for k

👉 Everything is serial (one after another)

⚡ GPU (Parallel Execution)
Step 1: Task split

Matrix is divided into many small tasks:

Each element C[i][j] = independent task
Step 2: Threads created

Thousands of threads created:

Thread(0,0) → computes C[0][0]
Thread(0,1) → computes C[0][1]
...
Step 3: Parallel execution

All threads run simultaneously on GPU cores.

Step 4: Result combined

All outputs stored in final matrix.

📉 4. Why Time is Reduced?
✔ Because of Parallelism

Instead of 1 operation at a time:

1000 operations at same time
✔ Because GPU has many cores
CPU: 4–16 cores
GPU: 1000s of cores
✔ Because work is divided

Each thread does small independent work.

📊 5. Time Complexity vs Actual Time
Type	Complexity	Actual Time
CPU	O(N³)	High
GPU	O(N³)	Low (parallel execution)

👉 Important viva point:

Time complexity does NOT change, but execution time decreases due to parallel execution.

⚡ 6. Speedup Factor (Very Important)
Formula:
Speedup = Sequential Time / Parallel Time
Example:
CPU = 8 seconds
GPU = 1 second
Speedup = 8x
Ideal case:

If GPU has 1000 cores:

Speedup ≈ 100x to 500x (theoretical)
Real case:
Speedup ≈ 10x to 50x (due to overhead)




//🧠 1. NVCC (NVIDIA CUDA Compiler)
✅ Meaning:

NVCC is the compiler used to compile CUDA programs.

💡 Simple idea:

It converts CUDA code (.cu files) into executable programs that can run on GPU + CPU.

📌 Command example:
nvcc program.cu -o program
🎤 Viva answer:

NVCC is NVIDIA’s compiler that compiles CUDA programs and separates CPU and GPU code for execution.

⚡ 2. CUDA (Compute Unified Device Architecture)
✅ Meaning:

CUDA is a parallel computing platform developed by NVIDIA.

💡 Simple idea:

It allows you to use GPU like a super-fast parallel processor.

📌 Used for:
Matrix multiplication
AI / Deep Learning
Image processing
Scientific computing
🎤 Viva answer:

CUDA is a programming model that allows developers to use GPU for parallel processing to speed up computations.

🔥 3. OpenMP
✅ Meaning:

OpenMP is a tool used for parallel programming on CPU (multi-core processors).

💡 Simple idea:

It makes CPU run tasks in parallel using multiple cores.

📌 Example use:
#pragma omp parallel for
🎯 In your code:

Used for timing:

omp_get_wtime()
🎤 Viva answer:

OpenMP is an API used for parallel programming on CPU using multiple threads to improve performance.

🧱 4. malloc (Memory Allocation)
✅ Meaning:

malloc() is a function in C/C++ used to dynamically allocate memory.

💡 Simple idea:

It gives memory during program execution (not fixed at compile time).

📌 Example:///















Term	Use
malloc	CPU memory allocation
free	CPU memory release
cudaMalloc	GPU memory allocation
cudaMemcpy	Data transfer CPU ↔ GPU
cudaFree	GPU memory release
kernel	GPU function
thread	smallest GPU execution unit
block	group of threads
grid	group of blocks
nvcc	CUDA compiler