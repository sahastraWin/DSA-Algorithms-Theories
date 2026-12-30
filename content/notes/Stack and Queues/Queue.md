# 📘 Queues — Complete Theory

> 🎯 After these notes you can explain FIFO structures, derive BFS and its variants, and use deques and priority queues for window and shortest-path problems.

> ⚠️ Corrected in this edition: The "first non-repeating character" trace now shows the real output: a # b b # c.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["FIFO"] --> B["BFS"]
  B --> C["Multi-source BFS"]
  B --> D["Topological sort"]
  A --> E["Deque"]
  E --> F["Sliding window max"]
  E --> G["0-1 BFS"]
  A --> H["Priority queue: Dijkstra"]
```

## 🧠 1. What IS a Queue, Really?

At its core, a queue is a linear data structure that follows one ironclad rule:

FIFO — First In, First Out.

The first element you put in is the first one that comes out. Think of a real-world queue of people waiting in line — whoever joins first, leaves first. Nobody jumps to the middle or the front.

```text
Enqueue 1 → Enqueue 2 → Enqueue 3 → Dequeue → Dequeue

FRONT                              BACK
 [1]  [2]  [3]     ← elements in order
  ↑                  ↑
dequeue             enqueue
(takes from here)   (adds here)
```

This single constraint — FIFO — is what gives queues their power. It models ordered processing in arrival sequence, which naturally appears in scheduling, level-order traversal, shortest path in unweighted graphs, and sliding window problems.

The queue is the natural opposite of the stack. Where a stack says "most recent first," a queue says "oldest first." This difference completely changes which problems each one solves.

## 🔢 2. Why Does FIFO Matter? The Core Intuition

FIFO captures the concept of "process in the order received."

When you explore a graph level by level, you want to finish all nodes at distance 1 before moving to distance 2. The first nodes you enqueue (distance 1) should be the first ones processed. That's exactly FIFO.

```text
Graph BFS from node 0:

Level 0:   0
Level 1:   1  2  3
Level 2:   4  5  6

Queue evolution:
Enqueue 0            → [0]
Dequeue 0, enqueue neighbors 1,2,3  → [1, 2, 3]
Dequeue 1, enqueue neighbors 4,5    → [2, 3, 4, 5]
Dequeue 2, enqueue neighbor 6       → [3, 4, 5, 6]
...
```

Every node at level k is processed before any node at level k+1 — because they were enqueued first and FIFO guarantees they dequeue first.

**This pattern appears in:**

- BFS (graph/tree level-order traversal)
- Shortest path in unweighted graphs
- CPU scheduling, printer queues, OS task management
- Sliding window maximum/minimum
- Multi-source BFS
- Topological sort (Kahn's algorithm)
- Cache replacement (FIFO cache)

## 📦 3. Queue Implementations in C++

### 🔵 Using std::queue (STL)

```cpp
#include <queue>

queue<int> q;

// Enqueue (add to back)
q.push(10);
q.push(20);
q.push(30);

// Access front — does NOT remove
int frontVal = q.front();   // 10

// Access back — does NOT remove
int backVal = q.back();     // 30

// Dequeue (remove from front)
q.pop();                    // removes 10

// Check if empty
q.empty();                  // false

// Size
q.size();                   // 2

// ⚠ NEVER call front(), back(), or pop() on empty queue
// — undefined behavior!
if (!q.empty()) {
    cout << q.front();
    q.pop();
}
```

**Complexity of all operations:**

| Operation | Time | Notes |
|---|---|---|
| push(x) | O(1) amortized | Add to back |
| pop() | O(1) | Remove from front |
| front() | O(1) | Peek front without removing |
| back() | O(1) | Peek back without removing |
| empty() | O(1) | Check if empty |
| size() | O(1) | Returns count |

### 🔵 Using std::deque (Double-Ended Queue)

deque supports O(1) push/pop at both front and back. It's the underlying container for std::queue by default, but you can use it directly for more flexibility.

```cpp
#include <deque>

deque<int> dq;

// Add to back
dq.push_back(10);
dq.push_back(20);

// Add to front
dq.push_front(5);   // [5, 10, 20]

// Remove from front
dq.pop_front();     // [10, 20]

// Remove from back
dq.pop_back();      // [10]

// Access by index (like vector!)
dq[0];              // 10
dq.front();         // 10
dq.back();          // 10

// Size and empty
dq.size();          // 1
dq.empty();         // false
```

**Deque internals:** Unlike a vector (single contiguous block), a deque is implemented as a sequence of fixed-size chunks. This gives O(1) push/pop at both ends without the reallocation cost of a vector when pushing to the front.

**When to use deque over queue:** Whenever you need O(1) access or removal from BOTH ends — sliding window maximum is the classic example.

### 🔵 Implementing Queue from Scratch (Array-based — Circular Queue)

A naive array queue wastes space (front pointer keeps moving right). The fix is a circular queue that wraps around.

```cpp
struct CircularQueue {
    int arr[100005];
    int frontIdx = 0;
    int backIdx = 0;   // points to next empty slot
    int sz = 0;
    int capacity = 100005;

    void push(int x) {
        if (sz == capacity) return;   // queue full
        arr[backIdx] = x;
        backIdx = (backIdx + 1) % capacity;  // wrap around
        sz++;
    }

    void pop() {
        if (sz == 0) return;          // queue empty
        frontIdx = (frontIdx + 1) % capacity;  // wrap around
        sz--;
    }

    int front() {
        return arr[frontIdx];
    }

    int back() {
        return arr[(backIdx - 1 + capacity) % capacity];
    }

    bool empty() { return sz == 0; }
    int size()   { return sz; }
};
```

Why circular? In a linear array queue, after many push/pop operations, frontIdx advances rightward and space behind it is wasted. Modulo wrapping reuses that space, keeping memory usage bounded.

```text
Linear (wasteful):
[_, _, _, _, 4, 5, 6, _, _]
              ↑front    ↑back
Space before front is permanently wasted ❌

Circular (efficient):
After wrap-around, new elements fill the "wasted" slots ✅
```

### 🔵 Implementing Queue Using Two Stacks

A classic interview problem — implementing queue FIFO using two LIFO stacks.

```cpp
struct QueueFromStacks {
    stack<int> inbox;   // for pushing
    stack<int> outbox;  // for popping

    void push(int x) {
        inbox.push(x);  // always push to inbox
    }

    int pop() {
        refill();
        int val = outbox.top();
        outbox.pop();
        return val;
    }

    int front() {
        refill();
        return outbox.top();
    }

    bool empty() {
        return inbox.empty() && outbox.empty();
    }

private:
    void refill() {
        // Only move when outbox is empty — amortized O(1) per operation
        if (outbox.empty()) {
            while (!inbox.empty()) {
                outbox.push(inbox.top());
                inbox.pop();
            }
        }
    }
};
```

Why is this amortized O(1)? Each element is moved from inbox to outbox exactly once. Total moves across all operations = n. Amortized cost per operation = O(1).

**Dry run:**

```text
push(1), push(2), push(3)
inbox: [1, 2, 3],  outbox: []

front() → refill → inbox: [], outbox: [3, 2, 1] → return 1 ✅
pop()   → outbox not empty → return 1, outbox: [3, 2]
pop()   → outbox not empty → return 2, outbox: [3]
push(4) → inbox: [4], outbox: [3]
pop()   → outbox not empty → return 3, outbox: []
pop()   → outbox empty, refill → outbox: [4] → return 4 ✅
```

### 🔵 Implementing Stack Using Two Queues

The reverse problem — implement LIFO stack using two FIFO queues.

```cpp
struct StackFromQueues {
    queue<int> q1, q2;

    void push(int x) {
        q2.push(x);                     // put new element in empty q2
        while (!q1.empty()) {           // move all of q1 to q2
            q2.push(q1.front());
            q1.pop();
        }
        swap(q1, q2);                   // q1 now has new element at front
    }

    int pop() {
        int val = q1.front();
        q1.pop();
        return val;
    }

    int top() { return q1.front(); }

    bool empty() { return q1.empty(); }
};
// push is O(n), pop/top are O(1)
// Alternative: make pop O(n) and push O(1)
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/01_Queue_Implementations.cpp`

### 🎤 Interview Q&A

**❓ Two stacks make a queue. Why is pop amortised O(1)?**

New elements go to the inbox. When the outbox is empty, everything is moved from inbox to outbox, which reverses the order, so the oldest element is on top. One pop may take O(N), but each element is pushed twice and popped twice in its whole life. So N operations cost at most 4N steps, constant on average. The important rule is to move elements only when the outbox is empty; moving earlier would mix the order.

**❓ In a circular buffer, how do you distinguish full from empty?**

In both cases front and back can point to the same slot. One solution is a size counter, which is the clearest. Another is to leave one slot unused, so empty means front == back and full means (back + 1) % cap == front. The counter needs an additional variable, while the empty slot avoids shared writes between a producer and a consumer thread, which is why lock-free ring buffers use it.

## ⚡ 4. BFS — The Queue's Greatest Application

Breadth-First Search is the algorithm that defines why queues exist in computer science.

**Core idea:** Explore all neighbors of the current node before exploring their neighbors. Process in waves — all nodes at distance k before any at distance k+1.

```cpp
// BFS on undirected graph — finds shortest path distances
vector<int> bfs(vector<vector<int>>& adj, int start, int n) {
    vector<int> dist(n, -1);   // -1 = unvisited
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int node = q.front(); q.pop();

        for (int neighbor : adj[node]) {
            if (dist[neighbor] == -1) {    // not visited
                dist[neighbor] = dist[node] + 1;
                q.push(neighbor);
            }
        }
    }

    return dist;
}
```

Why queue and not stack for BFS? A stack gives DFS — it dives deep before exploring broadly. A queue explores broadly first, guaranteeing that when you first reach a node, you've taken the shortest path (fewest edges) to it. This is the key correctness property of BFS.

**BFS Invariant:** When a node is first dequeued, its distance is finalized. No shorter path exists.

Why? All nodes at distance d are enqueued before any node at distance d+1 (because their parents at distance d-1 were processed before nodes at distance d). FIFO guarantees this layered processing.

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/02_BFS.cpp`

### 🎤 Interview Q&A

**❓ When must a node be marked as visited in BFS: at push or at pop?**

At push. Otherwise several neighbours can push the same node before it is popped, so the queue may hold O(E) entries and nodes are processed more than once. The distances would still be right, but it is slower, and in problems that count paths or components the result can be wrong. In Dijkstra it is the other way round: a node is final only when it is popped, because a shorter distance may be found while it waits.

## 🌊 5. Multi-Source BFS

Instead of starting BFS from a single source, start from multiple sources simultaneously — all with distance 0.

**Applications:**

- 01 Matrix: distance from nearest 0
- Rotting oranges: time until all rot
- Distance from nearest exit/enemy/target

```cpp
// 01 Matrix — distance of each cell from nearest 0
vector<vector<int>> zeroOneMatrix(vector<vector<int>>& mat) {
    int rows = mat.size(), cols = mat[0].size();
    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
    queue<pair<int,int>> q;

    // Multi-source: enqueue ALL zeros with distance 0
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (mat[r][c] == 0) {
                dist[r][c] = 0;
                q.push({r, c});
            }

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                && dist[nr][nc] > dist[r][c] + 1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }

    return dist;
}
```

Why multi-source BFS gives correct distances: Think of all sources as a single virtual super-source connected to each real source with a zero-weight edge. BFS from the super-source gives distances from the nearest real source.

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/03_Multi_Source_BFS_01_Matrix.cpp`

### 🎤 Interview Q&A

**❓ Why does multi-source BFS give the distance to the nearest source?**

Imagine an extra node connected to all sources by edges of length 0. BFS from it is an ordinary BFS, and its first layer contains all sources. In practice we just push all sources with distance 0. The first time a cell is reached, it is reached from its nearest source, because layers are processed in order of distance. This is O(V + E) once, compared with one BFS per source.

## 🍊 6. Rotting Oranges — Multi-Source BFS Classic

```cpp
int orangesRotting(vector<vector<int>>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    queue<pair<int,int>> q;
    int fresh = 0;

    // Enqueue all initially rotten oranges
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 2) q.push({r, c});
            if (grid[r][c] == 1) fresh++;
        }

    if (fresh == 0) return 0;  // no fresh oranges

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};
    int minutes = 0;

    while (!q.empty()) {
        int sz = q.size();     // process one full level at a time
        minutes++;

        for (int i = 0; i < sz; i++) {
            auto [r, c] = q.front(); q.pop();

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                    && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    fresh--;
                    q.push({nr, nc});
                }
            }
        }
    }

    return fresh == 0 ? minutes - 1 : -1;
    // -1 because last iteration had no new rottings
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/04_Rotting_Oranges.cpp`

## 🌲 7. Level-Order Tree Traversal

The queue perfectly models BFS on a binary tree — processing nodes level by level.

```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Level-order traversal — returns list of levels
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();  // number of nodes at current level
        vector<int> level;

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);

            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(level);
    }

    return result;
}
```

**The levelSize trick:** At the start of each iteration, q.size() tells you exactly how many nodes are on the current level. Processing exactly that many nodes in a loop completes one full level before moving to the next.

### 🔵 Right Side View of Binary Tree

```cpp
vector<int> rightSideView(TreeNode* root) {
    vector<int> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();

            // Last node of each level is visible from right
            if (i == levelSize - 1)
                result.push_back(node->val);

            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }

    return result;
}
```

### 🔵 Zigzag Level Order Traversal

```cpp
vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int levelSize = q.size();
        vector<int> level(levelSize);

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();

            // Fill left-to-right or right-to-left based on level
            int idx = leftToRight ? i : (levelSize - 1 - i);
            level[idx] = node->val;

            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(level);
        leftToRight = !leftToRight;
    }

    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/05_Level_Order_Traversals.cpp`

## 🎯 8. Sliding Window Maximum — The Deque Masterpiece

**Problem:** Given array and window size k, find the maximum in every window of size k.

**Naive:** O(n × k) — check every element in every window. Deque solution: O(n) — maintain a monotonic decreasing deque of indices.

```cpp
vector<int> maxSlidingWindow(vector<int>& arr, int k) {
    int n = arr.size();
    vector<int> result;
    deque<int> dq;  // stores INDICES, front = index of current maximum

    for (int i = 0; i < n; i++) {
        // ─────────────────────────────────────────
        // Remove elements outside the window
        // ─────────────────────────────────────────
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();

        // ─────────────────────────────────────────
        // Remove elements smaller than arr[i] from back
        // They can NEVER be the maximum of any future window
        // (arr[i] is newer AND larger — strictly dominates them)
        // ─────────────────────────────────────────
        while (!dq.empty() && arr[dq.back()] < arr[i])
            dq.pop_back();

        dq.push_back(i);

        // Window is full — record maximum (front of deque)
        if (i >= k - 1)
            result.push_back(arr[dq.front()]);
    }

    return result;
}

// arr = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
// res = [3,  3,  5,  5, 6, 7]

// Dry run:
// i=0: dq=[] → push 0. dq=[0]
// i=1: arr[1]=3 > arr[0]=1 → pop 0, push 1. dq=[1]
// i=2: arr[2]=-1 < arr[1]=3 → push 2. dq=[1,2]. window full → result=[3]
// i=3: arr[3]=-3 < arr[2]=-1 → push 3. dq=[1,2,3]. front=1 valid → result=[3,3]
// i=4: arr[4]=5 > arr[3]=-3 → pop 3
//              5 > arr[2]=-1 → pop 2
//              5 > arr[1]=3  → pop 1. push 4. dq=[4]. front=4 valid → result=[3,3,5]
// i=5: arr[5]=3 < arr[4]=5. push 5. dq=[4,5]. front=4 valid → result=[3,3,5,5]
// i=6: arr[6]=6 > arr[5]=3 → pop 5
//              6 > arr[4]=5 → pop 4. push 6. dq=[6]. result=[3,3,5,5,6]
// i=7: arr[7]=7 > arr[6]=6 → pop 6. push 7. dq=[7]. result=[3,3,5,5,6,7] ✅
```

Why O(n)? Each element is pushed onto the deque exactly once and popped at most once. Total operations = 2n = O(n). The key insight: Elements popped from the back are permanently useless — they are older AND smaller. No future window can prefer them over the current element. This is the monotonic deque principle.

### 🔵 Sliding Window Minimum

```cpp
vector<int> minSlidingWindow(vector<int>& arr, int k) {
    int n = arr.size();
    vector<int> result;
    deque<int> dq;  // monotonic INCREASING deque

    for (int i = 0; i < n; i++) {
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();

        // Pop elements LARGER than arr[i] (not the minimum anymore)
        while (!dq.empty() && arr[dq.back()] > arr[i])
            dq.pop_back();

        dq.push_back(i);

        if (i >= k - 1)
            result.push_back(arr[dq.front()]);
    }

    return result;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/06_Sliding_Window_Max_Min.cpp`

## 🔁 9. Circular Queue — Design Problem

Design a circular queue with fixed capacity supporting all operations in O(1).

```cpp
struct MyCircularQueue {
    vector<int> data;
    int head = 0;
    int tail = 0;    // points to next empty slot
    int sz = 0;
    int cap;

    MyCircularQueue(int k) : data(k), cap(k) {}

    bool enQueue(int val) {
        if (isFull()) return false;
        data[tail] = val;
        tail = (tail + 1) % cap;
        sz++;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;
        head = (head + 1) % cap;
        sz--;
        return true;
    }

    int Front() {
        if (isEmpty()) return -1;
        return data[head];
    }

    int Rear() {
        if (isEmpty()) return -1;
        return data[(tail - 1 + cap) % cap];
    }

    bool isEmpty() { return sz == 0; }
    bool isFull()  { return sz == cap; }
};
```

Why (tail - 1 + cap) % cap for rear? tail points to the next EMPTY slot. The last filled slot is one before it. Adding cap before the modulo prevents negative results when tail == 0.

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/07_Design_Circular_Queue.cpp`

## 🏗️ 10. Priority Queue — When Order Matters More Than Arrival

A priority queue is a queue where the element with highest priority dequeues first, not the one that arrived first.

```cpp
#include <queue>

// Max-heap (default) — largest element at top
priority_queue<int> maxPQ;
maxPQ.push(3);
maxPQ.push(1);
maxPQ.push(4);
maxPQ.push(1);
maxPQ.push(5);
maxPQ.top();   // 5 (largest)
maxPQ.pop();   // removes 5

// Min-heap — smallest element at top
priority_queue<int, vector<int>, greater<int>> minPQ;
minPQ.push(3);
minPQ.push(1);
minPQ.push(4);
minPQ.top();   // 1 (smallest)

// Priority queue of pairs (sorted by first element by default)
priority_queue<pair<int,int>> pqPairs;
pqPairs.push({2, 'a'});
pqPairs.push({1, 'b'});
pqPairs.top();  // {2, 'a'} — larger first element wins

// Custom comparator
auto cmp = [](pair<int,int> a, pair<int,int> b) {
    return a.first > b.first;  // min-heap by first element
};
priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> customPQ(cmp);
```

**Complexity:**

| Operation | Time |
|---|---|
| push(x) | O(log n) |
| pop() | O(log n) |
| top() | O(1) |
| Build from n elements | O(n) |

**Internals:** A priority queue is implemented as a binary heap — a complete binary tree stored in an array where every parent is ≥ all its children (max-heap).

### 🔵 Dijkstra's Algorithm — Priority Queue in Action

```cpp
vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src, int n) {
    vector<int> dist(n, INT_MAX);
    // min-heap: {distance, node}
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, node] = pq.top(); pq.pop();

        if (d > dist[node]) continue;  // stale entry

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                pq.push({newDist, neighbor});
            }
        }
    }

    return dist;
}
```

Why priority queue and not regular queue? Regular BFS works for unweighted graphs because each edge has cost 1 — BFS naturally processes nodes in order of distance. With weighted edges, a regular queue doesn't guarantee processing by shortest distance. The priority queue always processes the closest unvisited node next.

### 🔵 K Largest Elements

```cpp
vector<int> kLargest(vector<int>& arr, int k) {
    // Use min-heap of size k
    // Maintain invariant: heap contains the k largest elements seen so far
    priority_queue<int, vector<int>, greater<int>> minPQ;

    for (int x : arr) {
        minPQ.push(x);
        if ((int)minPQ.size() > k)
            minPQ.pop();   // remove smallest — keep only k largest
    }

    vector<int> result;
    while (!minPQ.empty()) {
        result.push_back(minPQ.top());
        minPQ.pop();
    }
    return result;
}
```

Why min-heap for k largest? The min-heap efficiently tracks when a new element is larger than the current kth largest (the top of the min-heap). If the new element > top, it belongs in the k largest — pop the smallest and push the new one.

### 🔵 Kth Largest Element in a Stream

```cpp
struct KthLargest {
    priority_queue<int, vector<int>, greater<int>> minPQ;
    int k;

    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }

    int add(int val) {
        minPQ.push(val);
        if ((int)minPQ.size() > k)
            minPQ.pop();
        return minPQ.top();  // kth largest = smallest in heap
    }
};
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/08_Priority_Queue_Problems.cpp`

## 🧮 11. Topological Sort (Kahn's Algorithm) — Queue for DAGs

Kahn's algorithm uses a queue to process nodes with in-degree 0 in topological order.

```cpp
vector<int> topoSort(vector<vector<int>>& adj, int n) {
    vector<int> inDegree(n, 0);

    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            inDegree[v]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (inDegree[i] == 0)
            q.push(i);

    vector<int> order;

    while (!q.empty()) {
        int node = q.front(); q.pop();
        order.push_back(node);

        for (int neighbor : adj[node]) {
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0)
                q.push(neighbor);
        }
    }

    // If order.size() != n, there's a cycle
    return order.size() == n ? order : vector<int>{};
}
```

Why queue here and not stack? Kahn's with a queue gives one valid topological order. Using a stack gives another valid order. Using a priority queue gives the lexicographically smallest topological order. All are valid topological sorts — the choice of data structure determines which valid order you get.

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/09_Kahn_Topological_Sort.cpp`

## 🔄 12. 0-1 BFS — Deque for 0/1 Weighted Graphs

When edge weights are either 0 or 1 (not general weights), 0-1 BFS runs in O(V+E) — faster than Dijkstra's O((V+E) log V).

```cpp
vector<int> bfs01(vector<vector<pair<int,int>>>& adj, int src, int n) {
    // adj[u] = { {v, weight} } where weight is 0 or 1
    vector<int> dist(n, INT_MAX);
    deque<int> dq;

    dist[src] = 0;
    dq.push_back(src);

    while (!dq.empty()) {
        int node = dq.front(); dq.pop_front();

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                if (weight == 0)
                    dq.push_front(neighbor);   // free move — goes to front
                else
                    dq.push_back(neighbor);    // costs 1 — goes to back
            }
        }
    }

    return dist;
}
```

**Why this works:**

- 0-weight edges don't increase distance — the neighbor is at the same level as the current node. Push to front so it's processed at the same "distance level."
- 1-weight edges increase distance by 1 — push to back to process at the next level.
- The deque maintains elements in non-decreasing distance order, like a priority queue but O(1) per operation.

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/10_Zero_One_BFS.cpp`

### 🎤 Interview Q&A

**❓ Why is 0-1 BFS correct with a deque?**

At any time the deque contains only distances d and d + 1, in this order. An edge of weight 0 gives distance d, so the node goes to the front; weight 1 gives d + 1, so it goes to the back. The order stays sorted without a heap, and the first element is always the smallest, as in Dijkstra. Every edge causes at most one successful push per improvement, so the time is O(V + E). A node can be in the deque twice, so an outdated entry must be skipped or must not change anything.

## 🏪 13. Task Scheduler — Queue-Based Simulation

**Problem:** Given tasks and a cooldown n, find minimum time to execute all tasks.

```cpp
int leastInterval(vector<char>& tasks, int n) {
    // Count task frequencies
    unordered_map<char, int> freq;
    for (char t : tasks) freq[t]++;

    // Max-heap to always pick most frequent task
    priority_queue<int> maxPQ;
    for (auto& [c, f] : freq) maxPQ.push(f);

    // Queue tracks (remaining_count, available_at_time)
    queue<pair<int,int>> cooldown;
    int time = 0;

    while (!maxPQ.empty() || !cooldown.empty()) {
        time++;

        if (!maxPQ.empty()) {
            int cnt = maxPQ.top() - 1;  // execute most frequent task
            maxPQ.pop();
            if (cnt > 0)
                cooldown.push({cnt, time + n});  // available after cooldown
        }

        // Release tasks whose cooldown has expired
        if (!cooldown.empty() && cooldown.front().second == time) {
            maxPQ.push(cooldown.front().first);
            cooldown.pop();
        }
    }

    return time;
}
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/11_Task_Scheduler.cpp`

## 🔢 14. Implement Queue — First Non-Repeating Character in Stream

```cpp
// For a stream of characters, at each step find the first
// character that hasn't repeated yet

vector<char> firstNonRepeating(string stream) {
    queue<char> q;               // maintains candidates in order
    unordered_map<char,int> freq;
    vector<char> result;

    for (char c : stream) {
        freq[c]++;
        q.push(c);

        // Remove front elements that are now repeating
        while (!q.empty() && freq[q.front()] > 1)
            q.pop();

        result.push_back(q.empty() ? '#' : q.front());
    }

    return result;
}
// stream = "aababc"
// result = ['a', '#', 'b', 'b', '#', 'c']
// 'a' → freq a=1 → q=[a]      → 'a'
// 'a' → freq a=2 → a removed  → '#'
// 'b' → freq b=1 → q=[b]      → 'b'
// 'a' → freq a=3 → q=[b,a]    → 'b'
// 'b' → freq b=2 → both removed → '#'
// 'c' → freq c=1 → q=[c]      → 'c'
```

> 📁 Runnable file: `DSA Patterns/Stack and Queue/Theory/Queue/12_First_Non_Repeating_Char.cpp`

## 🔴 15. Edge Cases and Common Pitfalls

🔴 Calling front(), back(), or pop() on empty queue: Undefined behavior — always guard with !q.empty().

```cpp
// DANGEROUS:
int val = q.front();  // crash if q is empty

// SAFE:
if (!q.empty()) {
    int val = q.front();
    q.pop();
}
```

🔴 std::queue::pop() doesn't return a value: Just like std::stack::pop(), this is void. Always call front() first.

```cpp
// WRONG:
int val = q.pop();  // compile error!

// CORRECT:
int val = q.front();
q.pop();
```

🔴 Modifying the queue while BFS is in progress: If you push a node to the queue but forget to mark it visited, it might get pushed again by another neighbor, causing repeated processing.

```cpp
// WRONG — node pushed twice:
while (!q.empty()) {
    int node = q.front(); q.pop();
    visited[node] = true;     // too late, might be in queue twice
    for (int nb : adj[node])
        if (!visited[nb]) q.push(nb);
}

// CORRECT — mark when pushing:
visited[start] = true;
q.push(start);
while (!q.empty()) {
    int node = q.front(); q.pop();
    for (int nb : adj[node])
        if (!visited[nb]) {
            visited[nb] = true;  // mark before pushing
            q.push(nb);
        }
}
```

🔴 levelSize must be captured BEFORE the inner loop:

```cpp
// WRONG — q.size() changes as you push new nodes:
for (int i = 0; i < q.size(); i++) {  // q.size() grows in loop!
    // processes more nodes than intended

// CORRECT — capture size before processing:
int levelSize = q.size();
for (int i = 0; i < levelSize; i++) {
    // processes exactly one level
```

🔴 Priority queue gives max by default — easy to confuse with min:

```cpp
priority_queue<int> pq;          // MAX-heap — top() = largest
pq.push(3); pq.push(1); pq.push(5);
pq.top();   // 5 ← LARGEST

priority_queue<int, vector<int>, greater<int>> minpq;  // MIN-heap
minpq.push(3); minpq.push(1); minpq.push(5);
minpq.top();   // 1 ← SMALLEST
```

🔴 Deque index access doesn't validate bounds: Like arrays, dq[i] for out-of-bounds index is undefined behavior. Use dq.at(i) for bounds-checked access.

🔴 Using int indices when queue might hold more than INT\_MAX elements: Rare in practice, but always use size\_t or long long for very large structures.

## 📐 16. Queue vs Stack vs Deque — When to Use What

| Property | Queue (FIFO) | Stack (LIFO) | Deque |
|---|---|---|---|
| Add/Remove at front | O(1) pop only | ❌ O(n) | ✅ O(1) |
| Add/Remove at back | O(1) push only | O(1) push/pop | ✅ O(1) |
| Random access | ❌ | ❌ | ✅ O(1) |
| BFS | ✅ Perfect | ❌ | ✅ |
| DFS | ❌ | ✅ Perfect | ✅ |
| Sliding window max/min | ❌ | ❌ | ✅ Perfect |
| 0-1 BFS | ❌ | ❌ | ✅ Perfect |
| Level-order traversal | ✅ Perfect | ❌ | ✅ |

## 📊 17. Complexity Summary

| Algorithm / Problem | Time | Space | Key Structure |
|---|---|---|---|
| BFS (graph) | O(V + E) | O(V) | Queue |
| BFS (grid m×n) | O(m × n) | O(m × n) | Queue |
| Multi-source BFS | O(V + E) | O(V) | Queue |
| Level-order traversal | O(n) | O(n) | Queue |
| Sliding window max | O(n) | O(k) | Deque |
| 0-1 BFS | O(V + E) | O(V) | Deque |
| Dijkstra | O((V+E) log V) | O(V) | Priority Queue |
| Kahn's topo sort | O(V + E) | O(V) | Queue |
| Queue from 2 stacks | O(1) amortized | O(n) | Two stacks |
| Task scheduler | O(n log n) | O(n) | PQ + Queue |

## 🎓 18. The Questions You Should Answer Cold

**❓ Why does BFS use a queue but DFS uses a stack?**

BFS explores layer by layer — it must finish all nodes at distance k before distance k+1. FIFO queue ensures older (closer) nodes are processed first. DFS explores as deep as possible — it must process the most recently discovered node first to keep diving deeper. LIFO stack ensures that. Wrong data structure gives wrong traversal order.

**❓ Why does BFS give the shortest path in unweighted graphs?**

BFS processes nodes in non-decreasing order of distance from the source (due to FIFO). The first time you reach a node, you've used the minimum number of edges. Any later path to that node would use more edges (since we process closer nodes first). This is the fundamental correctness argument for BFS shortest paths.

**❓ What is the difference between a deque and a queue?**

A queue only allows push to the back and pop from the front (one-sided). A deque allows push and pop at BOTH ends in O(1). All queues are deques but not vice versa. A deque is strictly more powerful but also slightly more complex to use correctly.

**❓ Why is the sliding window maximum algorithm O(n) with a deque?**

Each element is pushed onto the deque exactly once and popped at most once (either from the front when it leaves the window, or from the back when a larger element makes it useless). Total push + pop operations = at most 2n = O(n).

**❓ When should you use priority queue instead of a regular queue?**

When order of processing is determined by priority (value, weight, cost) rather than arrival time. Regular queue for BFS on unweighted graphs (arrival order = distance order). Priority queue for Dijkstra (process by current shortest distance), Prim's MST (process by cheapest edge), and any "always process the best candidate next" problem.

**❓ How does a circular queue avoid wasted space?**

A linear array queue wastes space as the front pointer advances. A circular queue uses modular arithmetic (index + 1) % capacity to wrap the front and back pointers around, reusing vacated slots at the front of the array.

**❓ Why does 0-1 BFS use a deque instead of a queue or priority queue?**

0-weight edges don't increase distance, so their targets belong at the FRONT of the processing order (same distance level). 1-weight edges increase distance by 1, so their targets go to the BACK. A deque provides O(1) push at both ends. A regular queue can't push to the front. A priority queue would work but costs O(log n) per operation unnecessarily.

## 🏁 Summary — The Core Mental Model

A queue is a named, FIFO-ordered container whose front always holds the element that has been waiting longest. This property maps perfectly to three classes of problems:

1. Ordered exploration — BFS, level-order traversal. You want to fully explore one "level" or "distance" before moving to the next. The element that entered first represents a closer/earlier state and must be processed first.
2. Sliding window with order — The deque variant maintains a window of candidates in a useful order (monotonic), evicting elements that are either out of the window or permanently dominated. Deque's two-ended nature lets you evict from both sides.
3. Priority-based processing — The priority queue variant breaks strict FIFO in favor of "best candidate first," enabling Dijkstra, Prim, and all greedy graph algorithms.

**The power hierarchy:**

- Regular queue → O(n) BFS, level-order, FIFO simulation
- Deque → O(n) sliding window extremes, 0-1 BFS
- Priority queue → O(n log n) Dijkstra, Prim, k-largest/smallest

Everything in queue theory — from the elegance of multi-source BFS treating multiple origins as one, to the deque's two-ended monotonic maintenance in sliding window maximum, to the priority queue turning BFS into Dijkstra — flows from one fact: the order in which you process elements determines what problems you can solve, and the queue family gives you precise control over that order. 🚀

## ⚡ Cheat Sheet

| Structure | Push / pop | Typical use |
|---|---|---|
| Queue | back / front O(1) | BFS, simulation |
| Deque | both ends O(1) | window maximum, 0-1 BFS |
| Circular queue | O(1), fixed size | buffers |
| Priority queue | O(log N) | Dijkstra, K largest, scheduling |
| Monotonic deque | amortised O(1) | window max / min, DP |

> 🔑 Save `q.size()` before a level loop, mark at push, and check for empty before `front()`.
