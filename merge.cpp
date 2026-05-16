%%writefile merge_compare.cpp

#include<iostream>
#include<stdlib.h>
#include<omp.h>

using namespace std;

// ---------- FUNCTION DECLARATIONS ----------

void sequential_mergesort(int a[], int i, int j);
void parallel_mergesort(int a[], int i, int j);

void merge(int a[], int i1, int j1, int i2, int j2);

// ---------- MERGE FUNCTION ----------

void merge(int a[], int i1, int j1, int i2, int j2)
{
    int temp[1000];

    int i, j, k;

    i = i1;
    j = i2;
    k = 0;

    while(i <= j1 && j <= j2)
    {
        if(a[i] < a[j])
        {
            temp[k++] = a[i++];
        }
        else
        {
            temp[k++] = a[j++];
        }
    }

    while(i <= j1)
    {
        temp[k++] = a[i++];
    }

    while(j <= j2)
    {
        temp[k++] = a[j++];
    }

    for(i = i1, j = 0; i <= j2; i++, j++)
    {
        a[i] = temp[j];
    }
}

// ---------- SEQUENTIAL MERGE SORT ----------

void sequential_mergesort(int a[], int i, int j)
{
    int mid;

    if(i < j)
    {
        mid = (i + j) / 2;

        sequential_mergesort(a, i, mid);

        sequential_mergesort(a, mid + 1, j);

        merge(a, i, mid, mid + 1, j);
    }
}

// ---------- PARALLEL MERGE SORT ----------

void parallel_mergesort(int a[], int i, int j)
{
    int mid;

    if(i < j)
    {
        mid = (i + j) / 2;

        #pragma omp parallel sections
        {

            #pragma omp section
            {
                parallel_mergesort(a, i, mid);
            }

            #pragma omp section
            {
                parallel_mergesort(a, mid + 1, j);
            }
        }

        merge(a, i, mid, mid + 1, j);
    }
}

// ---------- MAIN ----------

int main()
{
    int n, i;

    cout << "\nEnter total no of elements => ";

    cin >> n;

    int *a1 = new int[n];

    int *a2 = new int[n];

    cout << "\nEnter elements => ";

    for(i = 0; i < n; i++)
    {
        cin >> a1[i];

        a2[i] = a1[i];
    }

    // ---------- SEQUENTIAL ----------

    double seq_start = omp_get_wtime();

    sequential_mergesort(a1, 0, n - 1);

    double seq_end = omp_get_wtime();

    cout << "\nSequential Sorted Array =>\n";

    for(i = 0; i < n; i++)
    {
        cout << a1[i] << " ";
    }

    cout << "\nSequential Time : "
         << seq_end - seq_start
         << " seconds\n";

    // ---------- PARALLEL ----------

    double par_start = omp_get_wtime();

    parallel_mergesort(a2, 0, n - 1);

    double par_end = omp_get_wtime();

    cout << "\nParallel Sorted Array =>\n";

    for(i = 0; i < n; i++)
    {
        cout << a2[i] << " ";
    }

    cout << "\nParallel Time : "
         << par_end - par_start
         << " seconds\n";

    return 0;
}




//          !g++ -fopenmp parallel_merge.cpp -o merge

//          !nvcc -Xcompiler -fopenmp parallel_merge.cpp -o merge


//         !./merge








/*🔷 1. What is Merge Sort (Normal / Sequential)?

Merge Sort is a Divide and Conquer algorithm:

Divide array into 2 halves
Recursively sort both halves
Merge sorted halves
🧠 Idea:

“Split → Sort → Merge”

📌 Time Complexity (Sequential)
Case	Complexity
Best	O(n log n)
Average	O(n log n)
Worst	O(n log n)
📌 Space Complexity
O(n) → temporary arrays used during merge
🔷 2. What is Parallel Merge Sort?

Parallel Merge Sort is the same algorithm but executed using multiple threads/cores.

Instead of sorting left and right halves one after another:

👉 Both halves are sorted simultaneously (parallel execution)

⚙️ Key Idea

If you have multiple CPU cores:

Left half → Thread 1
Right half → Thread 2

Then merge results.

🔷 3. Sequential vs Parallel Difference
Feature	Sequential Merge Sort	Parallel Merge Sort
Execution	One task at a time	Multiple tasks at same time
CPU usage	Single core	Multi-core
Speed	Slower for large data	Faster for large data
Complexity	O(n log n)	O(n log n) (theoretical)
Real performance	No speedup	Speedup (depends on cores)
🔷 4. Important Concept: Why Parallel is Faster?

Even though time complexity looks same:

⛔ Sequential:
Left sort → Right sort → Merge
✅ Parallel:
Left sort   →|
              |→ Merge
Right sort  →|

So waiting time reduces.

🔷 5. Time Complexity in Parallel Merge Sort
Theoretical (ideal case):
O(n log n / p)

Where:

n = elements
p = number of processors/cores
Real case:
O(n log n) (because of overhead)
🔷 6. Why not always faster?

Parallel has extra costs:

⚠️ Overhead factors:
Thread creation cost
Synchronization cost
Memory sharing
Load imbalance

So for small arrays:
👉 Sequential is faster

For large arrays:
👉 Parallel wins

🔷 7. Important Related Terms (Very Important for Exams)
🧵 1. Thread

Smallest unit of execution inside a process.

⚙️ 2. Parallelism

Doing multiple tasks at same time using multiple cores.

🔄 3. Concurrency

Multiple tasks progress in overlapping time (not necessarily same instant).

🔗 4. Synchronization

Ensures threads do not corrupt shared data.

Example:

Only one thread writes to shared memory at a time
🧠 5. Divide and Conquer

Algorithm strategy:

Divide problem
Solve subproblems
Combine results
🧮 6. Speedup Factor

How much faster parallel is:

Speedup=
Parallel Time
Sequential Time
	​


Example:

Sequential = 10 sec
Parallel = 4 sec
👉 Speedup = 2.5x
📊 7. Amdahl’s Law (Important theory)

Explains limit of parallel speedup:

Even if you parallelize, some part is always sequential.*/






/*
🔷 1. Sequential Merge Sort Time Complexity

Merge Sort recurrence:

T(n)=2T(n/2)+O(n)
Solve it:

Using Master Theorem:

a = 2 (two recursive calls)
b = 2 (half size)
work = O(n)

👉 Result:

T(n)=O(nlogn)
🔷 2. Why Parallel Merge Sort is Faster?

In sequential:

Left sort → Right sort → Merge

In parallel:

Left sort   ||  Right sort   (done together)
Then merge

So we remove waiting time between subproblems.

🔷 3. Parallel Time Complexity (Ideal Case)

Assume we have p processors (cores).

At each level of recursion:
Work is split across processors
So work reduces per level
Ideal recurrence:
T
p
	​

(n)=T(n)/p

So:

T
p
	​

(n)=O(
p
nlogn
	​

)
⚠️ Important Reality Note

This is theoretical best case.

Real case is:

T
p
	​

(n)=O(nlogn)+overhead

because of:

thread creation
synchronization
memory access delay
🔷 4. How exactly time is reduced?
Sequential work:

At each level:

All n elements are processed one after another
Parallel work:

At each level:

n elements are split among p threads

So each thread does:

n/p work

👉 That’s where speedup comes from.

🔷 5. Speedup Factor (VERY IMPORTANT)

Speedup tells how much faster parallel is:

Speedup=
T
parallel
	​

T
sequential
	​

	​

Case 1: Ideal
T
s
	​

=nlogn
T
p
	​

=
p
nlogn
	​


So:

Speedup=p

👉 Means:

4 cores → 4x faster
8 cores → 8x faster (ideal)
Case 2: Real (with overhead)
T
p
	​

=
p
nlogn
	​

+O(logn)+overhead

So:

Speedup<p

👉 This is called:

⚠️ Sub-linear speedup
🔷 6. Efficiency (another important term)
Efficiency=
p
Speedup
	​

1 = perfect efficiency
< 1 = real system loss
🔷 7. Why speedup is NOT infinite?

Even with many processors:

❌ Limits:
Merge step is partly sequential
Memory bandwidth limit
Thread management cost
Amdahl’s Law
🔷 8. Amdahl’s Law (most important theory point)
Speedup=
S+
p
P
	​

1
	​


Where:

S = sequential part
P = parallel part
p = processors

👉 Even small sequential part limits speedup.

🔷 9. Simple Intuition
Sequential:

1 worker does full job

Parallel:

multiple workers split job

But:

workers must still “merge results”
coordination takes time
🔷 10. Final Exam Answer (write this)

👉 Parallel Merge Sort reduces execution time by dividing the array into subarrays and sorting them simultaneously using multiple processors.

Sequential complexity = O(n log n)
Parallel complexity (ideal) = O((n log n)/p)

Speedup is:

Speedup=
T
p
	​

T
s
	​

	​

=p(ideal)

But in real systems, speedup is less than p due to synchronization, thread overhead, and sequential merge operations (Amdahl’s Law).*/