%%writefile reduction_compare.cpp

#include <iostream>
#include <omp.h>
#include <climits>

using namespace std;

// ---------------- SEQUENTIAL ----------------

void sequential_operations(int arr[], int n)
{
    int min_value = INT_MAX;
    int max_value = INT_MIN;
    int sum = 0;

    // Start Sequential Time
    double seq_start = omp_get_wtime();

    for(int i = 0; i < n; i++)
    {
        if(arr[i] < min_value)
        {
            min_value = arr[i];
        }

        if(arr[i] > max_value)
        {
            max_value = arr[i];
        }

        sum += arr[i];
    }

    double average = (double)sum / n;

    // Stop Sequential Time
    double seq_end = omp_get_wtime();

    cout << "\n===== Sequential Results =====\n";

    cout << "Minimum Value : " << min_value << endl;
    cout << "Maximum Value : " << max_value << endl;
    cout << "Sum           : " << sum << endl;
    cout << "Average       : " << average << endl;

    cout << "Sequential Time : "
         << seq_end - seq_start
         << " seconds\n";
}

// ---------------- PARALLEL ----------------

void parallel_operations(int arr[], int n)
{
    int min_value = INT_MAX;
    int max_value = INT_MIN;
    int sum = 0;

    // Start Parallel Time
    double par_start = omp_get_wtime();

    // Minimum
    #pragma omp parallel for reduction(min:min_value)
    for(int i = 0; i < n; i++)
    {
        if(arr[i] < min_value)
        {
            min_value = arr[i];
        }
    }

    // Maximum
    #pragma omp parallel for reduction(max:max_value)
    for(int i = 0; i < n; i++)
    {
        if(arr[i] > max_value)
        {
            max_value = arr[i];
        }
    }

    // Sum
    #pragma omp parallel for reduction(+:sum)
    for(int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    double average = (double)sum / n;

    // Stop Parallel Time
    double par_end = omp_get_wtime();

    cout << "\n===== Parallel Results =====\n";

    cout << "Minimum Value : " << min_value << endl;
    cout << "Maximum Value : " << max_value << endl;
    cout << "Sum           : " << sum << endl;
    cout << "Average       : " << average << endl;

    cout << "Parallel Time : "
         << par_end - par_start
         << " seconds\n";
}

// ---------------- MAIN ----------------

int main()
{
    int *arr, n;

    cout << "\nEnter total no of elements => ";
    cin >> n;

    arr = new int[n];

    cout << "\nEnter elements => ";

    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    sequential_operations(arr, n);

    parallel_operations(arr, n);

    return 0;
}





//     !g++ -fopenmp reduction_compare.cpp -o reduction


//     !nvcc -Xcompiler -fopenmp reduction_compare.cpp -o reduction

//    !./reduction






🧠 1. First Understand the Problem Statement

👉 You are given an array like:

A = [4, 2, 9, 1, 7, 5, 3]

You must find:

Min = 1
Max = 9
Sum = 31
Average = 31 / 7 = 4.42
🧠 2. What is “Normal Method”?

In normal (sequential) programming:

for each element:
    update min
    update max
    add to sum
⏱ Time Complexity:
O(n)
Example (single thread):
Step-by-step:
check 4 → update
check 2 → update
check 9 → update
...

👉 Only ONE CPU core is working.

⚡ 3. What is Parallel Method?

Instead of one loop doing everything:

👉 We split array into multiple parts
👉 Each part is processed by different threads (CPU cores)

Example:

Array: [4, 2, 9, 1, 7, 5, 3]

Thread 1 → [4, 2]
Thread 2 → [9, 1]
Thread 3 → [7, 5, 3]

Each thread computes:

local min
local max
local sum

Then we combine results.

🔥 4. What is Parallel Reduction?

👉 Reduction = combining results from multiple threads into one final result

So instead of computing everything in one loop:

We do:

Step 1: Local computation

Each thread computes:

Thread 1 → min=2, max=4, sum=6
Thread 2 → min=1, max=9, sum=10
Thread 3 → min=3, max=7, sum=15
Step 2: Reduction (merge step)

Now combine:

Final Min = min(2,1,3) = 1
Final Max = max(4,9,7) = 9
Final Sum = 6 + 10 + 15 = 31
Final Avg = 31 / 7
⚡ 5. Why is this faster than normal?

Because:

Normal way:
1 CPU core does all work
Time = O(n)
Parallel way:
Multiple CPU cores work simultaneously
Time ≈ O(n / number_of_threads)
📊 6. Speedup Concept
Speedup formula:
Speedup = Time(sequential) / Time(parallel)

Example:

Method	Time
Normal	100 ms
Parallel (4 threads)	30 ms

👉 Speedup ≈ 3.3x

🧠 7. Important Related Terms
🔹 1. Thread

A lightweight worker inside CPU.

🔹 2. Parallelism

Doing multiple tasks at the same time.

🔹 3. OpenMP

A library in C/C++ used for parallel programming.

Example:

#pragma omp parallel for
🔹 4. CUDA

Used for GPU parallel processing (thousands of threads).

🔹 5. Reduction Operation

Combining multiple values into one:

Operation	Example
sum	1+2+3
min	smallest value
max	largest value
🔹 6. Synchronization

Ensures threads do not conflict when merging results.

Example:

Without sync → wrong sum
With sync → correct result
🔹 7. Critical Section

Part of code where only one thread can enter at a time.

⚡ 8. Why this problem is important?

This is used in:

Big Data (Hadoop, Spark)
GPU computing (CUDA)
AI training
Image processing
Scientific simulations
🧠 9. Simple Real-Life Analogy

Imagine you have 1000 books to count pages:

Normal:

👉 One person counts all books → slow

Parallel:

👉 10 people each count 100 books
👉 Then combine results → fast

🚀 Final Summary

This problem teaches:

👉 How to split data into chunks
👉 How multiple threads compute partial results
👉 How to merge results (reduction)
👉 How performance improves using parallelism

If you want next step, I can show:










FULL CODE EXPLANATION (COMMENT FORMAT)
%%writefile reduction_compare.cpp

👉 Jupyter magic command

Writes code into file reduction_compare.cpp
#include <iostream>   // For input-output (cout, cin)
#include <omp.h>      // OpenMP library for parallel programming
#include <climits>    // For INT_MAX and INT_MIN constants
using namespace std;

👉 Avoid writing std::cout, std::cin every time

================================
🔵 SEQUENTIAL FUNCTION
================================
void sequential_operations(int arr[], int n)

👉 Function takes:

arr[] → array
n → size of array
int min_value = INT_MAX;

👉 Start with largest possible integer
So any number will be smaller

Example:

INT_MAX = 2147483647
int max_value = INT_MIN;

👉 Start with smallest possible integer
So any number will be larger

int sum = 0;

👉 Stores total sum of array

double seq_start = omp_get_wtime();

👉 Start timer (OpenMP function)

📌 Meaning:

Measures execution time
Returns time in seconds
for(int i = 0; i < n; i++)

👉 Normal loop (single thread execution)

🔽 MIN LOGIC
if(arr[i] < min_value)
{
    min_value = arr[i];
}

👉 If current element is smaller → update min

🔼 MAX LOGIC
if(arr[i] > max_value)
{
    max_value = arr[i];
}

👉 If current element is larger → update max

➕ SUM LOGIC
sum += arr[i];

👉 Add all elements one by one

double average = (double)sum / n;

👉 Convert sum to double to avoid integer division

double seq_end = omp_get_wtime();

👉 Stop timer

📤 OUTPUT SECTION
cout << "\n===== Sequential Results =====\n";

👉 Prints header

cout << "Minimum Value : " << min_value << endl;
cout << "Maximum Value : " << max_value << endl;
cout << "Sum           : " << sum << endl;
cout << "Average       : " << average << endl;

👉 Prints results

cout << "Sequential Time : " << seq_end - seq_start << " seconds\n";

👉 Time taken = end - start

================================
🟢 PARALLEL FUNCTION (IMPORTANT)
================================
void parallel_operations(int arr[], int n)

👉 Same input, but uses multiple threads

int min_value = INT_MAX;
int max_value = INT_MIN;
int sum = 0;

👉 Same initialization as sequential

double par_start = omp_get_wtime();

👉 Start parallel timer

⚡ MINIMUM (PARALLEL REDUCTION)
#pragma omp parallel for reduction(min:min_value)
💡 Meaning:
#pragma omp → OpenMP directive
parallel for → run loop in multiple threads
reduction(min:min_value) → combine results using MIN operation
for(int i = 0; i < n; i++)

👉 Loop is split among threads

if(arr[i] < min_value)
{
    min_value = arr[i];
}

👉 Each thread finds local minimum
Then OpenMP combines all → final min

⚡ MAXIMUM (REDUCTION)
#pragma omp parallel for reduction(max:max_value)

👉 Same idea but finds maximum

⚡ SUM (MOST IMPORTANT REDUCTION)
#pragma omp parallel for reduction(+:sum)

👉 + means addition reduction

Each thread calculates partial sum → merged later

sum += arr[i];

👉 Adds values in parallel safely

double average = (double)sum / n;

👉 Final average after sum is ready

double par_end = omp_get_wtime();

👉 Stop parallel timer

📤 OUTPUT

Same as sequential but labeled:

cout << "\n===== Parallel Results =====\n";
================================
🔴 MAIN FUNCTION
================================
int main()

👉 Program starts here

int *arr, n;

👉 Dynamic array pointer + size

cout << "\nEnter total no of elements => ";
cin >> n;

👉 Take input size

arr = new int[n];

👉 Dynamic memory allocation

for(int i = 0; i < n; i++)
{
    cin >> arr[i];
}

👉 Input array elements

sequential_operations(arr, n);

👉 Call normal version first

parallel_operations(arr, n);

👉 Then call parallel version






/*%%writefile reduction_compare.cpp
// This writes the program into a file named reduction_compare.cpp in Jupyter

#include <iostream>   // used for input (cin) and output (cout)
#include <omp.h>      // OpenMP library used for parallel programming and timing functions
#include <climits>    // provides INT_MAX and INT_MIN constants

using namespace std;  // allows using cout, cin without std::

void sequential_operations(int arr[], int n)
{
    // function to perform operations using single thread (normal execution)

    int min_value = INT_MAX;   // initialize min with largest possible integer so any array value will be smaller
    int max_value = INT_MIN;   // initialize max with smallest possible integer so any array value will be larger
    int sum = 0;               // variable to store sum of all elements

    double seq_start = omp_get_wtime();  
    // start timer before sequential execution

    for(int i = 0; i < n; i++)   // loop through all elements one by one (single thread)
    {
        if(arr[i] < min_value)   // check if current element is smaller than min
        {
            min_value = arr[i];  // update min
        }

        if(arr[i] > max_value)   // check if current element is greater than max
        {
            max_value = arr[i];  // update max
        }

        sum += arr[i];  // add current element to sum
    }

    double average = (double)sum / n;  // calculate average after loop ends

    double seq_end = omp_get_wtime();  
    // stop timer after sequential execution

    cout << "\n===== Sequential Results =====\n";
    cout << "Minimum Value : " << min_value << endl;  // print minimum value
    cout << "Maximum Value : " << max_value << endl;  // print maximum value
    cout << "Sum           : " << sum << endl;        // print sum
    cout << "Average       : " << average << endl;    // print average
    cout << "Sequential Time : " << seq_end - seq_start << " seconds\n";  
    // print total time taken by sequential execution
}

void parallel_operations(int arr[], int n)
{
    // function to perform operations using multiple threads (parallel execution)

    int min_value = INT_MAX;   // same initialization as sequential
    int max_value = INT_MIN;
    int sum = 0;

    double par_start = omp_get_wtime();  
    // start timer for parallel execution

    #pragma omp parallel for reduction(min:min_value)
    // OpenMP directive:
    // - parallel for → divides loop among multiple threads
    // - reduction(min:min_value) → safely combines minimum values from all threads

    for(int i = 0; i < n; i++)
    {
        if(arr[i] < min_value)   // each thread checks its portion
        {
            min_value = arr[i];  // local update, later merged safely
        }
    }

    #pragma omp parallel for reduction(max:max_value)
    // same concept but for maximum value using reduction(max)

    for(int i = 0; i < n; i++)
    {
        if(arr[i] > max_value)
        {
            max_value = arr[i];
        }
    }

    #pragma omp parallel for reduction(+:sum)
    // reduction(+:sum) means all threads compute partial sum and then add safely

    for(int i = 0; i < n; i++)
    {
        sum += arr[i];  // each thread adds its portion
    }

    double average = (double)sum / n;  // compute average after parallel sum

    double par_end = omp_get_wtime();  
    // stop timer for parallel execution

    cout << "\n===== Parallel Results =====\n";
    cout << "Minimum Value : " << min_value << endl;  // final reduced min
    cout << "Maximum Value : " << max_value << endl;  // final reduced max
    cout << "Sum           : " << sum << endl;        // final reduced sum
    cout << "Average       : " << average << endl;    // computed average
    cout << "Parallel Time : " << par_end - par_start << " seconds\n";  
    // prints time taken by parallel execution
}

int main()
{
    int *arr, n;  
    // arr is dynamic array pointer, n is size

    cout << "\nEnter total no of elements => ";
    cin >> n;  
    // input size of array

    arr = new int[n];  
    // allocate memory dynamically for array

    cout << "\nEnter elements => ";
    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];  
        // input array elements
    }

    sequential_operations(arr, n);  
    // call normal sequential function first

    parallel_operations(arr, n);  
    // then call parallel version for comparison

    return 0;  
    // end of program
}

// Compilation Commands:
// g++ -fopenmp reduction_compare.cpp -o reduction   -> compile with OpenMP support
// ./reduction                                       -> run program*/





🧠 Meaning of #pragma

👉 pragma means “pragmatic instruction”
👉 It tells the compiler: “do something in a special way”