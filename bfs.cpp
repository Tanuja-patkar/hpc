%%writefile bfs_compare.cpp

#include<iostream>
#include<stdlib.h>
#include<queue>
#include<omp.h>

using namespace std;

class node
{
public:
    node *left, *right;
    int data;
};

class Breadthfs
{
public:
    node *insert(node *, int);

    void sequential_bfs(node *);

    void parallel_bfs(node *);
};

// INSERT FUNCTION
node *Breadthfs::insert(node *root, int data)
{
    if(!root)
    {
        root = new node;

        root->left = NULL;
        root->right = NULL;

        root->data = data;

        return root;
    }

    queue<node *> q;

    q.push(root);

    while(!q.empty())
    {
        node *temp = q.front();

        q.pop();

        if(temp->left == NULL)
        {
            temp->left = new node;

            temp->left->left = NULL;
            temp->left->right = NULL;

            temp->left->data = data;

            return root;
        }
        else
        {
            q.push(temp->left);
        }

        if(temp->right == NULL)
        {
            temp->right = new node;

            temp->right->left = NULL;
            temp->right->right = NULL;

            temp->right->data = data;

            return root;
        }
        else
        {
            q.push(temp->right);
        }
    }

    return root;
}

// ---------------- SEQUENTIAL BFS ----------------

void Breadthfs::sequential_bfs(node *head)
{
    queue<node*> q;

    q.push(head);

    cout << "\nSequential BFS Traversal:\n";

    double start = omp_get_wtime();

    while(!q.empty())
    {
        node *currNode = q.front();

        q.pop();

        cout << currNode->data << " ";

        if(currNode->left)
        {
            q.push(currNode->left);
        }

        if(currNode->right)
        {
            q.push(currNode->right);
        }
    }

    double end = omp_get_wtime();

    cout << "\nSequential Time : "
         << end - start
         << " seconds\n";
}

// ---------------- PARALLEL BFS ----------------

void Breadthfs::parallel_bfs(node *head)
{
    queue<node*> q;

    q.push(head);

    int qSize;

    cout << "\n\nParallel BFS Traversal:\n";

    double start = omp_get_wtime();

    while(!q.empty())
    {
        qSize = q.size();

        #pragma omp parallel for
        for(int i = 0; i < qSize; i++)
        {
            node *currNode;

            #pragma omp critical
            {
                currNode = q.front();

                q.pop();

                cout << currNode->data << " ";
            }

            #pragma omp critical
            {
                if(currNode->left)
                {
                    q.push(currNode->left);
                }

                if(currNode->right)
                {
                    q.push(currNode->right);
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
    Breadthfs b;

    node *root = NULL;

    int data;

    char ans;

    do
    {
        cout << "\nEnter data => ";

        cin >> data;

        root = b.insert(root, data);

        cout << "Do you want to insert one more node? (y/n): ";

        cin >> ans;

    }
    while(ans == 'y' || ans == 'Y');

    // Sequential BFS
    b.sequential_bfs(root);

    // Parallel BFS
    b.parallel_bfs(root);

    return 0;
}



//      !g++ -fopenmp bfs_parallel.cpp -o bfs

 
//      !nvcc -Xcompiler -fopenmp bfs_parallel.cpp -o bfs

//     !./bfs



/*.

🟢 1. What is BFS (Breadth First Search)?

BFS is a graph traversal algorithm that:

Visits nodes level by level
Uses a queue
Starts from a source node (root)
Example idea:
Level 0: A
Level 1: B, C
Level 2: D, E, F
🟡 2. What is Parallel BFS?

In Parallel BFS, instead of visiting nodes one by one:

Multiple nodes in the same level are processed simultaneously
Uses multi-threading (OpenMP)

👉 This reduces execution time significantly for large graphs.

🟣 3. Why OpenMP is used?

OpenMP is a parallel programming API for C/C++.

Key idea:

It allows CPU to use multiple cores using:

#pragma omp parallel
#pragma omp for
#pragma omp critical
🔵 4. Important OpenMP Terms (Very Important for Exam)
🔹 1. Thread

A lightweight process that runs part of program.

🔹 2. Parallel Region

Code block executed by multiple threads:

#pragma omp parallel
🔹 3. Work Sharing

Dividing loop work among threads:

#pragma omp for
🔹 4. Critical Section

Only one thread can access at a time (avoid race condition):

#pragma omp critical
🔹 5. Race Condition

When multiple threads update same data incorrectly.

🔹 6. Synchronization

Ensures threads coordinate properly.

🟠 5. Parallel BFS Working (Step-by-step)
Step 1: Start from source node

Put root in queue.

Step 2: Process current level in parallel

Each thread handles different neighbors.

Step 3: Mark visited nodes

Avoid revisiting.

Step 4: Move to next level
🟤 6. Sequential BFS vs Parallel BFS
Feature	Sequential BFS	Parallel BFS
Execution	One node at a time	Many nodes at same level
Speed	Slower	Faster
CPU usage	Single core	Multi-core
Queue processing	Linear	Parallel level-wise
🔴 7. Time Complexity Analysis
⏳ Sequential BFS:
O(V + E)

Where:

V = vertices
E = edges
⚡ Parallel BFS:

The theoretical complexity stays same:

O(V + E)

BUT execution time reduces due to parallelism.

💡 Why time reduces?

Because:

Nodes in same level processed together
Multiple CPU cores used
🟣 8. Speedup Factor (VERY IMPORTANT)
Formula:
Speedup = Time(sequential) / Time(parallel)
Example:
Sequential time = 10 sec
Parallel time = 3 sec
Speedup = 10 / 3 ≈ 3.3x
🔵 9. Efficiency
Efficiency = Speedup / Number of Threads

If:

Speedup = 4
Threads = 8
Efficiency = 0.5 (50%)
🟢 10. Why Parallel BFS is Faster?

✔ Multiple nodes processed simultaneously
✔ CPU cores used efficiently
✔ Better memory utilization per level
✔ Reduces idle time of CPU

🧠 11. Simple OpenMP Parallel BFS Logic
#pragma omp parallel for
for each node in current_level:
    process neighbors
    mark visited
⚠️ 12. Important Problem in Parallel BFS
❌ Race Condition

Multiple threads may:

Add same node twice
Modify visited array incorrectly
✅ Solution:
Use visited[] with atomic or critical section
Use thread-safe queue or level arrays*/





/. Header Files
#include<iostream>
#include<stdlib.h>
#include<queue>
#include<omp.h>
✔ Meaning:
iostream → input/output (cout, cin)
stdlib.h → general utilities (not heavily used here)
queue → STL queue used for BFS traversal
omp.h → OpenMP library for parallel programming

👉 Without omp.h, omp_get_wtime() and #pragma omp won’t work.

🟡 2. Node Class (Tree Structure)
class node
{
public:
    node *left, *right;
    int data;
};
✔ Meaning:

Each node contains:

data → value stored in node
left → pointer to left child
right → pointer to right child

👉 This creates a Binary Tree, which BFS will traverse.

🟣 3. Breadthfs Class
class Breadthfs
{
public:
    node *insert(node *, int);
    void sequential_bfs(node *);
    void parallel_bfs(node *);
};
✔ Meaning:

This class contains 3 functions:

insert() → builds tree
sequential_bfs() → normal BFS
parallel_bfs() → OpenMP BFS
🔵 4. INSERT FUNCTION (Tree Construction)
node *Breadthfs::insert(node *root, int data)
✔ Purpose:

Insert node in level order (like BFS tree building)

🧠 Logic Step-by-Step:
Case 1: Tree is empty
if(!root)
If root is NULL → create first node
root = new node;
root->left = NULL;
root->right = NULL;
root->data = data;
return root;

👉 First node becomes root.

Case 2: Tree already exists
queue<node *> q;
q.push(root);

👉 BFS style insertion using queue.

Loop:
while(!q.empty())
Take node from queue
Check left and right child
Left child insertion:
if(temp->left == NULL)

If left is empty:

create new node
attach it

Else:

q.push(temp->left);
Right child insertion:

Same logic as left.

✔ Final Idea:

👉 Tree is filled level by level

🟠 5. SEQUENTIAL BFS
void Breadthfs::sequential_bfs(node *head)
Step 1: Queue creation
queue<node*> q;
q.push(head);

👉 Start BFS from root.

Step 2: Time measurement
double start = omp_get_wtime();

✔ Starts timer (OpenMP function)

Step 3: BFS loop
while(!q.empty())
Until queue is empty
Step 4: Process node
node *currNode = q.front();
q.pop();

👉 Get front node

Step 5: Print node
cout << currNode->data << " ";
Step 6: Add children
if(currNode->left)
    q.push(currNode->left);

if(currNode->right)
    q.push(currNode->right);
Step 7: End time
double end = omp_get_wtime();
✔ Sequential BFS Idea:

👉 One node processed at a time (no parallelism)

🔴 6. PARALLEL BFS (MOST IMPORTANT)
void Breadthfs::parallel_bfs(node *head)
Step 1: Queue initialization
queue<node*> q;
q.push(head);
Step 2: Time start
double start = omp_get_wtime();
Step 3: BFS loop
while(!q.empty())
Step 4: Get level size
qSize = q.size();

👉 Important concept:

BFS works level by level
qSize = number of nodes in current level
⚡ Step 5: Parallel loop
#pragma omp parallel for
for(int i = 0; i < qSize; i++)
✔ Meaning:
OpenMP creates multiple threads
Each thread processes one node
🟣 Inside Loop:
Step A: Get node safely
node *currNode;
Critical section:
#pragma omp critical
{
    currNode = q.front();
    q.pop();
    cout << currNode->data << " ";
}
✔ Why critical?

Because:

multiple threads accessing queue = ❌ race condition
so only ONE thread enters at a time
Step B: Add children safely
#pragma omp critical
{
    if(currNode->left)
        q.push(currNode->left);

    if(currNode->right)
        q.push(currNode->right);
}
✔ Meaning:
Add next level nodes safely
Avoid corruption of queue
🔵 7. MAIN FUNCTION
int main()
Step 1: Create object
Breadthfs b;
node *root = NULL;
Step 2: Insert nodes
do {
    cin >> data;
    root = b.insert(root, data);
}
while(ans == 'y' || ans == 'Y');

👉 User builds tree interactively.

Step 3: Sequential BFS
b.sequential_bfs(root);
Step 4: Parallel BFS
b.parallel_bfs(root);
⚡ 8. Compilation Commands
g++ -fopenmp bfs_parallel.cpp -o bfs
✔ Meaning:
-fopenmp → enables OpenMP support
🧠 9. CORE LOGIC SUMMARY
Sequential BFS:
One queue
One thread
O(V + E)
Parallel BFS:
Same complexity O(V + E)
But nodes at same level processed together
🚀 10. Why Parallel BFS is Faster?

✔ Multiple nodes processed simultaneously
✔ Uses CPU cores efficiently
✔ Reduces waiting time per level

📉 11. Time Complexity
Version	Complexity
Sequential BFS	O(V + E)
Parallel BFS	O(V + E)

👉 BUT actual runtime decreases.

⚡ 12. Speedup Factor
Speedup = Sequential Time / Parallel Time
Example:
Sequential = 10 sec
Parallel = 3 sec

👉 Speedup = 3.33×

⚠️ 13. Important Issue in Your Code
❌ Problem:

You used too many critical sections.

👉 This reduces parallel speed because:

Threads wait for lock
Becomes almost sequential/