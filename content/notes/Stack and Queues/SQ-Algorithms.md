# 📘 Stacks & Queues — Algorithms and Programs

> 🎯 After these notes you can code 17 stack and queue algorithms, from bracket matching to DSU with rollback and the two-stack queue with aggregates.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Stack basics: 1-4"] --> B["Monotonic, histogram, min stack, DFS: 5-8"]
  C["Queue basics: 9-12"] --> D["Monotonic queue, BFS: 13-15"]
  B --> E["CP: 16-17"]
  D --> E
```

## BASICS — STACK

### 1. 📦 LIFO Principle

**Category:** Basics - Stack | Type: Data Structure

**Theory:** Stack follows Last-In-First-Out — the last element pushed is the first one popped. Think of a stack of plates 🍽️. Only the top is accessible at any time. Three core operations: push (insert at top), pop (remove from top), top/peek (view top without removing). All O(1).

**Key Insight:** Any problem involving reversal, backtracking, or matching recent elements is a strong signal to use a stack.

```cpp
stack<int> st;
st.push(10);        // [10]
st.push(20);        // [10, 20]
st.top();           // 20
st.pop();           // [10]
st.empty();         // false
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/01_LIFO_Stack.cpp`

```cpp file="Stack and Queue/Exercises/01_LIFO_Stack.cpp"
```

### 2. 🔗 Balanced Parentheses

**Category:** Basics - Stack | Type: Fundamental

**Theory:** Validate if brackets ()[]{} are properly nested and closed. Push every opening bracket. On every closing bracket, check if top of stack is the matching opener — if yes pop, else invalid. At the end, stack must be empty.

**Key Insight:** Stack naturally tracks the most recent unmatched opener — exactly what you need for nesting validation.

```cpp
stack<char> st;
for (char c : s) {
    if (c=='(' || c=='{' || c=='[') st.push(c);
    else {
        if (st.empty()) return false;
        if (c==')' && st.top()!='(') return false;
        if (c=='}' && st.top()!='{') return false;
        if (c==']' && st.top()!='[') return false;
        st.pop();
    }
}
return st.empty();
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/02_BalancedParentheses.cpp`

```cpp file="Stack and Queue/Exercises/02_BalancedParentheses.cpp"
```

### 3. 🧮 Expression Evaluation

**Category:** Basics - Stack | Type: Fundamental

**Theory:** Evaluate Postfix (RPN) expressions like 3 4 + 2 \* = 14. Scan left to right — if operand → push. If operator → pop two operands, apply operator, push result.

**For Prefix:** scan right to left with same logic.

**Key Insight:** Postfix/Prefix eliminate the need for parentheses entirely — operator precedence is already encoded in the order. Stack perfectly handles the "most recent two operands" requirement.

```cpp
stack<int> st;
for (auto& token : tokens) {
    if (isOperand(token)) st.push(stoi(token));
    else {
        int b = st.top(); st.pop();
        int a = st.top(); st.pop();
        if (token=="+") st.push(a+b);
        if (token=="-") st.push(a-b);
        if (token=="*") st.push(a*b);
    }
}
return st.top();
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/03_ExpressionEvaluation.cpp`

```cpp file="Stack and Queue/Exercises/03_ExpressionEvaluation.cpp"
```

### 4. ➡️ Infix to Postfix (Shunting-Yard)

**Category:** Basics - Stack | Type: Fundamental

**Theory:** Dijkstra's Shunting-Yard algorithm converts a + b \* c → a b c \* +. Rules:

- Operand → output directly
- Operator → pop operators of higher or equal precedence from stack to output, then push current
- ( → push to stack, ) → pop until matching (

**Key Insight:** Stack holds "pending" operators. Higher precedence operators get resolved before lower ones — naturally modeled by a stack.

```cpp
map<char,int> prec = {{'+',1},{'-',1},{'*',2},{'/',2}};
stack<char> st; string output;
for (char c : expr) {
    if (isalnum(c)) output += c;
    else if (c == '(') st.push(c);
    else if (c == ')') {
        while (st.top() != '(') { output += st.top(); st.pop(); }
        st.pop();
    } else {
        while (!st.empty() && prec[st.top()] >= prec[c])
            { output += st.top(); st.pop(); }
        st.push(c);
    }
}
while (!st.empty()) { output += st.top(); st.pop(); }
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/04_InfixToPostfix.cpp`

```cpp file="Stack and Queue/Exercises/04_InfixToPostfix.cpp"
```

## ADVANCED STACK

### 5. 📉 Monotonic Stack

**Category:** Advanced Stack | Type: CP Technique

**Theory:** A stack that maintains elements in strictly increasing or decreasing order. When a new element breaks the monotonicity, pop elements until the order is restored. Each element is pushed and popped at most once → O(n) total.

**Classic use:** Next Greater Element, Next Smaller Element, Previous Greater Element.

**Key Insight:** When you pop element x because of incoming y, it means y is the next greater/smaller element for x. This gives you the answer for all popped elements in one pass.

```cpp
// Next Greater Element
vector<int> nge(n, -1);
stack<int> st; // stores indices
for (int i = 0; i < n; i++) {
    while (!st.empty() && arr[st.top()] < arr[i]) {
        nge[st.top()] = arr[i]; // i is the NGE for st.top()
        st.pop();
    }
    st.push(i);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/05_MonotonicStack.cpp`

```cpp file="Stack and Queue/Exercises/05_MonotonicStack.cpp"
```

### 6. 📊 Largest Rectangle in Histogram

**Category:** Advanced Stack | Type: CP Technique

**Theory:** Find the maximum area rectangle in a histogram. For each bar, the rectangle extending through it has height = that bar's height, and width = how far left and right you can extend before hitting a shorter bar.

**Key Insight:** Use a monotonic increasing stack of indices. When a bar shorter than stack top is found, the stack top can no longer extend right — calculate its area: height[top] × (i - left - 1) where left = new stack top.

```cpp
stack<int> st;
int maxArea = 0;
for (int i = 0; i <= n; i++) {
    int h = (i == n) ? 0 : heights[i];
    while (!st.empty() && heights[st.top()] > h) {
        int height = heights[st.top()]; st.pop();
        int width = st.empty() ? i : i - st.top() - 1;
        maxArea = max(maxArea, height * width);
    }
    st.push(i);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/06_LargestRectangleHistogram.cpp`

```cpp file="Stack and Queue/Exercises/06_LargestRectangleHistogram.cpp"
```

### 7. 🔢 Min-Stack / Max-Stack

**Category:** Advanced Stack | Type: Data Structure

**Theory:** A stack that supports getMin() or getMax() in O(1) at all times. Approach: maintain an auxiliary stack that stores the current min/max alongside the main stack. When you push, also push current min to aux stack. When you pop, pop from both.

**Key Insight:** The aux stack tracks min/max at each "historical state" of the stack. So after any pop, the previous min is instantly restored from aux.

```cpp
stack<int> st, minSt;
void push(int x) {
    st.push(x);
    minSt.push(minSt.empty() ? x : min(x, minSt.top()));
}
void pop() { st.pop(); minSt.pop(); }
int getMin() { return minSt.top(); }
```

> 💡 Alternative: store {value, currentMin} pairs in a single stack

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/07_MinStack_MaxStack.cpp`

```cpp file="Stack and Queue/Exercises/07_MinStack_MaxStack.cpp"
```

### 8. 🔁 Iterative DFS

**Category:** Advanced Stack | Type: Traversal

**Theory:** Replace the call stack of recursive DFS with an explicit stack. Eliminates risk of stack overflow for deep trees/graphs. Behavior is identical to recursive DFS — push unvisited neighbors, process node when popped.

**Key Insight:** Recursion implicitly uses the system call stack. Replacing it with an explicit stack gives you full control — same logic, no overflow risk, and you can pause/resume traversal.

```cpp
stack<int> st;
st.push(src); visited[src] = true;
while (!st.empty()) {
    int v = st.top(); st.pop();
    // process v
    for (int u : adj[v])
        if (!visited[u]) { visited[u] = true; st.push(u); }
}
```

> ⚠️ For exact pre/post order matching with recursion, use {node, parent} pairs or a visited flag

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/08_IterativeDFS.cpp`

```cpp file="Stack and Queue/Exercises/08_IterativeDFS.cpp"
```

#### 🎤 Interview Q&A

**❓ Is iterative DFS with a stack exactly the same as recursive DFS?**

Not automatically. If I push all neighbours at once, the last pushed neighbour is visited first, so the order is reversed, and a node may be pushed several times before it is visited; therefore I check visited at the pop. There is also no natural "after the children" moment, which is needed for finish times, bridges or tree DP. To copy recursion exactly, I store (node, index of the next edge) on the stack and advance one edge at a time. When no edge is left, the node is finished.

## BASICS — QUEUE

### 9. 🚶 FIFO Principle

**Category:** Basics - Queue | Type: Data Structure

**Theory:** Queue follows First-In-First-Out — the first element enqueued is the first dequeued. Think of a line at a ticket counter 🎟️. Elements enter from the rear and leave from the front. Core ops: push/enqueue (rear), pop/dequeue (front), front, back — all O(1).

**Key Insight:** Any problem involving order preservation, level-by-level processing, or waiting lines calls for a queue. BFS is the canonical example.

```cpp
queue<int> q;
q.push(10);    // enqueue
q.push(20);
q.front();     // 10
q.back();      // 20
q.pop();       // dequeue → removes 10
q.size();      // 1
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/09_FIFO_Queue.cpp`

```cpp file="Stack and Queue/Exercises/09_FIFO_Queue.cpp"
```

### 10. 🔄 Circular Queue

**Category:** Basics - Queue | Type: Implementation

**Theory:** A fixed-size queue implemented as a circular array. Uses two pointers front and rear that wrap around using modulo. Avoids the "false full" problem of linear queue implementation where shifting wastes space.

**Key Insight:** (rear + 1) % capacity == front → queue is full. front == rear → queue is empty. The circular wrap-around makes full use of all allocated space.

```cpp
int arr[N], front = 0, rear = 0, sz = 0;
void enqueue(int x) {
    arr[rear] = x;
    rear = (rear + 1) % N;
    sz++;
}
int dequeue() {
    int val = arr[front];
    front = (front + 1) % N;
    sz--;
    return val;
}
bool isFull() { return sz == N; }
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/10_CircularQueue.cpp`

```cpp file="Stack and Queue/Exercises/10_CircularQueue.cpp"
```

### 11. 🔀 Deque (Double-Ended Queue)

**Category:** Basics - Queue | Type: Data Structure

**Theory:** Supports O(1) insertion and deletion at both ends — front and back. Combines functionality of stack and queue. Implemented as a doubly-linked list or a segmented array (like std::deque in C++).

**Key Insight:** Deque is the Swiss Army knife 🔪 of linear structures. Used as the underlying structure for Monotonic Queue, 0-1 BFS, and sliding window problems.

```cpp
deque<int> dq;
dq.push_front(1);   // front insert
dq.push_back(2);    // back insert
dq.front();         // view front
dq.back();          // view back
dq.pop_front();     // remove front
dq.pop_back();      // remove back
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/11_Deque.cpp`

```cpp file="Stack and Queue/Exercises/11_Deque.cpp"
```

### 12. ⚖️ Priority Queue

**Category:** Basics - Queue | Type: Data Structure

**Theory:** Always gives access to the highest (or lowest) priority element in O(1). Internally implemented as a binary heap. Insert: O(log n). Extract max/min: O(log n). Used in Dijkstra, Prim's, Huffman, scheduling.

**Key Insight:** Not FIFO — order is determined by priority (value), not insertion order. Max-heap by default in C++ STL.

```cpp
// Max-heap (default)
priority_queue<int> pq;
pq.push(5); pq.push(1); pq.push(3);
pq.top();   // 5
pq.pop();   // removes 5

// Min-heap
priority_queue<int, vector<int>, greater<int>> minPQ;

// Custom comparator
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq2;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/12_PriorityQueue.cpp`

```cpp file="Stack and Queue/Exercises/12_PriorityQueue.cpp"
```

## ADVANCED QUEUE

### 13. 🪟 Monotonic Queue

**Category:** Advanced Queue | Type: CP Technique

**Theory:** A deque that maintains elements in monotonic (increasing or decreasing) order. Classic use: Sliding Window Maximum/Minimum in O(n) total. When a new element enters the window, remove all smaller (for max) elements from the back — they can never be the answer. Remove elements outside the window from the front.

**Key Insight:** Each element is added and removed from the deque at most once → O(n) total. At any point, dq.front() gives the window's max/min in O(1).

```cpp
// Sliding window maximum (window size k)
deque<int> dq; // stores indices
vector<int> res;
for (int i = 0; i < n; i++) {
    while (!dq.empty() && dq.front() < i-k+1) dq.pop_front();
// out of window
    while (!dq.empty() && arr[dq.back()] < arr[i]) dq.pop_back(); // smaller → useless
    dq.push_back(i);
    if (i >= k-1) res.push_back(arr[dq.front()]);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/13_MonotonicQueue.cpp`

```cpp file="Stack and Queue/Exercises/13_MonotonicQueue.cpp"
```

#### 🎤 Interview Q&A

**❓ Monotonic queue, heap or segment tree for the window maximum?**

The monotonic queue is O(N) in total: a new element removes smaller ones from the back, since they can never be the maximum again, and expired indices leave at the front. A heap with lazy deletion costs O(N log N) but also gives other elements such as the K-th largest with more work. A segment tree costs O(log N) per query and allows windows of any size and updates. For a fixed or forward-moving window I use the deque.

### 14. 0️⃣1️⃣ 0-1 BFS

**Category:** Advanced Queue | Type: Graph Algorithm

**Theory:** Shortest path on a graph where edge weights are only 0 or 1. Instead of Dijkstra (O(E log V)), use a deque: push to front for 0-weight edges, push to back for 1-weight edges. This maintains the deque in sorted order of distances.

**Key Insight:** It's like BFS but the deque acts as a "two-level" priority queue. 0-cost edges don't increase distance, so they're prioritized (pushed to front). O(V + E) — faster than Dijkstra for binary weights.

```cpp
vector<int> dist(n, INT_MAX);
deque<int> dq;
dist[src] = 0; dq.push_back(src);
while (!dq.empty()) {
    int v = dq.front(); dq.pop_front();
    for (auto [u, w] : adj[v]) {
        if (dist[v] + w < dist[u]) {
            dist[u] = dist[v] + w;
            if (w == 0) dq.push_front(u);  // 0-cost → front
            else dq.push_back(u);           // 1-cost → back
        }
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/14_ZeroOne_BFS.cpp`

```cpp file="Stack and Queue/Exercises/14_ZeroOne_BFS.cpp"
```

### 15. 🌊 BFS (Breadth First Search)

**Category:** Advanced Queue | Type: Traversal

**Theory:** (Also covered in Trees!) Explores graph level by level using a queue. Guarantees shortest path (in terms of number of edges) in unweighted graphs. Visits all nodes at distance d before any node at distance d+1.

**Key Insight:** Queue ensures FIFO ordering which directly maps to level-by-level expansion. BFS "wavefront" spreads uniformly → shortest path property.

```cpp
vector<int> dist(n, -1);
queue<int> q;
dist[src] = 0; q.push(src);
while (!q.empty()) {
    int v = q.front(); q.pop();
    for (int u : adj[v]) {
        if (dist[u] == -1) {
            dist[u] = dist[v] + 1;
            q.push(u);
        }
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/15_BFS.cpp`

```cpp file="Stack and Queue/Exercises/15_BFS.cpp"
```

## CP SPECIFIC

### 16. 🔄 DSU with Rollback

**Category:** CP Specific | Type: Advanced CP

**Theory:** Disjoint Set Union (DSU) where you can undo merge operations. Instead of path compression (which is hard to undo), use union by rank only. Use a stack to record every merge — each entry stores the nodes whose parent/rank changed. To rollback, pop and restore.

**Key Insight:** Path compression permanently changes parent pointers → can't undo. Union by rank changes at most 2 values per merge → easily reversible. Used in offline dynamic connectivity problems.

```cpp
stack<pair<int*,int>> history; // {pointer, old value}
void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (rank[a] < rank[b]) swap(a, b);
    history.push({&parent[b], parent[b]});
    history.push({&rank[a], rank[a]});
    parent[b] = a;
    if (rank[a] == rank[b]) rank[a]++;
}
void rollback() {
    // pop and restore two entries
    auto [ptr1, val1] = history.top(); history.pop(); *ptr1 = val1;
    auto [ptr2, val2] = history.top(); history.pop(); *ptr2 = val2;
}
```

> 🔥 Used with offline divide & conquer for dynamic graph connectivity

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/16_DSU_Rollback.cpp`

```cpp file="Stack and Queue/Exercises/16_DSU_Rollback.cpp"
```

#### 🎤 Interview Q&A

**❓ Why can't path compression be used in a DSU with rollback?**

Rollback must undo the last union in O(1), so each union may change only a constant number of values: one parent and one size. Path compression changes many parents during a find, and undoing them would be expensive and would break the amortised analysis. With union by size alone the tree height is at most log N, so find costs O(log N). This DSU is used in offline dynamic connectivity, where edges live in time intervals of a segment tree.

### 17. 🏗️ Two-Stack Queue

**Category:** CP Specific | Type: Logic

**Theory:** Implement a queue using two stacks. Stack inbox receives all pushes. Stack outbox serves all pops. When outbox is empty and a pop is needed, pour all elements from inbox to outbox (reversing order). This gives amortized O(1) per operation.

**Key Insight:** Pouring reverses the order — what was "bottom" in inbox (earliest inserted) becomes "top" in outbox (first to be dequeued). Each element is moved at most twice total → amortized O(1).

```cpp
stack<int> inbox, outbox;
void enqueue(int x) { inbox.push(x); }
int dequeue() {
    if (outbox.empty()) {
        while (!inbox.empty()) {
            outbox.push(inbox.top()); inbox.pop(); // pour
        }
    }
    int val = outbox.top(); outbox.pop();
    return val;
}
int front() {
    if (outbox.empty())
        while (!inbox.empty()) { outbox.push(inbox.top());
inbox.pop(); }
    return outbox.top();
}
```

> 💡 This is the logic behind functional/persistent queues in functional programming

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Stack and Queue/Exercises/17_TwoStackQueue.cpp`

```cpp file="Stack and Queue/Exercises/17_TwoStackQueue.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you get the minimum or GCD of a sliding window with a two-stack queue?**

Each stack stores, for every element, the aggregate of everything below it and itself. Pushing updates the aggregate of the back stack in O(1). When the front stack is empty, all elements move over and their aggregates are recomputed. The answer for the whole queue is the combination of both top aggregates. It is amortised O(1) and works for every associative operation, also GCD or matrix products, which have no inverse and cannot be handled with prefix values.

## ⚡ Cheat Sheet — Quick Reference Summary

| # | Algorithm | Time | Use When |
|---|---|---|---|
| 1 | LIFO Stack | O(1) ops | Reversal, backtracking, nesting |
| 2 | Balanced Parentheses | O(n) | Bracket/tag validation |
| 3 | Expression Evaluation | O(n) | Postfix/Prefix evaluation |
| 4 | Infix to Postfix | O(n) | Expression conversion |
| 5 | Monotonic Stack | O(n) | Next greater/smaller element |
| 6 | Largest Rectangle | O(n) | Max area in histogram |
| 7 | Min/Max Stack | O(1) getMin | Constant time min/max |
| 8 | Iterative DFS | O(V+E) | DFS without recursion |
| 9 | FIFO Queue | O(1) ops | Order-preserving processing |
| 10 | Circular Queue | O(1) ops | Fixed-size ring buffer |
| 11 | Deque | O(1) both ends | Flexible front/back access |
| 12 | Priority Queue | O(log n) | Always need best element |
| 13 | Monotonic Queue | O(n) | Sliding window min/max |
| 14 | 0-1 BFS | O(V+E) | Shortest path, 0/1 weights |
| 15 | BFS | O(V+E) | Shortest path unweighted |
| 16 | DSU with Rollback | O(log n) per op | Undoable union operations |
| 17 | Two-Stack Queue | O(1) amortized | Queue from two stacks |

