# 📘 Fenwick Tree & Segment Tree — Complete Theory

> 🎯 After these notes you can explain both structures from their invariants, code them without notes, add lazy propagation, and choose between them.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Range query + update"] --> B["Fenwick: prefix sums"]
  A --> C["Segment tree: any merge"]
  B --> D["Range update, 2D, k-th"]
  C --> E["Lazy propagation"]
  C --> F["Custom nodes"]
  C --> G["Iterative, persistent"]
```

## 🧠 1. What IS a Fenwick Tree, Really?

A Fenwick Tree (also called Binary Indexed Tree / BIT) is a data structure that efficiently answers prefix sum queries and supports point updates — both in O(log n).

**The single most important idea:** every index in a Fenwick Tree is responsible for storing the sum of a specific range of elements, determined by the lowest set bit of that index.

This is why it's called a Binary Indexed Tree — the structure is entirely driven by binary representation of indices.

> 💡 It was invented by Peter Fenwick in 1994 to solve the problem of maintaining cumulative frequency tables efficiently.

## 🔢 2. The Core Insight — Lowest Set Bit (LSB)

The magic of Fenwick Tree lies in one operation:

lowbit(i) = i & (-i)

This extracts the lowest set bit of i.

```text
i = 6  → binary: 0110 → -i in two's complement: 1010 → i & (-i) = 0010 = 2
i = 4  → binary: 0100 → -i: 1100 → i & (-i) = 0100 = 4
i = 7  → binary: 0111 → -i: 1001 → i & (-i) = 0001 = 1
i = 8  → binary: 1000 → -i: 1000 → i & (-i) = 1000 = 8
```

What does lowbit(i) tell us?

- bit[i] stores the sum of exactly lowbit(i) elements ending at index i
- For example, bit[6] stores sum of 2 elements: arr[5] + arr[6] (1-indexed) or arr[4] + arr[5] (0-indexed)

## 🏗️ 3. Internal Structure — What Each Cell Stores

Using 0-based indexing (we shift internally to 1-based for the BIT, which is standard):

```text
Index (1-based):  1    2    3    4    5    6    7    8
Binary:        0001 0010 0011 0100 0101 0110 0111 1000
lowbit:           1    2    1    4    1    2    1    8
Range stored:  [1,1][1,2][3,3][1,4][5,5][5,6][7,7][1,8]
```

Visually, BIT is like a compressed segment tree that only stores ranges whose lengths are powers of 2.

### 🎤 Interview Q&A

**❓ What does each cell of a Fenwick tree store?**

bit[i] stores the sum of the last lowbit(i) elements that end at i, so of the range (i − lowbit(i), i]. Cell 12 = 1100 has lowbit 4 and covers 9 to 12. A prefix query removes the lowest set bit again and again: 13 = 1101 gives cells 13, 12 and 8, which cover (12, 13], (8, 12] and (0, 8]. An update moves in the other direction, adding the lowest set bit, and visits exactly the cells that contain the position. Both visit at most log₂ N cells.

## 📦 4. The Two Core Operations

### 🔵 Update — Point Update at index i

To update index i, you need to update all BIT cells that are responsible for covering index i. You do this by adding lowbit(i) repeatedly.

```cpp
// arr is 0-indexed externally, BIT is 1-indexed internally
void update(vector<int>& bit, int n, int i, int delta) {
    i++;  // shift to 1-based
    while (i <= n) {
        bit[i] += delta;
        i += i & (-i);  // move to next responsible cell
    }
}
```

Why i += i & (-i)? Adding the lowest set bit moves you to the next ancestor in the BIT hierarchy. Every cell that covers your position gets updated.

Example — updating index 2 (0-based), n=8:

```text
i becomes 3 (1-based)
3 → 3 + (3&-3) = 3 + 1 = 4
4 → 4 + (4&-4) = 4 + 4 = 8
8 → 8 + (8&-8) = 8 + 8 = 16 > 8, stop
Cells updated: bit[3], bit[4], bit[8]  ✅
```

### 🔵 Query — Prefix Sum from index 0 to i

To query prefix sum [0, i], you collect contributions by subtracting lowbit(i) repeatedly.

```cpp
int query(vector<int>& bit, int i) {
    i++;  // shift to 1-based
    int sum = 0;
    while (i > 0) {
        sum += bit[i];
        i -= i & (-i);  // move to parent
    }
    return sum;
}
```

Why i -= i & (-i)? Subtracting the lowest set bit strips off the responsibility of the current cell and jumps to the previous disjoint range.

Example — querying prefix sum [0, 5] (0-based), which is [1, 6] (1-based):

```text
i = 6 → sum += bit[6], 6 - 2 = 4
i = 4 → sum += bit[4], 4 - 4 = 0
i = 0 → stop
Result = bit[6] + bit[4] = sum[5,6] + sum[1,4] = sum[1,6] ✅
```

### 🔵 Range Query [l, r]

```cpp
int rangeQuery(vector<int>& bit, int l, int r) {
    int result = query(bit, r);
    if (l > 0) result -= query(bit, l - 1);
    return result;
}
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/01_Fenwick_Core_Operations.cpp`

## ⚙️ 5. Building a Fenwick Tree — O(n) Construction

**Naive approach:** Call update() n times → O(n log n)

**Optimized O(n) build:**

```cpp
vector<int> build(vector<int>& arr) {
    int n = arr.size();
    vector<int> bit(n + 1, 0);

    // Copy arr into bit (1-indexed)
    for (int i = 0; i < n; i++)
        bit[i + 1] = arr[i];

    // Propagate sums upward
    for (int i = 1; i <= n; i++) {
        int j = i + (i & (-i));  // parent in BIT
        if (j <= n)
            bit[j] += bit[i];
    }
    return bit;
}
```

Why is this O(n)? Each element is processed exactly once, and each element contributes to at most O(log n) parents — but the total work across ALL elements is still O(n) amortized because it mirrors the tree structure exactly.

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/02_Fenwick_Linear_Build.cpp`

## 🧮 6. Time and Space Complexity

| Operation | Time | Space |
|---|---|---|
| Build | O(n) optimized / O(n log n) naive | O(n) |
| Point Update | O(log n) | O(1) extra |
| Prefix Query | O(log n) | O(1) extra |
| Range Query | O(log n) | O(1) extra |
| Point Query | O(log n) | O(1) extra |

> 🚀 For n = 10^6, log n ≈ 20 steps. For n = 10^9, you'd need a different structure (coordinate compression first).

## 🎯 7. Full Working Template — Fenwick Tree Class

```cpp
struct FenwickTree {
    int n;
    vector<int> bit;

    FenwickTree(int n) : n(n), bit(n + 1, 0) {}

    FenwickTree(vector<int>& arr) : n(arr.size()), bit(arr.size() + 1, 0) {
        for (int i = 0; i < n; i++) bit[i + 1] = arr[i];
        for (int i = 1; i <= n; i++) {
            int j = i + (i & (-i));
            if (j <= n) bit[j] += bit[i];
        }
    }

    // Add delta to index i (0-based)
    void update(int i, int delta) {
        for (i++; i <= n; i += i & (-i))
            bit[i] += delta;
    }

    // Prefix sum [0, i] (0-based)
    int query(int i) {
        int sum = 0;
        for (i++; i > 0; i -= i & (-i))
            sum += bit[i];
        return sum;
    }

    // Range sum [l, r] (0-based)
    int query(int l, int r) {
        return query(r) - (l > 0 ? query(l - 1) : 0);
    }

    // Point value at index i (0-based)
    int pointQuery(int i) {
        return query(i, i);
    }
};
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/03_Fenwick_Template.cpp`

## 🔥 8. Advanced — Fenwick Tree for Range Update + Point Query

The standard BIT does point update + range query. With a difference array trick, you can flip it to support range update + point query.

**Idea:** Store a difference array D where D[i] = arr[i] - arr[i-1]. Then:

- Range update [l, r] by val → D[l] += val, D[r+1] -= val
- Point query at i → prefix sum of D[0..i]

```cpp
struct FenwickRangeUpdate {
    int n;
    vector<long long> bit;

    FenwickRangeUpdate(int n) : n(n), bit(n + 2, 0) {}

    void update(int i, long long delta) {
        for (i++; i <= n; i += i & (-i))
            bit[i] += delta;
    }

    // Range update: add val to all elements in [l, r] (0-based)
    void rangeUpdate(int l, int r, long long val) {
        update(l, val);
        if (r + 1 < n) update(r + 1, -val);
    }

    // Point query: value at index i after all updates (0-based)
    long long pointQuery(int i) {
        long long sum = 0;
        for (i++; i > 0; i -= i & (-i))
            sum += bit[i];
        return sum;
    }
};
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/04_Fenwick_Range_Update_Point_Query.cpp`

## 💎 9. Advanced — Fenwick Tree for Range Update + Range Query

This requires two BITs simultaneously. The math behind it:

Prefix sum [0, i] with range updates = B1[i] \* i - B2[i] where B1 and B2 are two difference-based BITs.

```cpp
struct FenwickRangeRange {
    int n;
    vector<long long> bit1, bit2;

    FenwickRangeRange(int n) : n(n), bit1(n + 2, 0), bit2(n + 2, 0) {}

    void add(vector<long long>& bit, int i, long long v) {
        for (i++; i <= n; i += i & (-i)) bit[i] += v;
    }

    long long sum(vector<long long>& bit, int i) {
        long long s = 0;
        for (i++; i > 0; i -= i & (-i)) s += bit[i];
        return s;
    }

    // Range update: add val to [l, r] (0-based)
    void rangeUpdate(int l, int r, long long val) {
        add(bit1, l, val);
        add(bit1, r + 1, -val);
        add(bit2, l, val * (l - 1));
        add(bit2, r + 1, -val * r);
    }

    long long prefixSum(int i) {
        return sum(bit1, i) * i - sum(bit2, i);
    }

    // Range query [l, r] (0-based)
    long long rangeQuery(int l, int r) {
        return prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0);
    }
};
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/05_Fenwick_Range_Update_Range_Query.cpp`

## 🌀 10. 2D Fenwick Tree

Used for 2D prefix sums with point updates on a grid.

```cpp
struct FenwickTree2D {
    int n, m;
    vector<vector<int>> bit;

    FenwickTree2D(int n, int m) : n(n), m(m), bit(n + 1, vector<int>(m + 1, 0)) {}

    // Point update at (r, c) with delta (0-based)
    void update(int r, int c, int delta) {
        for (int i = r + 1; i <= n; i += i & (-i))
            for (int j = c + 1; j <= m; j += j & (-j))
                bit[i][j] += delta;
    }

    // Prefix sum [0,0] to [r, c] (0-based)
    int query(int r, int c) {
        int sum = 0;
        for (int i = r + 1; i > 0; i -= i & (-i))
            for (int j = c + 1; j > 0; j -= j & (-j))
                sum += bit[i][j];
        return sum;
    }

    // Rectangle sum [r1,c1] to [r2,c2] (0-based)
    int query(int r1, int c1, int r2, int c2) {
        int res = query(r2, c2);
        if (r1 > 0) res -= query(r1 - 1, c2);
        if (c1 > 0) res -= query(r2, c1 - 1);
        if (r1 > 0 && c1 > 0) res += query(r1 - 1, c1 - 1);
        return res;
    }
};
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/06_Fenwick_2D.cpp`

## 🔍 11. Finding Kth Element in Fenwick Tree — O(log n)

One of the most underrated techniques. Instead of binary searching over prefix queries, you can directly descend the BIT in O(log n).

```cpp
// Find smallest index where prefix sum >= k (0-based result)
int kthElement(vector<int>& bit, int n, int k) {
    int pos = 0;
    int logn = __lg(n);  // floor(log2(n))

    for (int pw = logn; pw >= 0; pw--) {
        int next = pos + (1 << pw);
        if (next <= n && bit[next] < k) {
            pos = next;
            k -= bit[next];
        }
    }
    return pos;  // 0-based index
}
```

**Why this works:** You're doing binary lifting on the BIT itself, exploiting the fact that BIT ranges are powers of 2.

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/07_Fenwick_Kth_Element.cpp`

## 🧩 12. Classic Problems Solved by Fenwick Tree

| Problem | How BIT Helps |
|---|---|
| Range sum queries with updates | Standard BIT |
| Count inversions in array | BIT on value domain |
| Kth smallest / order statistics | BIT + binary lifting |
| 2D rectangle sum queries | 2D BIT |
| Count elements smaller than x | Coordinate compress + BIT |
| Longest Increasing Subsequence O(n log n) | BIT on value → dp[i] = max dp[j] for j < arr[i] |

## ⚠️ 13. Critical Edge Cases and Pitfalls

🔴 Off-by-one: BIT is internally 1-indexed. Always do i++ before operating. Forgetting this is the #1 bug.

🔴 Integer overflow: If values are large, use long long for bit[].

🔴 Query on empty prefix: If l == 0, skip the subtraction of query(l-1) — query(-1) would be wrong.

🔴 Update vs Set: BIT supports adding delta, NOT directly setting a value. To set index i to value v: update(i, v - pointQuery(i)).

🔴 n must be known upfront: BIT size is fixed. For dynamic sizes, coordinate compress first.

## 📚 Segment Tree — Complete Theory Deep Dive

## 🧠 1. What IS a Segment Tree, Really?

A Segment Tree is a binary tree where each node stores information about a segment (range) of an array. The root stores info about the entire array, and each node's children split its range in half.

**The single most important idea:** every query and update decomposes into O(log n) non-overlapping segments that together exactly cover the required range.

> 💡 Unlike BIT, Segment Trees are more general — they work for range minimum, maximum, GCD, XOR, sum, or any operation that is associative. BIT is faster and simpler but limited to invertible operations.

## 🔢 2. The Structure — How Nodes Are Stored

For an array of size n, the segment tree has at most 4n nodes (safe upper bound). Stored in a flat array using 1-based indexing:

```text
Node index:     1
              /   \
             2     3
           /  \   /  \
          4   5  6    7
For node at index i:
  Left child:   2 * i
  Right child:  2 * i + 1
  Parent:       i / 2
```

Node i covers range [l, r]:

- Root (i=1): [0, n-1]
- Left child: [l, mid] where mid = (l+r)/2
- Right child: [mid+1, r]
- Leaf: [k, k] for some k

## 🏗️ 3. Building a Segment Tree — O(n)

```cpp
struct SegTree {
    int n;
    vector<int> tree;

    SegTree(int n) : n(n), tree(4 * n, 0) {}

    SegTree(vector<int>& arr) : n(arr.size()), tree(4 * arr.size(), 0) {
        build(arr, 1, 0, n - 1);
    }

    void build(vector<int>& arr, int node, int l, int r) {
        if (l == r) {
            tree[node] = arr[l];  // leaf node
            return;
        }
        int mid = l + (r - l) / 2;
        build(arr, 2 * node, l, mid);
        build(arr, 2 * node + 1, mid + 1, r);
        tree[node] = tree[2 * node] + tree[2 * node + 1];  // merge
    }
};
```

Why O(n)? There are exactly 2n - 1 nodes in a full binary tree for n leaves. Each node is visited once → O(n).

## 📦 4. The Two Core Operations

### 🔵 Point Update

```cpp
void update(int node, int l, int r, int idx, int val) {
    if (l == r) {
        tree[node] = val;  // set leaf
        return;
    }
    int mid = l + (r - l) / 2;
    if (idx <= mid)
        update(2 * node, l, mid, idx, val);
    else
        update(2 * node + 1, mid + 1, r, idx, val);
    tree[node] = tree[2 * node] + tree[2 * node + 1];  // re-merge on way up
}

// External call (0-based index):
// update(1, 0, n-1, idx, val);
```

**Path:** Update travels from root to leaf (depth = O(log n)), then updates all ancestors on the way back up. Total: O(log n) nodes touched.

### 🔵 Range Query

```cpp
int query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
        return 0;  // completely outside — return identity (0 for sum)

    if (ql <= l && r <= qr)
        return tree[node];  // completely inside — return node's value

    int mid = l + (r - l) / 2;
    int left  = query(2 * node, l, mid, ql, qr);
    int right = query(2 * node + 1, mid + 1, r, ql, qr);
    return left + right;  // merge results
}

// External call (0-based):
// query(1, 0, n-1, ql, qr);
```

**Three cases every query node checks:**

1. Completely outside [ql, qr] → return identity (0 for sum, INT\_MAX for min, etc.)
2. Completely inside [ql, qr] → return this node's precomputed value
3. Partially overlapping → recurse into both children, merge results

Why O(log n) nodes? At each level of the tree, at most 4 nodes are in the "partial overlap" state. All other nodes are either fully inside or fully outside. This gives O(4 log n) = O(log n) total nodes visited.

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/01_Fenwick_Core_Operations.cpp`

## 🎯 5. Full Working Template — Segment Tree

```cpp
struct SegTree {
    int n;
    vector<int> tree;

    SegTree(int n) : n(n), tree(4 * n, 0) {}

    SegTree(vector<int>& arr) : n(arr.size()), tree(4 * arr.size()) {
        build(arr, 1, 0, n - 1);
    }

    void build(vector<int>& arr, int node, int l, int r) {
        if (l == r) { tree[node] = arr[l]; return; }
        int mid = l + (r - l) / 2;
        build(arr, 2 * node, l, mid);
        build(arr, 2 * node + 1, mid + 1, r);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void update(int node, int l, int r, int idx, int val) {
        if (l == r) { tree[node] = val; return; }
        int mid = l + (r - l) / 2;
        if (idx <= mid) update(2 * node, l, mid, idx, val);
        else            update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    int query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return tree[node];
        int mid = l + (r - l) / 2;
        return query(2 * node, l, mid, ql, qr) +
               query(2 * node + 1, mid + 1, r, ql, qr);
    }

    // Public wrappers (0-based)
    void update(int idx, int val) { update(1, 0, n - 1, idx, val); }
    int  query(int l, int r)      { return query(1, 0, n - 1, l, r); }
};
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/08_Segment_Tree_Template.cpp`

## 🔥 6. Lazy Propagation — The Most Important Concept

Standard segment tree does point updates in O(log n). But what if you want to add 5 to all elements in [l, r]? Without lazy propagation, you'd update every element → O(n) in the worst case.

**Lazy Propagation:** Delay updates. Store pending updates in a lazy[] array. When you need a node, push the pending update down to children first.

**The three rules of lazy propagation:**

1. Apply: When visiting a node, apply its pending lazy value to tree[node] first
2. Push Down: Before going to children, push the lazy value to both children
3. Clear: After pushing down, reset lazy[node] = 0

```cpp
struct SegTreeLazy {
    int n;
    vector<long long> tree, lazy;

    SegTreeLazy(int n) : n(n), tree(4 * n, 0), lazy(4 * n, 0) {}

    SegTreeLazy(vector<int>& arr) : n(arr.size()), tree(4 * arr.size(), 0), lazy(4 * arr.size(), 0) {
        build(arr, 1, 0, n - 1);
    }

    void build(vector<int>& arr, int node, int l, int r) {
        if (l == r) { tree[node] = arr[l]; return; }
        int mid = l + (r - l) / 2;
        build(arr, 2 * node, l, mid);
        build(arr, 2 * node + 1, mid + 1, r);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void pushDown(int node, int l, int r) {
        if (lazy[node] == 0) return;  // nothing pending

        int mid = l + (r - l) / 2;

        // Apply to left child
        tree[2 * node]  += lazy[node] * (mid - l + 1);
        lazy[2 * node]  += lazy[node];

        // Apply to right child
        tree[2 * node + 1] += lazy[node] * (r - mid);
        lazy[2 * node + 1] += lazy[node];

        lazy[node] = 0;  // clear current node's lazy
    }

    // Range update: add val to all elements in [ql, qr] (0-based)
    void update(int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;  // out of range
        if (ql <= l && r <= qr) {
            // Fully inside — apply and mark lazy
            tree[node] += val * (r - l + 1);
            lazy[node] += val;
            return;
        }
        pushDown(node, l, r);  // push before going deeper
        int mid = l + (r - l) / 2;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    // Range query [ql, qr] (0-based)
    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return tree[node];
        pushDown(node, l, r);  // push before going deeper
        int mid = l + (r - l) / 2;
        return query(2 * node, l, mid, ql, qr) +
               query(2 * node + 1, mid + 1, r, ql, qr);
    }

    // Public wrappers (0-based)
    void update(int l, int r, long long val) { update(1, 0, n - 1, l, r, val); }
    long long query(int l, int r)            { return query(1, 0, n - 1, l, r); }
};
```

### 📊 Diagram

➕ What a range update does at each node:

```mermaid
flowchart TD
  A["visit node"] --> B{"range relation?"}
  B -->|"outside"| C["return"]
  B -->|"fully inside"| D["update value, store lazy tag, stop"]
  B -->|"partial"| E["push tag down, go to both children, recompute"]
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/09_Lazy_Propagation.cpp`

### 🎤 Interview Q&A

**❓ Explain lazy propagation and the most common mistake.**

A range update could touch N leaves. With lazy propagation we stop at nodes that lie completely inside the range: we correct their value at once and leave a tag that says "the children still have to receive this". When a later operation needs the children, the tag is pushed down first. So updates and queries stay O(log N). The common mistakes are forgetting to push before going down, forgetting to multiply an added value by the segment length for sums, and combining tags in the wrong order. For assign and add together, a new assignment clears the add tag.

## 🧠 7. The Lazy Propagation Mental Model

Think of it like a manager delegating work:

- Manager (parent node) gets a task (range update)
- If the task covers the entire department (full overlap), manager writes a sticky note (lazy[node]) and stores the total change himself
- When anyone needs info from below (query or further update), the manager first distributes the sticky note to the two sub-managers (push down) before answering

> 🔑 The key insight: tree[node] always reflects the TRUE current sum of its range, even with pending lazy. The lazy just means "all elements in my range have been updated by this amount, but I haven't told my children yet."

## 💎 8. Segment Tree for Different Operations

The merge function changes based on the operation — everything else stays identical:

```cpp
// Range Minimum Query (RMQ)
tree[node] = min(tree[2*node], tree[2*node+1]);
// Identity for "outside" case: INT_MAX

// Range Maximum Query
tree[node] = max(tree[2*node], tree[2*node+1]);
// Identity: INT_MIN or 0

// Range GCD
tree[node] = __gcd(tree[2*node], tree[2*node+1]);
// Identity: 0  (gcd(x, 0) = x)

// Range XOR
tree[node] = tree[2*node] ^ tree[2*node+1];
// Identity: 0

// Range Product
tree[node] = tree[2*node] * tree[2*node+1];
// Identity: 1
```

> ⚠️ The operation must be associative for segment tree to work correctly. It doesn't need to be commutative (so matrix multiplication works too!).

## 🌀 9. Segment Tree with Custom Node — For Complex Problems

Sometimes you need to store more than just a single value per node. Example: Count of zeros and ones, number of inversions in a segment, etc.

```cpp
// Example: Range sum + Range max in one tree
struct Node {
    long long sum;
    int maxVal;
};

Node merge(Node a, Node b) {
    return {a.sum + b.sum, max(a.maxVal, b.maxVal)};
}

struct SegTree {
    int n;
    vector<Node> tree;

    SegTree(int n) : n(n), tree(4 * n, {0, INT_MIN}) {}

    void build(vector<int>& arr, int node, int l, int r) {
        if (l == r) {
            tree[node] = {arr[l], arr[l]};
            return;
        }
        int mid = l + (r - l) / 2;
        build(arr, 2 * node, l, mid);
        build(arr, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    Node query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return {0, INT_MIN};
        if (ql <= l && r <= qr) return tree[node];
        int mid = l + (r - l) / 2;
        return merge(query(2 * node, l, mid, ql, qr),
                     query(2 * node + 1, mid + 1, r, ql, qr));
    }
};
```

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/10_Custom_Node_Max_Subarray.cpp`

### 🎤 Interview Q&A

**❓ What must be true for data stored in a segment tree node?**

There must be an associative merge: the node of a range can be computed from the nodes of its two halves. Commutativity is not needed, but then the order of left and right must be respected. Sum, minimum, GCD and matrix products work directly. For the maximum subarray I store sum, best prefix, best suffix and best. There must also be a neutral element for empty ranges. Median or number of distinct values cannot be merged from constant-size data, so they need other methods.

## 🔄 10. Iterative (Bottom-Up) Segment Tree — Fastest in Practice

The recursive version has function call overhead. The iterative version is faster by a constant factor and is simpler for point updates + range queries.

**Key idea:** Leaves are stored at indices [n, 2n-1] in the tree array. Internal nodes are at [1, n-1].

```cpp
struct SegTreeIterative {
    int n;
    vector<int> tree;

    SegTreeIterative(int n) : n(n), tree(2 * n, 0) {}

    SegTreeIterative(vector<int>& arr) : n(arr.size()), tree(2 * arr.size(), 0) {
        // Load leaves (0-based arr → tree[n..2n-1])
        for (int i = 0; i < n; i++)
            tree[n + i] = arr[i];
        // Build internal nodes bottom-up
        for (int i = n - 1; i >= 1; i--)
            tree[i] = tree[2 * i] + tree[2 * i + 1];
    }

    // Point update at index i (0-based)
    void update(int i, int val) {
        tree[i + n] = val;
        for (i = (i + n) >> 1; i >= 1; i >>= 1)
            tree[i] = tree[2 * i] + tree[2 * i + 1];
    }

    // Range query [l, r] (0-based, inclusive)
    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += tree[l++];
            if (r & 1) res += tree[--r];
        }
        return res;
    }
};
```

**Why the iterative query works:** You expand from both ends toward the root. Whenever a left pointer is a right child (odd index), it's not covered by its parent → take it and move right. Similarly for the right pointer.

> 📁 Runnable file: `DSA Patterns/FSTrees/Theory/11_Iterative_Segment_Tree.cpp`

## 🧩 11. Persistent Segment Tree — A Glimpse

A Persistent Segment Tree maintains all historical versions of the tree after each update. Instead of modifying nodes in-place, it creates new nodes along the update path and reuses unchanged nodes.

```text
Version 0: original tree
Version 1: after update at idx 3 → only O(log n) new nodes created
Version 2: after next update → O(log n) new nodes again
```

**Use case:** "What was the range sum at time T?" or "Kth smallest in subarray [l, r]".

**Space:** O(n + Q log n) where Q = number of updates.

This is an advanced topic, but the foundation is the standard recursive segment tree — every version shares most of its nodes with the previous version.

## 🏆 12. Fenwick Tree vs Segment Tree — The Real Comparison

| Feature | Fenwick Tree | Segment Tree |
|---|---|---|
| Code complexity | ✅ Simple (10 lines) | ❌ More complex |
| Speed | ✅ Faster (smaller constant) | ❌ Slightly slower |
| Memory | ✅ O(n) tight | ❌ O(4n) |
| Range update + Range query | ❌ Needs 2 BITs + math | ✅ Lazy propagation |
| Non-invertible operations (min, max, GCD) | ❌ Not possible | ✅ Yes |
| Custom node types | ❌ No | ✅ Yes |
| Persistent version | ❌ Very hard | ✅ Natural extension |
| 2D support | ✅ Clean 2D BIT | ❌ Messier 2D seg tree |
| Kth element queries | ✅ O(log n) binary lifting | ✅ O(log n) descent |

> 🎯 Rule of thumb: If the operation is invertible (sum, XOR) and you need speed → BIT. If you need range updates with non-invertible ops (min, max, GCD) or custom merge logic → Segment Tree.

### 🎤 Interview Q&A

**❓ When do you choose a Fenwick tree and when a segment tree?**

A Fenwick tree has about ten lines, uses N + 1 cells and has a small constant, so I take it for prefix sums, inversions and counting with point updates, and with two trees also for range add with range sum. It needs an operation with an inverse for general ranges. A segment tree needs up to 4N cells and more code, but handles minimum and maximum, assignments, custom merges and searching inside the tree. If the array never changes, neither is needed: prefix sums or a sparse table are faster.

## ⚠️ 13. Critical Edge Cases and Pitfalls

🔴 4n array size: Always allocate 4 \* n for the segment tree array. Allocating 2 \* n causes out-of-bounds writes on non-power-of-2 sizes.

🔴 Identity element matters: For min queries, the identity for "out of range" must be INT\_MAX, not 0. Wrong identity corrupts answers.

🔴 Lazy not pushed before accessing children: If you forget pushDown() before recursing, children see stale data. This is the #1 lazy propagation bug.

🔴 Range update on point update tree: If your tree was built for point updates but you call a range update, the lazy array won't exist and you'll silently get wrong answers.

🔴 Integer overflow in merge: If values can be up to 10^9 and n up to 10^6, prefix sums can reach 10^15. Use long long.

🔴 Querying empty range [l, r] where l > r: Always validate your query bounds before calling.

## 🏁 Summary — The Core Mental Model

**Fenwick Tree:** Think of it as a compressed prefix sum machine. Every index "owns" a range determined by its lowest set bit. Updates ripple upward by adding lowbit; queries accumulate by stripping lowbit. It's fast, small, and elegant — but works only for invertible operations.

**Segment Tree:** Think of it as a complete binary tournament. Every internal node stores the result of its children's "competition." Queries decompose the range into at most O(log n) pre-computed segments. Lazy propagation lets you defer range updates until absolutely necessary.

**The power hierarchy:**

- BIT (point update, prefix query) → simplest, fastest
- BIT with difference array (range update, point query) → elegant trick
- BIT with two arrays (range update, range query) → algebraic trick
- Segment Tree (point update, range query) → general, flexible
- Segment Tree with Lazy (range update, range query) → most powerful standard tool
- Persistent Segment Tree → historical queries across versions

Everything in Fenwick and Segment Tree theory — the off-by-one pitfalls, the lazy push-down discipline, the choice of identity elements — is a consequence of one single fact: you're exploiting the binary structure of indices or tree positions to decompose O(n) work into O(log n) pieces.

## ⚡ Cheat Sheet

| | Fenwick | Segment tree | Sparse table |
|---|---|---|---|
| Build | O(N) | O(N) | O(N log N) |
| Point update | O(log N) | O(log N) | not possible |
| Range update | O(log N), sums | O(log N) with lazy | not possible |
| Query | O(log N) prefix | O(log N) any range | O(1) min / max |
| Memory | N + 1 | up to 4N | N log N |

> 🔑 Fenwick is 1-indexed: `i += i & -i` to update, `i -= i & -i` to query. In a segment tree push before you go down and pull after you come back.
