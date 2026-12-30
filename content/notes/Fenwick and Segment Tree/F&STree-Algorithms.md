# 📘 Fenwick & Segment Trees — Algorithms and Programs

> 🎯 After these notes you can code 16 variants, including persistent, dynamic and Li Chao trees, segment tree beats and CDQ divide and conquer.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Fenwick: 1-5"] --> C["Hybrids: 15-16"]
  B["Segment tree basics: 6-7, 10"] --> D["Dynamic, persistent, merging: 8, 9, 13"]
  B --> E["Beats, Li Chao, walk: 11, 12, 14"]
  D --> C
```

## 🟡 FENWICK TREE (BIT)

### 1. Standard BIT (Binary Indexed Tree)

**Theory:** A BIT stores partial sums in a clever way using the binary representation of indices. Each index i is responsible for a range of length i & (-i) (lowest set bit of i). Update propagates upward by adding i & (-i). Query accumulates downward by subtracting i & (-i). Both operations touch at most O(log n) indices.

Visual (1-indexed, n=8):

```text
Index:  1    2    3    4    5    6    7    8
Resp:  [1]  [1-2] [3] [1-4] [5] [5-6] [7] [1-8]
BIT[i] stores sum of a range whose length = i & (-i)
```

```cpp
int bit[MAXN]; // 1-indexed

void update(int i, int val, int n) {
    for(; i <= n; i += i & (-i)) // move to parent
        bit[i] += val;
}

int query(int i) { // prefix sum [1..i]
    int sum = 0;
    for(; i > 0; i -= i & (-i)) // move to predecessor
        sum += bit[i];
    return sum;
}

// Range sum [l, r]:
int rangeQuery(int l, int r) { return query(r) - query(l-1); }
```

| Operation | Time | Space |
|---|---|---|
| Build | O(n log n) | O(n) |
| Point Update | O(log n) | O(1) |
| Prefix Query | O(log n) | O(1) |

> 💡 BIT is \~2-3x faster than segment tree in practice due to simpler operations and better cache. Use BIT when you only need prefix sums + point updates.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/01_StandardBIT.cpp`

```cpp file="FSTrees/Exercises/01_StandardBIT.cpp"
```

### 2. Range Update, Point Query

**Theory:** Use a difference array inside the BIT. To add val to range [l, r]: update diff[l] += val and diff[r+1] -= val. Point query at index i = prefix sum of diff array up to i. This is just a standard BIT on the difference array.

```cpp
// Range add val to [l, r]:
void rangeUpdate(int l, int r, int val, int n) {
    update(l, val, n);
    update(r+1, -val, n);
}

// Point query at index i (actual value of a[i]):
int pointQuery(int i) { return query(i); } // prefix sum of diff BIT = a[i]
```

> 🧠 Think of it as: BIT stores diff[], point query = prefix sum of diff = actual value.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/02_RangeUpdate_PointQuery_BIT.cpp`

```cpp file="FSTrees/Exercises/02_RangeUpdate_PointQuery_BIT.cpp"
```

### 3. Range Update & Range Query

**Theory:** To support both range updates and range sum queries, maintain two BITs (B1 and B2). Mathematical derivation: prefix sum after range updates expands to sum(a[i]) = B1[i] × i - B2[i]. Update both BITs accordingly.

```cpp
// Maintain two BITs: B1 and B2
int B1[MAXN], B2[MAXN];

void rangeAdd(int l, int r, int val, int n) {
    // B1 update:
    update(B1, l, val, n); update(B1, r+1, -val, n);
    // B2 update:
    update(B2, l, val*(l-1), n); update(B2, r+1, -val*r, n);
}

long long prefixSum(int i) {
    return (long long)query(B1, i) * i - query(B2, i);
}

long long rangeSum(int l, int r) {
    return prefixSum(r) - prefixSum(l-1);
}
```

> 🔥 Two BITs = full range update + range query. Faster constant than segment tree with lazy propagation.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/03_RangeUpdate_RangeQuery_BIT.cpp`

```cpp file="FSTrees/Exercises/03_RangeUpdate_RangeQuery_BIT.cpp"
```

#### 🎤 Interview Q&A

**❓ How can two Fenwick trees support range add and range sum?**

Let d be the difference array. The prefix sum of the values is Σ over i ≤ p of d[i]·(p − i + 1) = (p + 1)·Σ d[i] − Σ i·d[i]. Both sums are prefix sums of arrays that change only at two points per range update. So one tree stores d[i] and the other i·d[i]. Adding v to [l, r] changes both trees at l and r + 1. A query for [l, r] is the difference of two prefix values. All operations are O(log N) with a much smaller constant than a lazy segment tree.

### 4. 2D Fenwick Tree

**Theory:** Extend BIT to a 2D grid. Each cell (i, j) is responsible for a subgrid. Update propagates in both row and column directions. Query = subgrid sum from (1,1) to (r,c). Use inclusion-exclusion for arbitrary rectangle sums.

```cpp
int bit2d[MAXN][MAXN];

void update(int r, int c, int val, int n, int m) {
    for(int i = r; i <= n; i += i & (-i))
        for(int j = c; j <= m; j += j & (-j))
            bit2d[i][j] += val;
}

int query(int r, int c) {
    int sum = 0;
    for(int i = r; i > 0; i -= i & (-i))
        for(int j = c; j > 0; j -= j & (-j))
            sum += bit2d[i][j];
    return sum;
}

// Rectangle sum (r1,c1) to (r2,c2):
int rectSum(int r1, int c1, int r2, int c2) {
    return query(r2,c2) - query(r1-1,c2) - query(r2,c1-1) + query(r1-1,c1-1);
}
```

| Operation | Time |
|---|---|
| Update | O(log n × log m) |
| Query | O(log n × log m) |

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/04_2D_FenwickTree.cpp`

```cpp file="FSTrees/Exercises/04_2D_FenwickTree.cpp"
```

### 5. Binary Lifting on BIT

**Theory:** Find the smallest index whose prefix sum ≥ K in O(log n) — without binary searching on top of BIT (which would be O(log²n)). Walk the BIT top-down, greedily deciding at each bit level whether to include the current step. Like binary search but uses the BIT structure directly.

```cpp
// Find smallest index i such that prefix_sum[i] >= k
int findKth(int k, int n) {
    int pos = 0;
    for(int pw = 1 << (int)log2(n); pw > 0; pw >>= 1) {
        if(pos + pw <= n && bit[pos + pw] < k) {
            pos += pw;
            k -= bit[pos]; // subtract the sum we've "committed" to
        }
    }
    return pos + 1; // 1-indexed answer
}
```

> 🔥 Used for: order statistics (find k-th smallest in O(log n)), weighted binary search, frequency-based queries.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/05_BinaryLifting_BIT.cpp`

```cpp file="FSTrees/Exercises/05_BinaryLifting_BIT.cpp"
```

## 🟠 SEGMENT TREE

### 6. Standard Segment Tree

**Theory:** Binary tree where each node stores an aggregate (sum/min/max/gcd) of a range. Leaf nodes = individual elements. Internal node = aggregate of its two children's ranges. Build in O(n), query/update in O(log n). More flexible than BIT — supports non-invertible operations like min/max/gcd.

```text
Array: [2, 1, 5, 3, 4]
Tree (sum):
              15[0-4]
           /          \
        8[0-2]        7[3-4]
       /      \       /    \
    3[0-1]  5[2]  3[3]   4[4]
    /    \
  2[0]  1[1]
```

```cpp
int seg[4*MAXN];

void build(int node, int l, int r, int* a) {
    if(l == r) { seg[node] = a[l]; return; }
    int mid = (l+r)/2;
    build(2*node, l, mid, a); build(2*node+1, mid+1, r, a);
    seg[node] = seg[2*node] + seg[2*node+1]; // merge
}

void update(int node, int l, int r, int idx, int val) {
    if(l == r) { seg[node] = val; return; }
    int mid = (l+r)/2;
    if(idx <= mid) update(2*node, l, mid, idx, val);
    else           update(2*node+1, mid+1, r, idx, val);
    seg[node] = seg[2*node] + seg[2*node+1];
}

int query(int node, int l, int r, int ql, int qr) {
    if(ql <= l && r <= qr) return seg[node]; // fully covered
    if(qr < l || r < ql)  return 0;          // no overlap (identity for sum)
    int mid = (l+r)/2;
    return query(2*node, l, mid, ql, qr) + query(2*node+1, mid+1, r, ql, qr);
}
```

| Operation | Time | Space |
|---|---|---|
| Build | O(n) | O(4n) |
| Update | O(log n) | O(1) |
| Query | O(log n) | O(1) |

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/06_StandardSegmentTree.cpp`

```cpp file="FSTrees/Exercises/06_StandardSegmentTree.cpp"
```

### 7. Lazy Propagation 🔥

**Theory:** When a range update would touch O(n) nodes, defer the update — store it in the node's lazy tag and only push it down when that node's children are actually needed. Each node's lazy tag = pending update not yet applied to children. On any access to children, push down the lazy tag first.

```cpp
int seg[4*MAXN], lazy[4*MAXN];

void pushDown(int node, int l, int r) {
    if(lazy[node]) {
        int mid = (l+r)/2;
        seg[2*node]   += lazy[node] * (mid-l+1); // apply to left child
        seg[2*node+1] += lazy[node] * (r-mid);   // apply to right child
        lazy[2*node]   += lazy[node];             // propagate lazy
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0; // clear current lazy
    }
}

void rangeUpdate(int node, int l, int r, int ql, int qr, int val) {
    if(ql <= l && r <= qr) { // fully covered: just tag
        seg[node] += val * (r-l+1);
        lazy[node] += val; return;
    }
    pushDown(node, l, r); // partially covered: push before going down
    int mid = (l+r)/2;
    if(ql <= mid) rangeUpdate(2*node, l, mid, ql, qr, val);
    if(qr > mid)  rangeUpdate(2*node+1, mid+1, r, ql, qr, val);
    seg[node] = seg[2*node] + seg[2*node+1];
}
```

> 🧠 Rule: always pushDown before accessing children. Lazy tag = "pending work for children, not yet propagated."

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/07_LazyPropagation_SegTree.cpp`

```cpp file="FSTrees/Exercises/07_LazyPropagation_SegTree.cpp"
```

### 8. Dynamic Segment Tree

**Theory:** When coordinate range is huge (up to 10⁹) but actual updates are few (≤ 10⁵), allocate nodes only when needed. Use left[] and right[] child pointer arrays instead of 2\*node / 2\*node+1. Total nodes created = O(q × log(MAX\_VAL)) where q = number of queries.

```cpp
int lc[MAXN*40], rc[MAXN*40], seg[MAXN*40], tot = 0;

int newNode() { ++tot; lc[tot]=rc[tot]=seg[tot]=0; return tot; }

void update(int& node, int l, int r, int idx, int val) {
    if(!node) node = newNode();
    if(l == r) { seg[node] += val; return; }
    int mid = (l+r)/2;
    if(idx <= mid) update(lc[node], l, mid, idx, val);
    else           update(rc[node], mid+1, r, idx, val);
    seg[node] = seg[lc[node]] + seg[rc[node]];
}

int query(int node, int l, int r, int ql, int qr) {
    if(!node) return 0; // unvisited node = all zeros
    if(ql<=l && r<=qr) return seg[node];
    int mid=(l+r)/2, res=0;
    if(ql<=mid) res+=query(lc[node],l,mid,ql,qr);
    if(qr>mid)  res+=query(rc[node],mid+1,r,ql,qr);
    return res;
}
// call: update(root, 0, 1e9, idx, val)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/08_DynamicSegmentTree.cpp`

```cpp file="FSTrees/Exercises/08_DynamicSegmentTree.cpp"
```

### 9. Persistent Segment Tree 🔥

**Theory:** Build a new version of the segment tree for each update. Share unchanged nodes between versions (structural sharing). Each update creates only O(log n) new nodes along the modified path. Query any historical version using its root pointer.

```cpp
int lc[MAXN*40], rc[MAXN*40], seg[MAXN*40], tot=0;
int roots[MAXN]; // roots[i] = root of version i

int build(int l, int r) { /* build initial tree */ }

int update(int prev, int l, int r, int idx, int val) {
    int cur = ++tot; // new node
    lc[cur]=lc[prev]; rc[cur]=rc[prev]; seg[cur]=seg[prev]; // copy
    if(l == r) { seg[cur]+=val; return cur; }
    int mid=(l+r)/2;
    if(idx<=mid) lc[cur]=update(lc[prev],l,mid,idx,val);
    else         rc[cur]=update(rc[prev],mid+1,r,idx,val);
    seg[cur]=seg[lc[cur]]+seg[rc[cur]];
    return cur;
}

// Query range [ql,qr] at version v:
int query(int node, int l, int r, int ql, int qr) { /* standard */ }

// Usage:
roots[0] = build(1, n);
roots[i] = update(roots[i-1], 1, n, idx, val); // version i
```

Classic use — K-th smallest in range [l, r]:

```cpp
// Build persistent seg tree on sorted values, query using roots[r]-roots[l-1]
int kth(int vl, int vr, int l, int r, int k) {
    if(l==r) return l;
    int mid=(l+r)/2, leftCnt=seg[lc[vr]]-seg[lc[vl]];
    if(k<=leftCnt) return kth(lc[vl],lc[vr],l,mid,k);
    else           return kth(rc[vl],rc[vr],mid+1,r,k-leftCnt);
}
```

> 🔥 Persistent seg tree = offline k-th smallest in range, range frequency queries, 2D problems.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/09_PersistentSegmentTree.cpp`

```cpp file="FSTrees/Exercises/09_PersistentSegmentTree.cpp"
```

#### 🎤 Interview Q&A

**❓ How does a persistent segment tree keep all versions with little memory?**

An update changes only the nodes on one path from the root to a leaf, about log N nodes. These are copied, and the new nodes point to the unchanged children of the old version. Each version is just a new root. So Q updates need O(N + Q log N) memory in place of O(N·Q). A classic use is the K-th smallest element in a[l..r]: version i contains the counts of the first i values, and the difference of versions r and l − 1 is a count tree for the range, in which we walk down in O(log N).

### 10. Iterative Segment Tree

**Theory:** Build segment tree in an array of size 2n where leaves are at positions [n, 2n-1] and internal nodes at [1, n-1]. Parent of node i = i/2, children = 2i and 2i+1. No recursion — simpler, faster, smaller stack usage.

```cpp
int seg[2*MAXN]; // leaves at [n..2n-1]

void build(int* a, int n) {
    for(int i=0;i<n;i++) seg[i+n]=a[i]; // set leaves
    for(int i=n-1;i>=1;i--) seg[i]=seg[2*i]+seg[2*i+1]; // internal nodes
}

void update(int i, int val, int n) {
    seg[i+n]=val; // set leaf
    for(int j=(i+n)/2; j>=1; j/=2) seg[j]=seg[2*j]+seg[2*j+1];
// update ancestors
}

int query(int l, int r, int n) { // [l, r] inclusive
    int res=0;
    for(l+=n, r+=n+1; l<r; l/=2, r/=2) {
        if(l&1) res+=seg[l++]; // l is right child → include and move right
        if(r&1) res+=seg[--r]; // r is right child → include and move left
    }
    return res;
}
```

> ⚡ \~2x faster than recursive due to no function call overhead. Preferred when no lazy propagation needed.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/10_IterativeSegmentTree.cpp`

```cpp file="FSTrees/Exercises/10_IterativeSegmentTree.cpp"
```

### 11. Segment Tree Beats (Ji Driver Segmentation) 🔥

**Theory:** Supports a[i] = min(a[i], x) for a range (break operation) AND range sum queries — which lazy propagation can't handle directly. Key insight: maintain maximum value and second maximum in each node. If x ≥ max, no change. If second\_max < x < max, only the maximums change — update sum by (max - x) × count\_of\_max. If x ≤ second\_max, recurse into children (guaranteed O(n log²n) amortized).

```cpp
struct Node {
    long long sum;
    int mx, mx2, cntMx; // max, second max, count of max
};
Node seg[4*MAXN];

void pushBreak(int node, int val) { // apply min(a[i], val) to segment
    if(val >= seg[node].mx) return;
    seg[node].sum -= (long long)(seg[node].mx - val) * seg[node].cntMx;
    seg[node].mx = val;
}

void pushDown(int node) {
    pushBreak(2*node, seg[node].mx);
    pushBreak(2*node+1, seg[node].mx);
}

void rangeChmin(int node, int l, int r, int ql, int qr, int val) {
    if(ql>r||qr<l||val>=seg[node].mx) return;
    if(ql<=l&&r<=qr&&val>seg[node].mx2) {
pushBreak(node,val); return; }
    pushDown(node); int mid=(l+r)/2;
    rangeChmin(2*node,l,mid,ql,qr,val);
    rangeChmin(2*node+1,mid+1,r,ql,qr,val);
    // merge children back
}
```

> 🔥 Also supports range chmax, range assign. O(n log²n) amortized — beats O(n log n) of lazy for these operations.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/11_SegmentTreeBeats.cpp`

```cpp file="FSTrees/Exercises/11_SegmentTreeBeats.cpp"
```

#### 🎤 Interview Q&A

**❓ What problem does segment tree beats solve?**

Range operations like a[i] = min(a[i], x) cannot be done with a simple lazy tag, because they affect elements differently. Each node stores the maximum, the second maximum, the count of the maximum and the sum. If x is at least the maximum, nothing happens. If x lies between the second maximum and the maximum, only the maximum changes, and the sum is updated with the count. Otherwise we go down. The number of these deep visits is limited, because each one merges different values, so the total is O((N + Q) log N) for this operation.

### 12. Li-Chao Tree

**Theory:** Specialized segment tree for the "minimum/maximum of lines at a point x" problem (Convex Hull Trick queries in O(log n) with online queries). Each node stores one dominant line for its interval's midpoint. On query x, check all O(log n) nodes on the path from root. On insert, at each node compare with stored line at midpoint and keep the dominant one, recurse with the other.

```cpp
struct Line { long long m, b; long long eval(long long x){
return m*x+b; } };
Line seg[4*MAXN]; bool has[4*MAXN];

void addLine(int node, int l, int r, Line line) {
    int mid=(l+r)/2;
    bool leftBetter  = line.eval(l)   < seg[node].eval(l);
    bool midBetter   = line.eval(mid) < seg[node].eval(mid);
    if(midBetter) swap(seg[node], line), swap(has[node], has[node]); // always keep better at mid
    if(!has[node]){ seg[node]=line; has[node]=true; }
    if(l==r) return;
    if(leftBetter != midBetter) addLine(2*node, l, mid, line);
    else                        addLine(2*node+1, mid+1, r, line);
}

long long query(int node, int l, int r, int x) {
    long long res = has[node] ? seg[node].eval(x) : LLONG_MAX;
    if(l==r) return res;
    int mid=(l+r)/2;
    if(x<=mid) return min(res, query(2*node,l,mid,x));
    else       return min(res, query(2*node+1,mid+1,r,x));
}
```

> 🔥 Used for: DP optimization (linear CHT), geometry (min distance to set of lines), online convex hull trick.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/12_LiChaoTree.cpp`

```cpp file="FSTrees/Exercises/12_LiChaoTree.cpp"
```

#### 🎤 Interview Q&A

**❓ Li Chao tree or convex hull trick?**

Both find the minimum of many lines at a point. The hull with a deque is O(1) amortised but needs lines sorted by slope and, for the pointer version, sorted queries. A Li Chao tree accepts lines and queries in any order, each in O(log C) for a coordinate range C. At every node it keeps the line that is better at the midpoint and sends the other one to the half where it can still win. It is also easier to code correctly, and it can handle line segments with an additional log factor.

### 13. Segment Tree Merging

**Theory:** Merge two segment trees (often used in tree DP on rooted trees). Two trees on the same coordinate range are merged node-by-node. If one node is null, return the other. If both non-null, add values and recursively merge children. O(k log n) per merge where k = overlapping nodes. Total complexity for all merges in a tree = O(n log n).

```cpp
int merge(int u, int v, int l, int r) {
    if(!u) return v; // one is empty → return other
    if(!v) return u;
    if(l==r){ seg[u]+=seg[v]; return u; } // both have this leaf
    int mid=(l+r)/2;
    lc[u]=merge(lc[u],lc[v],l,mid);     // merge left children
    rc[u]=merge(rc[u],rc[v],mid+1,r);   // merge right children
    seg[u]=seg[lc[u]]+seg[rc[u]];       // update current
    return u;
}
// Usage in tree DP: after processing all children, merge their seg trees into parent's
```

> 🔥 Classic use: count distinct values in subtree, DSU on tree alternative, small-to-large merging on segment trees.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/13_SegmentTreeMerging.cpp`

```cpp file="FSTrees/Exercises/13_SegmentTreeMerging.cpp"
```

### 14. Walk on Segment Tree

**Theory:** Find the leftmost position in range [l, r] satisfying a condition (e.g., first index with prefix sum ≥ k, first zero, first element > x). Walk the tree top-down: at each node, check if the left child satisfies the condition — if yes, go left; else subtract left child's contribution and go right. O(log n).

```cpp
// Find leftmost index in [ql, qr] where prefix sum >= k
int walk(int node, int l, int r, int ql, int qr, int& k) {
    if(r < ql || l > qr || seg[node] < k) return -1; // not in range or sum too small
    if(l == r) { k -= seg[node]; return l; } // found
    int mid = (l+r)/2;
    int res = walk(2*node, l, mid, ql, qr, k); // try left first
    if(res != -1) return res;
    return walk(2*node+1, mid+1, r, ql, qr, k); // else go right
}
```

> 💡 Also used for: finding first position with value 0, binary search on segment tree, k-th order statistics in O(log n).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/14_WalkOnSegmentTree.cpp`

```cpp file="FSTrees/Exercises/14_WalkOnSegmentTree.cpp"
```

## 🔴 ADVANCED HYBRID

### 15. BIT over Segment Tree (2D Range Update/Query)

**Theory:** For 2D range update + 2D range query (rectangle add, rectangle sum), combine BIT (for one dimension) with segment trees or use the two-BIT trick extended to 2D. Alternatively: offline coordinate compression + merge sort tree. Full 2D lazy = very complex; BIT of BITs is cleaner.

```cpp
// 2D BIT with range update, range query (same two-BIT trick extended to 2D)
// Maintains 4 BITs: B11, B12, B21, B22 for the 2D derivation
// rangeAdd(r1,c1,r2,c2,val): update all 4 BITs at 4 corners
// rangeSum(r1,c1,r2,c2): prefixSum at 4 corners with inclusion-exclusion
long long prefSum(int r, int c) {
    return queryB11(r,c)*r*c - queryB12(r,c)*r - queryB21(r,c)*c + queryB22(r,c);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/15_BIT_over_SegmentTree.cpp`

```cpp file="FSTrees/Exercises/15_BIT_over_SegmentTree.cpp"
```

### 16. CDQ Divide and Conquer (Offline)

**Theory:** Solves multi-dimensional range problems offline by reducing dimensionality. CDQ (陈丹琦) division: divide operations by time into left/right halves. Count contributions of left-half updates to right-half queries. Each dimension reduced by one level per recursion. Converts 3D problem → O(n log²n), 4D → O(n log³n).

```cpp
// Classic: 3D dominance counting (how many (a,b,c) ≤ (x,y,z))
// Operations sorted by x (dim 1), CDQ on time (dim 2), BIT on z (dim 3)
void cdq(int l, int r) {
    if(l == r) return;
    int mid = (l+r)/2;
    cdq(l, mid); cdq(mid+1, r); // solve halves independently

    // Count: left-half updates affecting right-half queries
    // Sort both halves by y (dim 2), merge + BIT update/query on z (dim 3)
    int i=l, j=mid+1;
    while(i<=mid || j<=r) {
        if(j>r || (i<=mid && ops[i].y <= ops[j].y)) {
            if(ops[i].isUpdate) bitUpdate(ops[i].z, ops[i].val);
            i++;
        } else {
            if(ops[j].isQuery) ops[j].ans += bitQuery(ops[j].z);
            j++;
        }
    }
    // undo BIT updates from left half
    for(int k=l;k<=mid;k++) if(ops[k].isUpdate) bitUpdate(ops[k].z, -ops[k].val);
    // merge sort by y for next level
    inplace_merge(ops+l, ops+mid+1, ops+r+1, [](auto& a, auto& b){ return a.y<b.y; });
}
```

> 🔥 CDQ is the standard technique for 3D/4D range problems when online processing isn't required. Replaces persistent data structures in many cases.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/FSTrees/Exercises/16_CDQ_Division.cpp`

```cpp file="FSTrees/Exercises/16_CDQ_Division.cpp"
```

#### 🎤 Interview Q&A

**❓ What is CDQ divide and conquer?**

It is an offline method for partial-order problems, such as counting pairs with a_i ≤ a_j, b_i ≤ b_j and c_i ≤ c_j. Sort by the first dimension. Split the sequence, solve both halves, then count the influence of the left half on the right half: sort both by the second dimension, sweep, and use a Fenwick tree on the third. Every pair is counted at exactly one level. The time is O(N log² N) and the memory O(N), much less than a tree inside a tree. The Fenwick tree must be cleaned by undoing the updates, not by filling it.

## 📊 Master Reference Table

| Structure | Update | Query | Space | Best For |
|---|---|---|---|---|
| Standard BIT | O(log n) | O(log n) prefix | O(n) | Point update + prefix sum |
| BIT Range Update/Point Query | O(log n) | O(log n) | O(n) | Range add + point query |
| BIT Range Update/Range Query | O(log n) | O(log n) | O(n) | Full range ops, faster than lazy |
| 2D BIT | O(log²n) | O(log²n) | O(nm) | 2D point update + rect query |
| Binary Lifting BIT | O(log n) | O(log n) | O(n) | K-th prefix sum |
| Standard Seg Tree | O(log n) | O(log n) | O(4n) | Range min/max/gcd + point update |
| Lazy Seg Tree | O(log n) | O(log n) | O(4n) | Range update + range query |
| Dynamic Seg Tree | O(log V) | O(log V) | O(q log V) | Huge ranges (up to 10⁹) |
| Persistent Seg Tree | O(log n) | O(log n) | O(n log n) | Historical queries, k-th in range |
| Iterative Seg Tree | O(log n) | O(log n) | O(2n) | Fastest seg tree, no lazy needed |
| Seg Tree Beats | O(log²n) amortized | O(log n) | O(4n) | Range chmin/chmax + range sum |
| Li-Chao Tree | O(log n) | O(log n) | O(4n) | Min/max of lines at point x |
| Seg Tree Merging | O(k log n) | O(log n) | O(n log n) | Tree DP, merging sets |
| Walk on Seg Tree | — | O(log n) | O(1) extra | First index satisfying condition |
| CDQ D&C | — | O(n log²n) total | O(n) | 3D+ offline range problems |

## ⚡ BIT vs Segment Tree Cheat Sheet

```text
USE BIT when:
✅ Only prefix sum queries (not arbitrary range min/max)
✅ Operations are invertible (sum/XOR, not min/max)
✅ Speed is critical (BIT ~3x faster constant)
✅ 2D problems (2D BIT much simpler than 2D seg tree)

USE SEGMENT TREE when:
✅ Non-invertible operations (min, max, gcd)
✅ Range updates with lazy propagation
✅ Complex merge operations (custom nodes)
✅ Need persistent versions
✅ Walk / binary search on tree

KEY IMPLEMENTATION NOTES:
// BIT is 1-indexed! Always use i+1 if your array is 0-indexed
// Seg tree array size = 4*n (safe upper bound)
// Iterative seg tree size = 2*n (n must be power of 2, or pad to next)
// Persistent seg tree: MAXNODES = n * 40 (safe for log(n) ≈ 20)
// Dynamic seg tree: MAXNODES = queries * 40
// Always reset lazy[node] to 0 after pushDown!
```

