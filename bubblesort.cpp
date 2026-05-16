%%writefile bubble_compare.cpp

#include<iostream>
#include<stdlib.h>
#include<omp.h>

using namespace std;

void sequential_bubble(int *, int);
void parallel_bubble(int *, int);
void swap(int &, int &);

// ---------------- SEQUENTIAL BUBBLE SORT ----------------

void sequential_bubble(int *a, int n)
{
    double start = omp_get_wtime();

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - 1; j++)
        {
            if(a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
            }
        }
    }

    double end = omp_get_wtime();

    cout << "\nSequential Sorted Array =>\n";

    for(int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }

    cout << "\nSequential Time : "
         << end - start
         << " seconds\n";
}

// ---------------- PARALLEL BUBBLE SORT ----------------

void parallel_bubble(int *a, int n)
{
    double start = omp_get_wtime();

    for(int i = 0; i < n; i++)
    {
        int first = i % 2;

        #pragma omp parallel for shared(a, first)
        for(int j = first; j < n - 1; j += 2)
        {
            if(a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
            }
        }
    }

    double end = omp_get_wtime();

    cout << "\nParallel Sorted Array =>\n";

    for(int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }

    cout << "\nParallel Time : "
         << end - start
         << " seconds\n";
}

// ---------------- SWAP FUNCTION ----------------

void swap(int &a, int &b)
{
    int temp;

    temp = a;
    a = b;
    b = temp;
}

// ---------------- MAIN ----------------

int main()
{
    int n;

    cout << "\nEnter total no of elements => ";

    cin >> n;

    int *a1 = new int[n];
    int *a2 = new int[n];

    cout << "\nEnter elements => ";

    for(int i = 0; i < n; i++)
    {
        cin >> a1[i];

        a2[i] = a1[i];
    }

    // Sequential Bubble Sort
    sequential_bubble(a1, n);

    // Parallel Bubble Sort
    parallel_bubble(a2, n);

    return 0;
}






//                      !g++ -fopenmp parallel_bubble.cpp -o bubble


//                     !nvcc -Xcompiler -fopenmp parallel_bubble.cpp -o bubble


//                     !./bubble






/* 🟦 Your Code Explained (with inline-style meaning)
#include<iostream>   // for input-output (cin, cout)
#include<stdlib.h>   // for general utilities (not heavily used here)
#include<omp.h>      // OpenMP library → used for parallel programming + timing

👉 omp.h is IMPORTANT because:

It gives omp_get_wtime() → to measure execution time
It enables #pragma omp parallel for → for parallel execution
using namespace std;

👉 So we don’t need to write std::cout, std::cin repeatedly.

🟦 Function Declarations (Prototypes)
void sequential_bubble(int *, int);
void parallel_bubble(int *, int);
void swap(int &, int &);

👉 Why needed?

Compiler reads main() first
So we declare functions early so compiler knows they exist
🟦 SEQUENTIAL BUBBLE SORT
void sequential_bubble(int *a, int n)

👉 Meaning:

int *a → pointer to array
n → size of array
double start = omp_get_wtime();

👉 Starts timer (OpenMP function)

Used to measure execution time accurately
for(int i = 0; i < n; i++)

👉 Outer loop = number of passes

Bubble sort needs multiple passes to fully sort
for(int j = 0; j < n - 1; j++)

👉 Inner loop:

compares adjacent elements
goes till second last element
if(a[j] > a[j + 1])

👉 Condition:

if left element is bigger → swap
swap(a[j], a[j + 1]);

👉 Function call:

exchanges values
moves bigger element right side
double end = omp_get_wtime();

👉 Stop timer after sorting

cout << "\nSequential Sorted Array =>\n";

👉 Just printing label

for(int i = 0; i < n; i++)
    cout << a[i] << " ";

👉 Prints sorted array

cout << "\nSequential Time : " << end - start << " seconds\n";

👉 Shows how long sequential sorting took

🟦 PARALLEL BUBBLE SORT (IMPORTANT PART)
void parallel_bubble(int *a, int n)

👉 Same input but uses multiple threads

double start = omp_get_wtime();

👉 Start timing parallel execution

for(int i = 0; i < n; i++)

👉 Each iteration = one phase of sorting

int first = i % 2;

👉 VERY IMPORTANT LOGIC

Why?

Bubble sort is converted to:

🔷 Odd-Even Transposition Sort
If i is even → start from index 0
If i is odd → start from index 1

👉 This avoids conflict (two threads modifying same element)

#pragma omp parallel for shared(a, first)

👉 This is OpenMP magic line

Meaning:
parallel for → loop runs in multiple threads
shared(a, first) → all threads use same array

👉 Why needed?

Without this → only sequential execution happens
for(int j = first; j < n - 1; j += 2)

👉 Important:

j += 2 → ensures non-overlapping comparisons
If even phase → (0,1), (2,3), (4,5)
If odd phase → (1,2), (3,4), (5,6)

👉 This is WHY it is safe in parallel

if(a[j] > a[j + 1])
    swap(a[j], a[j + 1]);

👉 Same comparison as normal bubble sort

double end = omp_get_wtime();

👉 Stop parallel timer

cout << "\nParallel Sorted Array =>\n";

👉 Label output

for(int i = 0; i < n; i++)
    cout << a[i] << " ";

👉 Print sorted array

cout << "\nParallel Time : " << end - start << " seconds\n";

👉 Show parallel execution time

🟦 SWAP FUNCTION
void swap(int &a, int &b)

👉 & means reference

Why reference?
changes original values directly
no copying needed
int temp;
temp = a;
a = b;
b = temp;

👉 Standard swap logic

🟦 MAIN FUNCTION
int n;
cin >> n;

👉 Input array size

int *a1 = new int[n];
int *a2 = new int[n];

👉 Two arrays created dynamically

Why two arrays?
a1 → for sequential sorting
a2 → for parallel sorting

👉 Important:
We need SAME input for fair comparison

for(int i = 0; i < n; i++)
{
    cin >> a1[i];
    a2[i] = a1[i];
}

👉 Copy same data into both arrays

sequential_bubble(a1, n);
parallel_bubble(a2, n);

👉 Run both algorithms separately

🟦 Compilation Commands (WHY these exist)
g++ -fopenmp parallel_bubble.cpp -o bubble

👉 -fopenmp means:

Enable OpenMP support
Without this → parallel code will NOT work
nvcc -Xcompiler -fopenmp parallel_bubble.cpp -o bubble

👉 Used when compiling with CUDA compiler (optional here)

./bubble

👉 Run program

🟦 IMPORTANT CONCEPTS (EXAM + INTERVIEW)
🔹 Why parallel bubble sort is faster?

Because:

multiple comparisons happen at same time
reduces waiting time per pass
🔹 Time Complexity
Sequential:
O(n²)
Parallel:
O(n² / p)

where:

p = number of threads
🔹 Speedup Factor
Speedup = Sequential Time / Parallel Time

Example:

Sequential = 10 sec
Parallel = 3 sec

👉 Speedup = 3.33×

🔹 Why not perfect speedup?

Because of:

thread creation cost
synchronization between phases
memory sharing delay*/



/🟦 1. What is Bubble Sort (Normal Idea First)

Bubble Sort is a simple sorting algorithm where:

You repeatedly compare adjacent elements
If they are in wrong order → swap them
Largest element “bubbles” to the end after each pass
🔹 Sequential Bubble Sort Idea:

For array:

5 3 4 1

Pass 1:

3 5 4 1
3 4 5 1
3 4 1 5

Pass 2:

3 4 1 5
3 1 4 5

Pass 3:

1 3 4 5 (sorted)
🟦 2. Time Complexity (Sequential Bubble Sort)
Best Case (already sorted):
O(n)
Worst Case:
O(n²)
Average Case:
O(n²)

👉 Because each element is compared many times.

🟦 3. What is Parallel Bubble Sort?

Parallel Bubble Sort means:

Instead of one thread doing all comparisons, we divide work among multiple threads.

So multiple comparisons happen at the same time.

🟦 4. Key Idea of Parallel Bubble Sort

In each pass:

Instead of:

(i = 0 to n-1 one by one)

We do:

All even index comparisons in parallel
Then all odd index comparisons in parallel

This is called:

🔹 Odd-Even Transposition Sort (Parallel Bubble Sort)
🟦 5. How Parallelization Works
Step 1: Even phase (parallel)

Compare:

(0,1), (2,3), (4,5) ...
Step 2: Odd phase (parallel)

Compare:

(1,2), (3,4), (5,6) ...
Repeat these phases until sorted.
🟦 6. Why It Becomes Faster?

In sequential:

Only 1 comparison at a time

In parallel:

Many comparisons happen at same time using threads

So instead of:

n comparisons sequentially

We do:

n comparisons in parallel chunks
🟦 7. Time Complexity Comparison
🔴 Sequential Bubble Sort:
O(n
2
)
🟢 Parallel Bubble Sort:

If we use p processors (threads):

O(
p
n
2
	​

)

But practically:

overhead exists (thread creation, sync)

So real time becomes:

T
parallel
	​

=
p
n
2
	​

+overhead
🟦 8. Speedup Factor (VERY IMPORTANT)

Speedup tells how much faster parallel is.

Speedup=
T
parallel
	​

T
sequential
	​

	​

Example:

If:

Sequential time = 100 sec
Parallel time = 25 sec

Then:

Speedup=100/25=4

👉 4× faster

🟦 9. Efficiency
Efficiency=
Number of processors
Speedup
	​


If:

Speedup = 4
Processors = 8

Efficiency = 0.5 (50%)

🟦 10. Why Speedup is NOT Perfect?

Because of:

❌ Synchronization cost

Threads must wait for each phase to complete

❌ Communication overhead

Data sharing between threads

❌ Load imbalance

Some threads do more work

🟦 11. OpenMP Concept Used

In parallel bubble sort, we use:

🔹 #pragma omp parallel for

It tells compiler:

"Run loop iterations in parallel threads"

🟦 12. Simple Code Idea (C++ OpenMP)
#pragma omp parallel for
for (int i = 0; i < n-1; i += 2) {
    if (arr[i] > arr[i+1]) swap(arr[i], arr[i+1]);
}

Then odd phase similarly.

🟦 13. Real-Life Analogy 🚗
Sequential:

One person arranging books one by one.

Parallel:

Many people each handling different pairs of books at same time.

🟦 14. Final Summary
Feature	Sequential	Parallel
Execution	One thread	Multiple threads
Time complexity	O(n²)	O(n²/p)
Speed	Slow	Faster
Cost	Low	Higher (threads overhead)
Technique	Bubble swap	Odd-even parallel phases/