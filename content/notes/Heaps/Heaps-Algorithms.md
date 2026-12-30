# 📘 Heaps — Algorithms and Programs

> 🎯 After these notes you can code 13 heap techniques, from heapify to mergeable heaps, streaming medians, Dijkstra and Huffman coding.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Basics: 1-3"] --> B["Heap sort, K-way merge, top K: 4-6"]
  B --> C["Lazy deletion, median: 7-8"]
  C --> D["Mergeable heaps: 9-11"]
  B --> E["Dijkstra, Prim, Huffman: 12-13"]
```

## BASICS

### 1. 🔺 Binary Heap (Max/Min)

**Category:** Basics | Type: Data Structure

**Theory:** A complete binary tree satisfying the heap property:

- Max-Heap: Every parent ≥ its children → root is always the maximum
- Min-Heap: Every parent ≤ its children → root is always the minimum

Stored as a flat array — no pointers needed. For node at index i:

- Parent: (i-1)/2
- Left child: 2\*i+1
- Right child: 2\*i+2

**Key Insight:** The tree is always complete (filled level by level, left to right) → height is always O(log n) → insert and extract are always O(log n).

```cpp
// Max-heap array representation
//        10
//       /  \
//      7    5
//     / \
//    3   2
// arr = [10, 7, 5, 3, 2]

// Parent of index i
int parent = (i - 1) / 2;
// Children of index i
int left = 2*i + 1, right = 2*i + 2;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/01_binary_heap_max_min.cpp`

```cpp file="Heap/Exercises/01_binary_heap_max_min.cpp"
```

### 2. 🏗️ Heapify

**Category:** Basics | Type: Algorithm

**Theory:** Two flavors:

- Heapify-Up (Sift-Up): After inserting at the end, bubble the element upward by swapping with parent until heap property is restored. O(log n).
- Heapify-Down (Sift-Down): After removing root (replace with last element), push it downward by swapping with the larger child until restored. O(log n).
- Build-Heap: Apply heapify-down on all non-leaf nodes from bottom up → O(n) total (not O(n log n) — most nodes are near leaves and travel short distances).

**Key Insight:** Build-Heap is O(n) because the sum Σ(height × nodes at that height) converges to O(n).

```cpp
// Sift-Down (for max-heap)
void siftDown(vector<int>& h, int i, int n) {
    while (2*i+1 < n) {
        int largest = i, l = 2*i+1, r = 2*i+2;
        if (l < n && h[l] > h[largest]) largest = l;
        if (r < n && h[r] > h[largest]) largest = r;
        if (largest == i) break;
        swap(h[i], h[largest]); i = largest;
    }
}
// Build-Heap O(n)
for (int i = n/2 - 1; i >= 0; i--) siftDown(h, i, n);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/02_heapify_build_heap_linear.cpp`

```cpp file="Heap/Exercises/02_heapify_build_heap_linear.cpp"
```

### 3. 🎯 Priority Queue

**Category:** Basics | Type: Interface

**Theory:** An abstract interface (not a concrete structure) that always provides access to the highest-priority element. Internally backed by a binary heap in most implementations. Supports:

- push: insert with priority → O(log n)
- top: view max/min → O(1)
- pop: remove max/min → O(log n)

**Key Insight:** PQ is the interface, heap is the implementation. C++ std::priority\_queue is a max-heap by default. PQ is the go-to for any "always process the best available" problem.

```cpp
// Max-heap (default)
priority_queue<int> pq;

// Min-heap
priority_queue<int, vector<int>, greater<int>> minpq;

// Custom struct ordering
auto cmp = [](pair<int,int> a, pair<int,int> b){ return a.first > b.first; };
priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp);

pq.push(5); pq.top(); pq.pop();
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/03_priority_queue_stl_interface.cpp`

```cpp file="Heap/Exercises/03_priority_queue_stl_interface.cpp"
```

## CLASSIC ALGORITHMS

### 4. 🔃 Heapsort

**Category:** Classic Algorithms | Type: Sorting

**Theory:** Two-phase sort using heap:

1. Build-Heap from array → O(n)
2. Repeatedly extract max and place at end → O(n log n)

**Result:** sorted array in-place. Unlike merge sort, no extra space needed. Unlike quicksort, worst case is always O(n log n).

**Key Insight:** After building max-heap, swap root (max) with last element, shrink heap size by 1, sift-down the new root. Repeat n-1 times → array sorted ascending.

```cpp
void heapSort(vector<int>& arr) {
    int n = arr.size();
    // Build max-heap
    for (int i = n/2-1; i >= 0; i--) siftDown(arr, i, n);
    // Extract elements one by one
    for (int i = n-1; i > 0; i--) {
        swap(arr[0], arr[i]);   // move max to end
        siftDown(arr, 0, i);    // restore heap on reduced array
    }
}
```

> ⚠️ Poor cache performance vs quicksort → rarely used in practice, but great theoretically

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/04_heapsort_inplace.cpp`

```cpp file="Heap/Exercises/04_heapsort_inplace.cpp"
```

#### 🎤 Interview Q&A

**❓ Heap sort is in place and O(N log N) in the worst case. Why is it not the default sort?**

It has poor cache behaviour: sifting down jumps from i to 2i + 1, so for large arrays nearly every step touches a new cache line. It also moves a small element from the end to the root and all the way down again, which costs about 2·log N comparisons. Quick sort scans memory in order and is usually two to three times faster. Heap sort is also not stable. Its strength is the guarantee, and that is why intro sort uses it as a fallback when quick sort goes too deep.

### 5. 🔀 K-way Merge

**Category:** Classic Algorithms | Type: Multi-way Merge

**Theory:** Merge K sorted arrays/lists into one sorted output. Use a min-heap of size K — initially insert the first element from each array. Repeatedly extract the minimum, output it, and insert the next element from that same array.

**Key Insight:** The heap always holds exactly one "candidate" from each array — the smallest unprocessed element. Extracting min and replenishing from the same source maintains sorted output. Total: O(N log K) where N = total elements.

```cpp
// {value, array_index, element_index} priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
greater<>> pq;
for (int i = 0; i < k; i++)
    if (!arrays[i].empty()) pq.push({arrays[i][0], i, 0});

vector<int> result;
while (!pq.empty()) {
    auto [val, arr, idx] = pq.top(); pq.pop();
    result.push_back(val);
    if (idx+1 < arrays[arr].size())
        pq.push({arrays[arr][idx+1], arr, idx+1});
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/05_k_way_merge_sorted_streams.cpp`

```cpp file="Heap/Exercises/05_k_way_merge_sorted_streams.cpp"
```

### 6. 🏆 Top K Elements

**Category:** Classic Algorithms | Type: Optimization

**Theory:** Find the K largest (or smallest) elements from a stream or array. Use a min-heap of size K for top-K largest. For each new element: if heap size < K → push. Else if element > heap top → pop and push. Final heap contains the K largest.

**Key Insight:** Min-heap of size K acts as a "bouncer" — the top is the smallest of the K largest seen so far. Any element smaller than it can never make the top-K cut.

```cpp
// Top K largest elements
priority_queue<int, vector<int>, greater<int>> minHeap; // size-K min-heap
for (int x : arr) {
    minHeap.push(x);
    if (minHeap.size() > k) minHeap.pop(); // evict smallest
}
// minHeap now contains K largest elements
// minHeap.top() = K-th largest
```

> 💡 For K-th largest in stream: same logic, just return minHeap.top() after processing all

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/06_top_k_elements.cpp`

```cpp file="Heap/Exercises/06_top_k_elements.cpp"
```

## ADVANCED CP

### 7. 🗑️ Lazy Deletion

**Category:** Advanced CP | Type: CP Technique

**Theory:** C++ priority\_queue has no decrease-key or delete operation. Workaround: instead of deleting, mark elements as invalid in a separate set/map. When you pop, check if the element is marked invalid — if yes, discard and pop again. Only process valid elements.

**Key Insight:** You never actually delete from the heap — you just ignore stale entries when they surface. The heap may have "ghost" entries but they get lazily cleaned up during pops.

```cpp
priority_queue<pair<int,int>> pq; // {priority, id}
unordered_set<int> deleted;       // ids marked for deletion

void lazyDelete(int id) { deleted.insert(id); }

pair<int,int> top() {
    while (deleted.count(pq.top().second))
        pq.pop(); // skip deleted
    return pq.top();
}
// Use in Dijkstra: instead of decrease-key, just push new pair
// Old pair becomes stale and gets lazily skipped
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/07_lazy_deletion_priority_queue.cpp`

```cpp file="Heap/Exercises/07_lazy_deletion_priority_queue.cpp"
```

#### 🎤 Interview Q&A

**❓ How does lazy deletion work and what does it cost?**

A binary heap cannot find an arbitrary element quickly. So a deletion is only noted, for example in a hash map of counts or a second heap. Before reading the top, we pop as long as the top element is marked as deleted. Each element is really removed at most once, so the amortised cost stays O(log N). The heap can contain many dead elements, so memory grows with the number of insertions. Dijkstra uses the same idea: an entry with a distance larger than the stored one is skipped.

### 8. 📊 Median in a Stream

**Category:** Advanced CP | Type: Two-Heap Logic

**Theory:** Maintain the running median as elements arrive. Use two heaps:

- Max-heap (left half): stores the smaller half of elements
- Min-heap (right half): stores the larger half

Keep them balanced (size difference ≤ 1). Median = top of larger heap (odd count) or average of both tops (even count).

**Key Insight:** The two heaps form a "partition" at the median. Left max-heap top ≤ right min-heap top always. Balancing after each insert keeps the split at the median.

```cpp
priority_queue<int> maxH;                              // left half
priority_queue<int,vector<int>,greater<int>> minH;     // right half

void insert(int x) {
    maxH.push(x);
    minH.push(maxH.top()); maxH.pop(); // balance: push max of left to right
    if (minH.size() > maxH.size())     // keep left >= right in size
        { maxH.push(minH.top()); minH.pop(); }
}
double getMedian() {
    return maxH.size() > minH.size() ? maxH.top()
           : (maxH.top() + minH.top()) / 2.0;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/08_median_in_stream_two_heaps.cpp`

```cpp file="Heap/Exercises/08_median_in_stream_two_heaps.cpp"
```

### 9. 🌿 Binomial Heap

**Category:** Advanced CP | Type: Mergeable Heap

**Theory:** A collection of binomial trees B₀, B₁, B₂... where Bₖ has 2^k nodes. Like binary number representation — a heap with n elements contains binomial trees corresponding to the set bits of n. Supports O(log n) merge of two heaps (vs O(n) for binary heap merge).

**Key Insight:** Merging two binomial heaps = adding two binary numbers. Same digit (same-order trees) → merge them (carry). This gives O(log n) merge. All operations O(log n). Used as the theoretical foundation for Fibonacci heaps.

```text
Binomial tree Bₖ:
B₀ = single node
Bₖ = two copies of Bₖ₋₁, one attached as leftmost child of the other's root

n=7 (binary 111) → B₀ + B₁ + B₂ (1 + 2 + 4 nodes)
```

📚 Rarely implemented in CP — but important conceptually as precursor to Fibonacci heap

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/09_binomial_heap.cpp`

```cpp file="Heap/Exercises/09_binomial_heap.cpp"
```

#### 🎤 Interview Q&A

**❓ Why can a binomial heap be merged in O(log N)?**

It is a list of binomial trees, at most one for each order k, where a tree of order k has 2^k nodes. So N elements correspond to the binary representation of N, with at most log N trees. Merging two heaps is like adding two binary numbers: two trees of the same order are linked into one tree of the next order, with the smaller root on top, which is a carry. Insertion is a merge with one element, amortised O(1). Extracting the minimum removes a root and merges its children back.

### 10. 🌀 Fibonacci Heap

**Category:** Advanced CP | Type: Mergeable Heap

**Theory:** An advanced heap structure with amortized O(1) for insert, decrease-key, and merge. Extract-min is O(log n) amortized. This makes Dijkstra run in O(E + V log V) (vs O(E log V) with binary heap).

**Key Insight:** Uses a lazy approach — don't restructure immediately on insert/decrease-key. Only consolidate (merge trees of same degree) during extract-min. A "mark" system limits how much restructuring happens.

```text
Operations (amortized):
- insert:       O(1)  ← just add to root list
- decrease-key: O(1)  ← cut and add to root list, cascade if needed
- merge:        O(1)  ← concatenate root lists
- extract-min:  O(log n) ← consolidate phase
```

> ⚠️ High constant factor → rarely beats binary heap in practice. Used in theoretical algorithms (Dijkstra, Prim's optimal complexity proofs)

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/10_fibonacci_heap.cpp`

```cpp file="Heap/Exercises/10_fibonacci_heap.cpp"
```

### 11. 🌲 Leftist / Skew Heap

**Category:** Advanced CP | Type: Mergeable Heap

**Theory:** Tree-based heaps optimized for fast merging:

- Leftist Heap: Maintains "null path length" (npl) — right spine is always shortest path to null. Merge always goes along the right spine → O(log n) merge. After merging right children, swap if npl condition violated.
- Skew Heap: Simpler variant — always swap left and right children after merging right child (no npl tracking). Amortized O(log n) merge with much simpler code.

**Key Insight:** Both heaps are designed so merge is the primitive — insert = merge with single-node heap, delete-min = merge two children of root.

```cpp
// Skew Heap merge (recursive, elegant)
Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->val > b->val) swap(a, b);   // min-heap: smaller root on top
    a->right = merge(a->right, b);
    swap(a->left, a->right);            // always swap (skew property)
    return a;
}
// insert x: merge(heap, new Node(x))
// delete-min: merge(root->left, root->right)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/11_leftist_skew_heap.cpp`

```cpp file="Heap/Exercises/11_leftist_skew_heap.cpp"
```

## GRAPH / GREEDY

### 12. 🗺️ Dijkstra's / Prim's

**Category:** Graph/Greedy | Type: Graph Algorithm

**Theory:** Both use a min-heap to always greedily pick the cheapest next option:

- Dijkstra's: Shortest path from source. Heap stores {dist, node}. Extract min → relax neighbors → push updated distances.
- Prim's: Minimum Spanning Tree. Heap stores {edge\_weight, node}. Extract min → add node to MST → push its unvisited neighbors.

**Key Insight:** The heap ensures you always process the globally cheapest option next — the greedy choice is safe because shorter paths can't appear later (non-negative weights for Dijkstra).

```cpp
// Dijkstra
vector<int> dist(n, INT_MAX);
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
dist[src] = 0; pq.push({0, src});
while (!pq.empty()) {
    auto [d, v] = pq.top(); pq.pop();
    if (d > dist[v]) continue;         // lazy deletion of stale entries
    for (auto [u, w] : adj[v])
        if (dist[v]+w < dist[u])
            { dist[u]=dist[v]+w; pq.push({dist[u], u}); }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/12_dijkstra_prim_heap.cpp`

```cpp file="Heap/Exercises/12_dijkstra_prim_heap.cpp"
```

#### 🎤 Interview Q&A

**❓ Why does Dijkstra with a binary heap not need decrease-key?**

When a shorter distance to v is found, I push a new pair (distance, v) and leave the old one in the heap. The new one is popped first, and when the old pair appears later, its distance is larger than dist[v], so it is skipped. The heap holds at most E entries, and log E is at most 2·log V, so the complexity is still O(E log V). A Fibonacci heap gives O(E + V log V) in theory, but its constant is large, so it is rarely faster in practice.

### 13. 🌳 Huffman Coding

**Category:** Graph/Greedy | Type: Greedy

**Theory:** Build an optimal prefix-free binary code for data compression. Greedy algorithm using a min-heap: repeatedly merge the two lowest-frequency symbols into a new internal node with combined frequency. The resulting tree gives shorter codes to more frequent symbols.

**Key Insight:** Optimal substructure — the two least frequent symbols should be deepest in the tree (longest codes). Greedy merging of smallest two is provably optimal (exchange argument). Final tree = code book: left edge = 0, right edge = 1.

```cpp
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
for (int i = 0; i < n; i++) pq.push({freq[i], i});

while (pq.size() > 1) {
    auto [f1, l] = pq.top(); pq.pop();
    auto [f2, r] = pq.top(); pq.pop();
    int newNode = ++nodeCount;
    left[newNode]=l; right[newNode]=r;
    pq.push({f1+f2, newNode}); // merged node
}
// root = pq.top().second → traverse to get codes
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Heap/Exercises/13_huffman_coding.cpp`

```cpp file="Heap/Exercises/13_huffman_coding.cpp"
```

## ⚡ Cheat Sheet — Quick Reference Summary

| # | Algorithm | Time Complexity | Use When |
|---|---|---|---|
| 1 | Binary Heap | O(log n) push/pop, O(1) top | Core heap structure |
| 2 | Heapify | O(n) build, O(log n) sift | Build heap from array |
| 3 | Priority Queue | O(log n) push/pop | Always-need-best problems |
| 4 | Heapsort | O(n log n), O(1) space | In-place guaranteed sort |
| 5 | K-way Merge | O(N log K) | Merge K sorted lists |
| 6 | Top K Elements | O(N log K) | K largest/smallest |
| 7 | Lazy Deletion | O(log n) amortized | Delete from PQ workaround |
| 8 | Median in Stream | O(log n) insert, O(1) median | Running median |
| 9 | Binomial Heap | O(log n) merge | Theoretical mergeable heap |
| 10 | Fibonacci Heap | O(1) amortized insert/decrease | Optimal Dijkstra theory |
| 11 | Leftist/Skew Heap | O(log n) merge | Fast practical merging |
| 12 | Dijkstra's/Prim's | O(E log V) | Shortest path / MST |
| 13 | Huffman Coding | O(n log n) | Optimal compression codes |

