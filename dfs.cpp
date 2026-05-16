%%writefile dfs_compare.cpp

#include <iostream>
#include <vector>
#include <stack>
#include <omp.h>

using namespace std;

const int MAX = 100000;

vector<int> graph[MAX];

bool visited[MAX];

// ---------------- SEQUENTIAL DFS ----------------

void sequential_dfs(int node)
{
    stack<int> s;

    s.push(node);

    for(int i = 0; i < MAX; i++)
    {
        visited[i] = false;
    }

    cout << "\nSequential DFS Traversal : ";

    double start = omp_get_wtime();

    while(!s.empty())
    {
        int curr_node = s.top();

        s.pop();

        if(!visited[curr_node])
        {
            visited[curr_node] = true;

            cout << curr_node << " ";

            for(int i = 0; i < graph[curr_node].size(); i++)
            {
                int adj_node = graph[curr_node][i];

                if(!visited[adj_node])
                {
                    s.push(adj_node);
                }
            }
        }
    }

    double end = omp_get_wtime();

    cout << "\nSequential Time : "
         << end - start
         << " seconds\n";
}

// ---------------- PARALLEL DFS ----------------

void parallel_dfs(int node)
{
    stack<int> s;

    s.push(node);

    #pragma omp parallel for
    for(int i = 0; i < MAX; i++)
    {
        visited[i] = false;
    }

    cout << "\nParallel DFS Traversal : ";

    double start = omp_get_wtime();

    while(!s.empty())
    {
        int curr_node;

        #pragma omp critical
        {
            curr_node = s.top();

            s.pop();
        }

        if(!visited[curr_node])
        {
            visited[curr_node] = true;

            cout << curr_node << " ";

            #pragma omp parallel for
            for(int i = 0; i < graph[curr_node].size(); i++)
            {
                int adj_node = graph[curr_node][i];

                #pragma omp critical
                {
                    if(!visited[adj_node])
                    {
                        s.push(adj_node);
                    }
                }
            }
        }
    }

    double end = omp_get_wtime();

    cout << "\nParallel Time : "
         << end - start
         << " seconds\n";
}

// ---------------- MAIN ----------------

int main()
{
    int n, m, start_node;

    cout << "Enter No of Nodes, Edges and Start Node : ";

    cin >> n >> m >> start_node;

    cout << "Enter Pair of Edges : \n";

    for(int i = 0; i < m; i++)
    {
        int u, v;

        cin >> u >> v;

        graph[u].push_back(v);

        graph[v].push_back(u);
    }

    // Sequential DFS
    sequential_dfs(start_node);

    // Parallel DFS
    parallel_dfs(start_node);

    return 0;
}

//          !g++ -fopenmp parallel_dfs.cpp -o dfs


//         !nvcc -Xcompiler -fopenmp dfs_parallel.cpp -o dfs


//             !./dfs




/*🌳 1. What is DFS (Depth First Search)?

DFS is a graph/tree traversal algorithm where:

👉 We start from a node
👉 Go as deep as possible in one path
👉 Then backtrack and explore other paths

Example idea:
A
|\
B C
|   \
D    E

DFS order could be:
👉 A → B → D → C → E

⚙️ 2. What is Parallel DFS?

In normal DFS:

Only one path is explored at a time
It is sequential

In Parallel DFS (using OpenMP):

Multiple branches of DFS are explored at the same time
Different threads explore different parts of the graph

👉 Think like:

Instead of one student exploring a maze, multiple students explore different paths simultaneously.

💻 3. Why OpenMP is used?

OpenMP is used to:

Create multiple threads easily in C/C++
Share work between CPU cores
Speed up traversal of large graphs
🚀 4. How Parallel DFS works (simple idea)

At a node:

We visit the node
For each neighbor:
Instead of waiting one by one
We assign different threads to explore them
Key OpenMP idea:
#pragma omp parallel for

This tells:
👉 “Run loop iterations in parallel threads”

🧠 5. Simple Parallel DFS Flow
Start Node A
   |
   +--> B (Thread 1 explores)
   |
   +--> C (Thread 2 explores)

Each thread runs DFS independently on its branch.

⏱️ 6. Time Complexity (VERY IMPORTANT)
🔴 Sequential DFS:
Time Complexity = O(V + E)
(V = vertices, E = edges)

Because:

Each node visited once
Each edge checked once
🟢 Parallel DFS:
Still same total work:

👉 O(V + E)

BUT…

Effective runtime reduces to:

👉 O((V + E) / P)
(P = number of processors/threads)

⚡ 7. Why time reduces?

Because:

Sequential:
T1 → T2 → T3 → T4 (one after another)
Parallel:
T1 → T3
T2 → T4   (at same time)

So multiple parts are processed simultaneously.

📈 8. Speedup Factor (VERY IMPORTANT)
Formula:
Speedup=
Time (Parallel)
Time (Sequential)
	​

Ideal case:

If 4 threads are used:

👉 Speedup ≈ 4x

Real case:

Speedup is less because of:

Thread creation overhead
Synchronization
Shared memory conflicts

So:
👉 Real speedup = 2x to 3.5x (typical)

🔒 9. Important Problem in Parallel DFS
⚠️ Race Condition

Multiple threads may:

Visit same node at same time
Solution:

Use:

visited[] array
Lock / atomic operations
📌 10. Related Important Terms (Oral Exam Ready)
1. Thread

Small execution unit running parallel tasks.

2. Synchronization

Making sure threads don’t mess up shared data.

3. Race Condition

When two threads modify same data at same time incorrectly.

4. Critical Section

Code part where only one thread should enter.

5. Load Balancing

Distributing work evenly among threads.

6. Speedup

How much faster parallel is compared to sequential.*/


/1. What this program does?

👉 It performs DFS (Depth First Search) in two ways:

Sequential DFS (normal single-thread)
Parallel DFS (using OpenMP threads)

Then it:
👉 compares time taken by both

📦 2. Important data structures used
vector<int> graph[MAX];
bool visited[MAX];
👉 Meaning:
graph[MAX] → adjacency list (graph storage)
visited[] → keeps track of visited nodes
🧠 3. Sequential DFS function
🔹 Step 1: Create stack
stack<int> s;
s.push(node);

👉 DFS uses stack (LIFO)

🔹 Step 2: Reset visited
for(int i = 0; i < MAX; i++)
    visited[i] = false;

👉 Marks all nodes as not visited

🔹 Step 3: Start timer
double start = omp_get_wtime();

👉 OpenMP function to measure time

🔹 Step 4: DFS loop
while(!s.empty())

👉 Run until stack becomes empty

🔹 Step 5: Take top node
int curr_node = s.top();
s.pop();

👉 Take current node from stack

🔹 Step 6: If not visited
if(!visited[curr_node])

👉 If node is not visited:

mark visited
print node
🔹 Step 7: Push neighbors
for each neighbor:
    if not visited → push into stack

👉 Explore deeper paths

⏱️ End time
double end = omp_get_wtime();

👉 Prints total sequential time

⚡ 4. Parallel DFS function

Now same DFS but with OpenMP tricks

🔹 Step 1: Stack + start node
stack<int> s;
s.push(node);
🔹 Step 2: Parallel initialization of visited array
#pragma omp parallel for
for(int i = 0; i < MAX; i++)
    visited[i] = false;

👉 Multiple threads reset array faster

🔹 Step 3: Start timing
double start = omp_get_wtime();
🔥 5. Main Parallel DFS loop
while(!s.empty())

👉 same idea: process until stack empty

🔹 Step 4: Safe pop (CRITICAL SECTION)
#pragma omp critical
{
    curr_node = s.top();
    s.pop();
}
⚠️ Why critical?

Because:
👉 multiple threads should NOT pop at same time
👉 stack is shared

So only 1 thread enters this block at a time

🧠 Step 5: Visit node
if(!visited[curr_node])
{
    visited[curr_node] = true;
    cout << curr_node;
}

👉 Mark node visited and print

⚡ Step 6: Parallel neighbor processing
#pragma omp parallel for
for each neighbor

👉 Multiple threads check neighbors together

🔒 Step 7: Safe push into stack
#pragma omp critical
{
    if(!visited[adj_node])
        s.push(adj_node);
}

👉 Again critical because stack is shared

⏱️ End time
double end = omp_get_wtime();

👉 Prints parallel time

🧩 6. Main function
Input:
cin >> n >> m >> start_node;

👉 n = nodes
👉 m = edges
👉 start node for DFS

Build graph:
graph[u].push_back(v);
graph[v].push_back(u);

👉 Undirected graph

Run both:
sequential_dfs(start_node);
parallel_dfs(start_node);

👉 Compare performance

⚡ 7. Key idea of Parallel DFS (VERY IMPORTANT)

👉 Sequential DFS:

One node at a time

👉 Parallel DFS:

Multiple threads:
pop nodes
explore neighbors
push nodes

BUT:
👉 stack and visited array are shared → needs synchronization

🔒 8. Why “critical” is used?

Because:

stack is shared resource
visited array is shared

Without critical:
❌ race condition
❌ wrong DFS order
❌ crash possible

🚀 9. Time comparison idea
Sequential:
O(V + E)
Parallel:
O((V + E) / P)

👉 P = number of threads

BUT real life:

not perfectly divided due to locking/
