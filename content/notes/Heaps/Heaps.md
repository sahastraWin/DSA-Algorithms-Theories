# 📘 Heaps — Complete Theory

> 🎯 After these notes you can explain the heap property and array layout, prove that building a heap is O(N), and solve top-K, merge and median problems.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Complete binary tree"] --> B["Array layout"]
  B --> C["Sift up / down"]
  C --> D["Build O(n), heap sort"]
  C --> E["Priority queue"]
  E --> F["Top K, K-way merge"]
  E --> G["Two heaps: median"]
```

## 🧠 1. What IS a Heap, Really?

A Heap is a complete binary tree that satisfies the heap property. It is NOT a search tree — you cannot efficiently find arbitrary elements. It is purpose-built for one thing: always giving you the extreme element (min or max) in O(1).

**The single most important idea:** a heap is a promise — the root is always the most "important" element, and every insertion or deletion restores that promise in O(log n).

**Two flavors:**

- Max Heap — every parent ≥ its children → root is the maximum
- Min Heap — every parent ≤ its children → root is the minimum

> 💡 A heap does NOT guarantee any ordering among siblings or cousins. Only the parent-child relationship is constrained. This is what makes it weaker than a BST but faster for priority-based access.

## 🔢 2. The Complete Binary Tree Property — Why It Matters

A heap is stored as a complete binary tree — all levels are fully filled except possibly the last, which is filled left to right.

```text
Valid Heap (complete):         Invalid (not complete):
        90                            90
       /  \                          /  \
      80   70                       80   70
     / \   /                       / \     \
    60  50 65                     60  50    65
                                             ← gap here makes it incomplete
```

Why complete binary tree? Because it can be stored in a flat array with zero wasted space and zero pointers. The parent-child relationship is encoded purely through index arithmetic.

## 🏗️ 3. Array Representation — The Core Trick

**For a 0-based array:**

```text
For node at index i:
  Left child:   2 * i + 1
  Right child:  2 * i + 2
  Parent:       (i - 1) / 2
Array:  [90, 80, 70, 60, 50, 65, 40]
Index:    0   1   2   3   4   5   6

Tree view:
           90 (0)
          /       \
       80 (1)    70 (2)
       /  \      /  \
    60(3) 50(4) 65(5) 40(6)
```

**Verify:**

- Parent of index 3 = (3-1)/2 = 1 → node 80 ✅
- Left child of index 1 = 2\*1+1 = 3 → node 60 ✅
- Right child of index 1 = 2\*1+2 = 4 → node 50 ✅

> 🔑 No pointers. No dynamic memory. Pure index math. This is why heaps are incredibly cache-friendly compared to pointer-based trees.

### 📊 Diagram

➕ The array [90, 70, 80, 30, 60, 50] is this tree; the children of i are at 2i+1 and 2i+2:

```mermaid
flowchart TD
  A["0: 90"] --> B["1: 70"]
  A --> C["2: 80"]
  B --> D["3: 30"]
  B --> E["4: 60"]
  C --> F["5: 50"]
```

### 🎤 Interview Q&A

**❓ Is a sorted array a heap, and is a heap a sorted array?**

An array sorted in descending order is a valid max-heap, because every parent stands before its children and is at least as large. The opposite is false: a heap only orders each parent relative to its children, and siblings may have any order. That weaker rule is the reason why heaps are cheap to maintain. It also explains what a heap cannot do well: searching for a value or finding the K-th largest without popping needs O(N) or additional work.

## 📦 4. The Two Fundamental Operations — Heapify

All heap operations reduce to two primitives:

### 🔵 Heapify Up (Bubble Up / Sift Up)

Used after insertion. The new element is placed at the end and bubbles up until the heap property is restored.

```cpp
void heapifyUp(vector<int>& heap, int i) {
    // Max Heap version
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent] < heap[i]) {
            swap(heap[parent], heap[i]);
            i = parent;
        } else {
            break;  // heap property restored
        }
    }
}
```

Trace — inserting 85 into [90, 80, 70, 60, 50, 65, 40]:

```text
Append:   [90, 80, 70, 60, 50, 65, 40, 85]  ← 85 at index 7
Parent of 7 = (7-1)/2 = 3 → value 60
85 > 60 → swap: [90, 80, 70, 85, 50, 65, 40, 60]
Parent of 3 = (3-1)/2 = 1 → value 80
85 > 80 → swap: [90, 85, 70, 80, 50, 65, 40, 60]
Parent of 1 = (1-1)/2 = 0 → value 90
85 < 90 → stop ✅
Final: [90, 85, 70, 80, 50, 65, 40, 60]
```

**Time:** O(log n) — at most travels the height of the tree.

### 🔵 Heapify Down (Bubble Down / Sift Down)

Used after deletion of root. The last element is placed at the root and sinks down until the heap property is restored.

```cpp
void heapifyDown(vector<int>& heap, int i, int n) {
    // Max Heap version
    while (true) {
        int largest = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && heap[left] > heap[largest])
            largest = left;
        if (right < n && heap[right] > heap[largest])
            largest = right;

        if (largest == i) break;  // heap property satisfied

        swap(heap[i], heap[largest]);
        i = largest;
    }
}
```

Trace — deleting root 90 from [90, 85, 70, 80, 50, 65, 40, 60]:

```text
Move last element to root: [60, 85, 70, 80, 50, 65, 40]
i=0: left=85, right=70 → largest=1 (85) → swap
[85, 60, 70, 80, 50, 65, 40]
i=1: left=80, right=50 → largest=3 (80) → swap
[85, 80, 70, 60, 50, 65, 40]
i=3: left=7 (out of bounds), right=8 (out of bounds) → stop ✅
```

**Time:** O(log n) — at most travels the height of the tree.

> 📁 Runnable file: `DSA Patterns/Heap/Theory/01_Heapify_Up_Down.cpp`

## ⚙️ 5. Core Heap Operations — Full Implementation

```cpp
struct MaxHeap {
    vector<int> heap;
    int n;

    MaxHeap() : n(0) {}

    // Insert a new element — O(log n)
    void push(int val) {
        heap.push_back(val);
        n++;
        heapifyUp(n - 1);
    }

    // Remove and return maximum — O(log n)
    int pop() {
        if (n == 0) throw runtime_error("Heap is empty");
        int maxVal = heap[0];
        heap[0] = heap[n - 1];
        heap.pop_back();
        n--;
        if (n > 0) heapifyDown(0);
        return maxVal;
    }

    // Peek at maximum — O(1)
    int top() {
        if (n == 0) throw runtime_error("Heap is empty");
        return heap[0];
    }

    bool empty() { return n == 0; }
    int size()   { return n; }

private:
    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[parent] < heap[i]) {
                swap(heap[parent], heap[i]);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int largest = i;
            int left  = 2 * i + 1;
            int right = 2 * i + 2;
            if (left  < n && heap[left]  > heap[largest]) largest = left;
            if (right < n && heap[right] > heap[largest]) largest = right;
            if (largest == i) break;
            swap(heap[i], heap[largest]);
            i = largest;
        }
    }
};
```

> 📁 Runnable file: `DSA Patterns/Heap/Theory/02_Max_Heap_Implementation.cpp`

## 🔨 6. Building a Heap — O(n) via Floyd's Algorithm

**Naive approach:** Insert n elements one by one → O(n log n).

Floyd's Build Heap — O(n):

Start from the last internal node (index n/2 - 1 in 0-based) and heapify down each node toward the root.

```cpp
void buildHeap(vector<int>& arr) {
    int n = arr.size();
    // Start from last internal node, go to root
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, i, n);
    }
}
```

Why start from n/2 - 1? Nodes from index n/2 to n-1 are all leaf nodes — they trivially satisfy the heap property (no children to violate it). The last internal node is at index n/2 - 1.

Why O(n) and not O(n log n)?

The mathematical proof is elegant. Nodes at height h take O(h) time to heapify down. There are at most ⌈n/2^(h+1)⌉ nodes at height h.

```text
Total work = Σ (h=0 to log n) [ n/2^(h+1) × O(h) ]
           = O(n × Σ (h=0 to ∞) h/2^h )
           = O(n × 2)        ← the series Σ h/2^h converges to 2
           = O(n)             ✅
```

Most nodes are near the bottom (leaves) and do O(1) work. Only a few nodes near the top do O(log n) work.

> 📁 Runnable file: `DSA Patterns/Heap/Theory/03_Build_Heap_Floyd.cpp`

### 🎤 Interview Q&A

**❓ Prove that building a heap is O(N) and not O(N log N).**

Sifting down costs at most the height of the node. Half of the nodes are leaves with height 0, a quarter have height 1, an eighth height 2, and so on. The total is N·Σ h / 2^(h+1), and this series converges to 1, so the work is at most about N. Inserting elements one by one uses sift up, where the many deep nodes pay the full log N, so that is O(N log N) in the worst case. The loop must run from the last parent, n/2 − 1, down to 0, so both subtrees are heaps before a node is processed.

## 🧮 7. Time and Space Complexity

| Operation | Time | Notes |
|---|---|---|
| Build heap | O(n) | Floyd's algorithm |
| Push (insert) | O(log n) | Heapify up |
| Pop (extract max/min) | O(log n) | Heapify down |
| Peek (top) | O(1) | Just heap[0] |
| Search arbitrary element | O(n) | No ordering guarantee |
| Delete arbitrary element | O(log n) | If index known; else O(n) to find + O(log n) |
| Merge two heaps | O(n) | Naive; O(log n) with Fibonacci heap |

> 🚀 Peek is O(1) — this is the entire point of a heap. You pay O(log n) to maintain the invariant so that the best element is always instantly accessible.

## 🎯 8. STL Priority Queue — The Practical Weapon

C++ STL gives you priority\_queue which is a max heap by default.

```cpp
#include <queue>

// Max Heap (default)
priority_queue<int> maxPQ;
maxPQ.push(10);
maxPQ.push(30);
maxPQ.push(20);
cout << maxPQ.top();   // 30
maxPQ.pop();
cout << maxPQ.top();   // 20

// Min Heap
priority_queue<int, vector<int>, greater<int>> minPQ;
minPQ.push(10);
minPQ.push(30);
minPQ.push(20);
cout << minPQ.top();   // 10

// Max Heap of pairs — sorts by first element, then second
priority_queue<pair<int,int>> pairPQ;
pairPQ.push({3, 10});
pairPQ.push({5, 2});
pairPQ.push({5, 8});
cout << pairPQ.top().first;   // 5
cout << pairPQ.top().second;  // 8  ← larger second wins among equal firsts

// Custom comparator — min heap by second element of pair
auto cmp = [](pair<int,int>& a, pair<int,int>& b) {
    return a.second > b.second;  // note: reversed for min heap
};
priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> customPQ(cmp);
```

> ⚠️ STL priority\_queue has NO decrease\_key or random access. If you need those, implement your own heap or use an indexed priority queue.

> 📁 Runnable file: `DSA Patterns/Heap/Theory/04_STL_Priority_Queue.cpp`

### 🎤 Interview Q&A

**❓ Why does `greater<int>` give a min-heap in C++?**

The comparator of priority_queue answers "does a have lower priority than b?", and the element with the highest priority is on top. With the default less, larger values have higher priority, so it is a max-heap. With greater, a > b means a has lower priority, so the smallest value is on top. This is the opposite of what the comparator means in sort, where greater puts the largest first. For structs I write a lambda and pass decltype, or store a pair and use the order of pairs.

## 🔥 9. Heap Sort — O(n log n) In-Place Sorting

Heap sort uses the heap structure to sort an array in-place with O(1) extra space.

**Two phases:**

1. Build a max heap from the array — O(n)
2. Repeatedly extract the max and place it at the end — O(n log n)

```cpp
void heapSort(vector<int>& arr) {
    int n = arr.size();

    // Phase 1: Build max heap in-place — O(n)
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, i, n);
    }

    // Phase 2: Extract elements one by one — O(n log n)
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);  // move current max to end
        heapifyDown(arr, 0, i);  // re-heapify the reduced heap
    }
}

void heapifyDown(vector<int>& arr, int i, int n) {
    while (true) {
        int largest = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;
        if (left  < n && arr[left]  > arr[largest]) largest = left;
        if (right < n && arr[right] > arr[largest]) largest = right;
        if (largest == i) break;
        swap(arr[i], arr[largest]);
        i = largest;
    }
}
```

Trace on [4, 10, 3, 5, 1]:

```text
After Build Heap:   [10, 5, 3, 4, 1]
Extract 10 → end:   [5, 4, 3, 1, | 10]
Extract 5  → end:   [4, 1, 3, | 5, 10]
Extract 4  → end:   [3, 1, | 4, 5, 10]
Extract 3  → end:   [1, | 3, 4, 5, 10]
Done:               [1, 3, 4, 5, 10]  ✅
```

**Properties of Heap Sort:**

| Property | Value |
|---|---|
| Time (best) | O(n log n) |
| Time (average) | O(n log n) |
| Time (worst) | O(n log n) |
| Space | O(1) — in-place |
| Stable | ❌ Not stable |
| Cache performance | ❌ Poor (non-sequential access) |

> 🤔 Heap sort is theoretically optimal (O(n log n), O(1) space) but in practice slower than quicksort due to poor cache locality — the heap jumps around in memory unpredictably.

> 📁 Runnable file: `DSA Patterns/Heap/Theory/05_Heap_Sort.cpp`

## 💎 10. Indexed Priority Queue — Decrease Key Support

Standard STL priority\_queue has no way to update a key once inserted. An Indexed Priority Queue (IPQ) maps each element to its position in the heap, enabling O(log n) arbitrary updates.

```cpp
struct IndexedMinHeap {
    int n;
    vector<int> heap;   // heap[i] = element index
    vector<int> pos;    // pos[i] = position of element i in heap
    vector<int> val;    // val[i] = value of element i

    IndexedMinHeap(int n) : n(n), heap(n), pos(n), val(n) {
        iota(heap.begin(), heap.end(), 0);
        iota(pos.begin(), pos.end(), 0);
        fill(val.begin(), val.end(), INT_MAX);
    }

    void swap_nodes(int i, int j) {
        swap(heap[i], heap[j]);
        pos[heap[i]] = i;
        pos[heap[j]] = j;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (val[heap[parent]] > val[heap[i]]) {
                swap_nodes(parent, i);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int left  = 2 * i + 1;
            int right = 2 * i + 2;
            if (left  < n && val[heap[left]]  < val[heap[smallest]]) smallest = left;
            if (right < n && val[heap[right]] < val[heap[smallest]]) smallest = right;
            if (smallest == i) break;
            swap_nodes(i, smallest);
            i = smallest;
        }
    }

    // Update value of element idx — O(log n)
    void decreaseKey(int idx, int newVal) {
        val[idx] = newVal;
        heapifyUp(pos[idx]);   // it might need to go up
        heapifyDown(pos[idx]); // or down (for general update)
    }

    int extractMin() {
        int minIdx = heap[0];
        swap_nodes(0, --n);
        heapifyDown(0);
        return minIdx;
    }

    bool empty() { return n == 0; }
};
```

> 🔑 This is what Dijkstra's algorithm truly needs for O((V + E) log V) performance. STL priority\_queue with lazy deletion is a common workaround but wastes memory.

> 📁 Runnable file: `DSA Patterns/Heap/Theory/06_Indexed_Priority_Queue.cpp`

## 🌀 11. The K-Way Merge — Classic Heap Pattern

Given k sorted arrays, merge them into one sorted array using a min heap.

```cpp
vector<int> kWayMerge(vector<vector<int>>& arrays) {
    // {value, array_index, element_index}
    priority_queue<tuple<int,int,int>,
                   vector<tuple<int,int,int>>,
                   greater<>> minPQ;

    // Push first element of each array
    for (int i = 0; i < (int)arrays.size(); i++) {
        if (!arrays[i].empty())
            minPQ.push({arrays[i][0], i, 0});
    }

    vector<int> result;
    while (!minPQ.empty()) {
        auto [val, arrIdx, elemIdx] = minPQ.top();
        minPQ.pop();
        result.push_back(val);

        // Push next element from the same array
        if (elemIdx + 1 < (int)arrays[arrIdx].size())
            minPQ.push({arrays[arrIdx][elemIdx + 1], arrIdx, elemIdx + 1});
    }
    return result;
}
```

**Time:** O(N log k) where N = total elements, k = number of arrays. Why log k? The heap size is at most k at any time (one element per array).

> 📁 Runnable file: `DSA Patterns/Heap/Theory/07_K_Way_Merge.cpp`

## 🧩 12. Classic Problems Solved by Heaps

| Problem | Heap Strategy |
|---|---|
| Kth largest element | Min heap of size K — push all, pop until size K |
| Kth smallest element | Max heap of size K — push all, pop when exceeds K |
| Merge K sorted lists | Min heap with (value, list\_idx, node\_ptr) |
| Top K frequent elements | Min heap of size K keyed by frequency |
| Median of data stream | Two heaps: max heap (lower half) + min heap (upper half) |
| Task scheduler | Max heap of frequencies |
| Dijkstra's shortest path | Min heap of (distance, node) |
| Prim's MST | Min heap of (edge weight, node) |
| Sliding window maximum | Monotonic deque (NOT heap — but related idea) |
| Sort nearly sorted array | Min heap of size K+1 |

## 🔴 13. Two-Heap Trick — Median of Data Stream

This is one of the most elegant heap applications. Maintain the median dynamically.

**Idea:** Split data into two halves:

- Lower half → Max Heap (gives max of lower half instantly)
- Upper half → Min Heap (gives min of upper half instantly)
- Median = top of max heap (if odd total) or average of both tops (if even)

```cpp
struct MedianFinder {
    priority_queue<int> lower;                          // max heap
    priority_queue<int, vector<int>, greater<int>> upper; // min heap

    void addNum(int num) {
        // Always push to lower first
        lower.push(num);

        // Balance: ensure lower.top() <= upper.top()
        if (!upper.empty() && lower.top() > upper.top()) {
            upper.push(lower.top());
            lower.pop();
        }

        // Balance sizes: lower can have at most 1 more than upper
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        }
        if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

    double findMedian() {
        if (lower.size() > upper.size())
            return lower.top();
        return (lower.top() + upper.top()) / 2.0;
    }
};
```

**Invariants maintained:**

- lower.size() == upper.size() OR lower.size() == upper.size() + 1
- Every element in lower ≤ every element in upper

> 📁 Runnable file: `DSA Patterns/Heap/Theory/08_Median_of_Stream.cpp`

### 🎤 Interview Q&A

**❓ Explain the median of a data stream.**

Keep the smaller half in a max-heap and the larger half in a min-heap, with sizes that differ by at most one. A new number goes to the max-heap, its maximum is moved to the min-heap, and if that heap becomes larger, its minimum moves back. The order between the halves is kept automatically. The median is the top of the larger heap, or the mean of both tops. Insertion is O(log N), reading is O(1). For a sliding window, elements must also be removed, so I use lazy deletion with a hash map or two multisets.

## 🏅 14. Advanced Heap Variants — Theory

### 🔷 Binomial Heap

- A collection of binomial trees satisfying min-heap property
- Supports merge in O(log n) unlike binary heap's O(n)
- Each binomial tree Bₖ has 2ᵏ nodes

### 🔷 Fibonacci Heap

- Supports decrease-key in O(1) amortized (vs O(log n) in binary heap)
- This is why theoretical Dijkstra is O(E + V log V) — decrease-key is called E times
- In practice, rarely used due to high implementation complexity

### 🔷 Min-Max Heap

- Alternates between min levels and max levels
- Supports both getMin() and getMax() in O(1)
- extractMin() and extractMax() both in O(log n)

### 🔷 Leftist Heap / Skew Heap

- Pointer-based heap that supports merge in O(log n)
- Useful when you need to merge two priority queues frequently

| Heap Type | Insert | Extract Min | Decrease Key | Merge |
|---|---|---|---|---|
| Binary Heap | O(log n) | O(log n) | O(log n) | O(n) |
| Binomial Heap | O(log n) | O(log n) | O(log n) | O(log n) |
| Fibonacci Heap | O(1) amortized | O(log n) | O(1) amortized | O(1) |
| Leftist/Skew Heap | O(log n) | O(log n) | O(log n) | O(log n) |

## 🧠 15. Deep Intuition Questions

Q: Why is the height of a heap always O(log n)? Because it's a complete binary tree. A complete binary tree with n nodes has height ⌊log₂ n⌋. This bounded height is exactly why all heap operations are O(log n).

Q: Can a heap have duplicates? Yes. The heap property only requires parent ≥ child (max heap). Two equal elements are perfectly valid anywhere in the heap.

Q: Is there a unique heap for a given set of elements? No. Many different valid heap arrangements exist for the same set of elements. Even the same sequence of insertions can produce different heaps depending on the order.

Q: Why can't you search a heap efficiently? Because the heap property only constrains the parent-child axis. A node's siblings, cousins, and other relatives have NO ordering guarantee relative to each other. You must check all n nodes in the worst case.

Q: What's the difference between heap and priority queue? Heap is the data structure (implementation). Priority Queue is the abstract data type (the concept of always accessing the highest-priority element). A heap is the most common implementation of a priority queue. Others include sorted arrays, balanced BSTs, etc.

Q: Why does STL priority\_queue use greater<int> for min heap instead of less<int>? Because internally, STL uses make\_heap which builds a max heap. The comparator defines what "comes before" in the heap. Using greater<int> makes larger elements "come after" → smaller elements float to the top → min heap.

Q: Can you build a heap in O(n) but can't sort in O(n). Why? Building is O(n) because most nodes are near the bottom and do little work. Sorting requires every element to travel to the root — that's O(n log n) total work and is provably optimal for comparison-based sorting.

Q: What happens if you call heapifyDown on a leaf node? Nothing. The while loop checks left < n and right < n. Both children are out of bounds, so largest stays i, and the loop breaks immediately. Safe by design.

### 🎤 Interview Q&A

**❓ Heap or balanced search tree?**

Both insert and delete the minimum in O(log N). A heap finds the minimum in O(1), builds in O(N), and lies in one array, so it is fast in practice. A balanced tree, `std::set`, also supports search, deletion of any element, predecessor, successor and sorted iteration in O(log N), but uses more memory and has pointers everywhere. If only the extreme element is needed, use a heap. If arbitrary elements must be removed or both ends are needed, use a set or a heap with lazy deletion.

## ⚠️ 16. Critical Edge Cases and Pitfalls

🔴 Empty heap pop: Always check empty() before calling top() or pop(). Accessing heap[0] on an empty vector is undefined behavior.

🔴 Off-by-one in Floyd's build: Last internal node is at index n/2 - 1 (0-based). Starting at n/2 misses one node; starting at n-1 wastes time on leaves but is still correct (just slower).

🔴 Wrong comparator for min heap with custom struct: When using STL with a custom comparator, remember the comparator semantics are inverted — return a > b gives min heap (because the element that "loses" the comparison goes to the top).

🔴 Heap of pairs — tie-breaking: pair<int,int> in a max heap breaks ties by the second element. If you want to ignore the second element, use a custom comparator.

🔴 Modifying elements already in STL priority\_queue: You cannot update an element inside std::priority\_queue. You must use lazy deletion (push a new entry and mark the old one invalid) or implement an indexed heap.

🔴 Heap size in 4n vs 2n for segment tree: Unrelated, but a common confusion — segment trees need 4n, heaps only need n (just the array itself).

🔴 Integer overflow in median: When finding the average of two tops, cast to double before dividing: (1.0 \* lower.top() + upper.top()) / 2.0.

## 🏁 Summary — The Core Mental Model

A heap is a lazy sorter — it doesn't sort everything, it just guarantees the most important element is always at the front, and maintains that guarantee efficiently.

**The three things to nail every time:**

- Heapify Up — after insertion, restore heap from bottom up
- Heapify Down — after deletion, restore heap from top down
- Index math — parent = (i-1)/2, left = 2i+1, right = 2i+2 (0-based)

**The power hierarchy:**

- Array peek → O(1) — the whole point
- Binary heap push/pop → O(log n) — bread and butter
- Floyd's build → O(n) — smarter than n insertions
- Indexed heap with decrease-key → O(log n) — needed for Dijkstra/Prim
- Fibonacci heap decrease-key → O(1) amortized — theoretical optimum

Everything in heap theory — the complete binary tree requirement, the array representation, Floyd's O(n) build, the two-heap median trick — is a consequence of one single fact: the heap property is weaker than full sorting, and that weakness is exactly what makes it faster.

## ⚡ Cheat Sheet

| Operation | Binary heap |
|---|---|
| Top | O(1) |
| Push, pop | O(log N) |
| Build from an array | O(N) |
| Search a value | O(N) |
| Decrease key | O(log N) with a position index |
| Merge two heaps | O(N), leftist O(log N) |

> 🔑 K largest → **min**-heap of size K. K smallest → **max**-heap of size K. Parent (i−1)/2, children 2i+1 and 2i+2.
