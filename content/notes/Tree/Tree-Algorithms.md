# 📘 Trees — Algorithms and Programs

> 🎯 After these notes you can code 24 tree algorithms: traversals, balanced trees, range trees, path techniques and counting theorems.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Traversals: 1-3"] --> B["Search trees: 4-7"]
  A --> C["Range queries: 8-11"]
  A --> D["Paths: 12-17"]
  A --> E["Trie, Aho, Huffman: 18-20"]
  A --> F["Properties: 21-24"]
```

## TRAVERSALS

### 1. 🔵 Depth First Search (DFS)

**Category:** Traversals | Type: Tree Traversal

**Theory:** Explores as deep as possible before backtracking. Three variants based on when you process the node relative to its children:

- Pre-order: Node → Left → Right (used for copying trees, serialization)
- In-order: Left → Node → Right (gives sorted order in BST)
- Post-order: Left → Right → Node (used for deletion, subtree calculations)

**Key Insight:** DFS naturally uses the call stack (recursion). Every node is visited exactly once → O(n).

```cpp
void dfs(int v, int parent) {
    // pre-order: process v here
    for (int u : adj[v]) {
        if (u == parent) continue;
        dfs(u, v);
    }
    // post-order: process v here
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/01_DFS_Traversals.cpp`

```cpp file="Tree/Exercises/01_DFS_Traversals.cpp"
```

### 2. 🟠 Breadth First Search (BFS)

**Category:** Traversals | Type: Tree Traversal

**Theory:** Explores nodes level by level using a queue. Visits all nodes at depth d before any node at depth d+1. Naturally finds shortest path in unweighted trees/graphs.

**Key Insight:** Uses a queue (FIFO). Unlike DFS which goes deep, BFS spreads wide. Useful for level-order traversal, finding diameter naively, shortest path.

```cpp
queue<int> q;
q.push(root);
visited[root] = true;
while (!q.empty()) {
    int v = q.front(); q.pop();
    for (int u : adj[v])
        if (!visited[u]) { visited[u] = true; q.push(u); }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/02_BFS_LevelOrder.cpp`

```cpp file="Tree/Exercises/02_BFS_LevelOrder.cpp"
```

### 3. 🔄 Euler Tour

**Category:** Traversals | Type: CP Technique

**Theory:** Flatten a tree into a 1D array by recording entry and exit times during DFS. Every node v occupies a contiguous subarray [tin[v], tout[v]] which represents its entire subtree.

**Key Insight:** After Euler Tour, subtree queries become range queries on a flat array → can use segment tree / BIT on it. Also used for LCA with sparse table.

```cpp
int timer = 0;
int tin[N], tout[N];
void dfs(int v, int p) {
    tin[v] = timer++;
    for (int u : adj[v])
        if (u != p) dfs(u, v);
    tout[v] = timer++;
}
// v is ancestor of u iff tin[v] <= tin[u] && tout[u] <= tout[v]
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/03_Euler_Tour.cpp`

```cpp file="Tree/Exercises/03_Euler_Tour.cpp"
```

## BINARY SEARCH TREES

### 4. 🗂️ Simple BST

**Category:** BST | Type: Data Structure

**Theory:** A binary tree where for every node: left subtree < node < right subtree. Supports insert, delete, search in O(h) where h = height. In a balanced tree h = log n, but worst case (sorted input) h = n → degenerates to linked list.

**Key Insight:** BST property makes in-order traversal give sorted sequence. All operations hinge on maintaining this ordering invariant.

```cpp
struct Node { int val; Node *left, *right; };
Node* insert(Node* root, int val) {
    if (!root) return new Node{val, nullptr, nullptr};
    if (val < root->val) root->left = insert(root->left, val);
    else root->right = insert(root->right, val);
    return root;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/04_Simple_BST.cpp`

```cpp file="Tree/Exercises/04_Simple_BST.cpp"
```

### 5. ⚖️ AVL / Red-Black Tree

**Category:** BST | Type: Balanced BST

**Theory:**

- AVL Tree: Strictly balanced. For every node, |height(left) - height(right)| ≤ 1. Rebalances via rotations after every insert/delete. Height always O(log n). Faster lookups than RB.
- Red-Black Tree: Each node is Red or Black. 5 properties ensure height ≤ 2log(n+1). Fewer rotations than AVL → faster inserts/deletes. Used in std::map, std::set.

**Key Insight:** Both guarantee O(log n) worst case. AVL is more rigidly balanced (better for read-heavy). RB is better for write-heavy.

```cpp
// Rotation snippet (AVL right rotate)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    // update heights
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}
```

> 💡 In CP just use std::set / std::map — they're RB trees internally

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/05_AVL_Tree.cpp`

```cpp file="Tree/Exercises/05_AVL_Tree.cpp"
```

#### 🎤 Interview Q&A

**❓ AVL or red-black tree?**

An AVL tree keeps the heights of the two children within 1 of each other, so its height is at most about 1.44·log N, and lookups are a little faster. A red-black tree allows a height up to 2·log(N + 1), but needs at most two rotations per insertion and three per deletion, so updates are cheaper. That is why std::map, Java's TreeMap and the Linux kernel use red-black trees. AVL is a good choice when searches are much more frequent than updates.

### 6. 🔀 Splay Tree

**Category:** BST | Type: Balanced BST

**Theory:** A self-adjusting BST that moves the most recently accessed element to the root via a "splay" operation (series of rotations). No explicit balance factor stored.

Amortized O(log n) per operation. Has working set property — frequently accessed elements stay near root.

**Key Insight:** Three rotation cases — Zig, Zig-Zig, Zig-Zag. After any access, the node is splayed to root. This naturally balances over time.

```cpp
// Splay brings node x to root
void splay(Node*& root, int key) {
    // zig: single rotation if parent is root
    // zig-zig: same direction double rotation
    // zig-zag: opposite direction double rotation
    // (full impl is lengthy but idea is: rotate x up repeatedly)
}
```

> 🔥 Used for: Link-Cut Trees, interval operations, dynamic sequences

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/24_Splay_Tree.cpp`

```cpp file="Tree/Exercises/24_Splay_Tree.cpp"
```

### 7. 🎲 Treap (Tree + Heap)

**Category:** BST | Type: Randomized Structure

**Theory:** Each node has a key (BST property) and a random priority (Max-Heap property). Combining both constraints gives a unique tree structure that is balanced with high probability.

**Key Insight:** Randomized priorities make worst-case degeneration astronomically unlikely. Supports split and merge as primitive operations — very powerful for CP.

```cpp
struct Node { int key, priority, size; Node *l, *r; };

pair<Node*, Node*> split(Node* t, int key) {
    if (!t) return {nullptr, nullptr};
    if (t->key <= key) { auto [l,r] = split(t->r, key); t->r=l;
return {t,r}; }
    else { auto [l,r] = split(t->l, key); t->l=r; return {l,t}; }
}
Node* merge(Node* l, Node* r) {
    if (!l || !r) return l ? l : r;
    if (l->priority > r->priority) { l->r = merge(l->r, r);
return l; }
    else { r->l = merge(l, r->l); return r; }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/06_Treap.cpp`

```cpp file="Tree/Exercises/06_Treap.cpp"
```

#### 🎤 Interview Q&A

**❓ How do split and merge make a treap so flexible?**

Every node has a key in BST order and a random priority in heap order, which gives an expected height of O(log N). Split cuts the tree into keys ≤ x and > x; merge joins two trees whose keys are already ordered. Insert is a split and two merges, and erase is similar. If subtree sizes replace keys, the treap becomes an array that supports cutting, moving and, with a lazy flag, reversing a segment in O(log N). A normal balanced tree from the library cannot do that.

## RANGE QUERIES

### 8. 📊 Segment Tree

**Category:** Range Queries | Type: Data Structure

**Theory:** A binary tree where each node stores aggregate info (sum/min/max) for a range of the array. Leaf nodes = individual elements. Internal nodes = merged result of children. Supports point update and range query both in O(log n).

**Key Insight:** Built bottom-up. Node at index i covers range; its children cover left and right halves. For n elements, tree has \~4n nodes.

```cpp
int tree[4*N];
void build(int node, int l, int r, int arr[]) {
    if (l == r) { tree[node] = arr[l]; return; }
    int mid = (l+r)/2;
    build(2*node, l, mid, arr); build(2*node+1, mid+1, r, arr);
    tree[node] = tree[2*node] + tree[2*node+1]; // merge
}
int query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0; // out of range
    if (ql <= l && r <= qr) return tree[node]; // fully inside
    int mid = (l+r)/2;
    return query(2*node,l,mid,ql,qr) + query(2*node+1,mid+1,r,ql,qr);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/07_Segment_Tree.cpp`

```cpp file="Tree/Exercises/07_Segment_Tree.cpp"
```

### 9. 😴 Lazy Propagation

**Category:** Range Queries | Type: Optimization

**Theory:** Extends Segment Tree to support range updates in O(log n). Instead of updating all elements in a range immediately, store a "lazy tag" at the node and propagate it down only when needed.

**Key Insight:** Don't update children until you actually visit them. Push down the lazy tag before any recursive call on children.

```cpp
int lazy[4*N];
void pushdown(int node, int l, int r) {
    if (lazy[node]) {
        int mid = (l+r)/2;
        tree[2*node] += lazy[node] * (mid-l+1);
        tree[2*node+1] += lazy[node] * (r-mid);
        lazy[2*node] += lazy[node];
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0;
    }
}
// call pushdown(node,l,r) before recursing in update/query
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/08_Lazy_Propagation.cpp`

```cpp file="Tree/Exercises/08_Lazy_Propagation.cpp"
```

### 10. 🌲 Fenwick Tree (BIT)

**Category:** Range Queries | Type: Data Structure

**Theory:** Binary Indexed Tree — a compact array-based structure supporting prefix sum queries and point updates in O(log n). Uses the binary representation of indices to determine which range each position is responsible for.

**Key Insight:** i & (-i) gives the lowest set bit of i — this determines the range length. Update propagates "up", query accumulates "down". Half the memory of segment tree, constant factor faster.

```cpp
int bit[N];
void update(int i, int delta) {
    for (; i < N; i += i & (-i)) bit[i] += delta;
}
int query(int i) { // prefix sum [1..i]
    int sum = 0;
    for (; i > 0; i -= i & (-i)) sum += bit[i];
    return sum;
}
// range query [l,r] = query(r) - query(l-1)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/09_Fenwick_Tree_BIT.cpp`

```cpp file="Tree/Exercises/09_Fenwick_Tree_BIT.cpp"
```

### 11. 💾 Persistent Segment Tree

**Category:** Range Queries | Type: Advanced CP

**Theory:** Each update creates a new version of the segment tree instead of modifying the old one. Only the O(log n) nodes along the update path are newly created — all other nodes are shared with the previous version.

**Key Insight:** Store an array of roots root[0], root[1], ..., root[n]. Each version shares most of its structure with the previous version. Used for "query on historical array", k-th smallest in range (merge sort tree alternative).

```cpp
int lc[N*40], rc[N*40], val[N*40], tot = 0;
int build(int l, int r) { /* create initial tree */ }
int update(int prev, int l, int r, int pos, int delta) {
    int cur = ++tot;
    lc[cur]=lc[prev]; rc[cur]=rc[prev];
val[cur]=val[prev]+delta;
    if (l == r) return cur;
    int mid = (l+r)/2;
    if (pos <= mid) lc[cur] = update(lc[prev], l, mid, pos, delta);
    else rc[cur] = update(rc[prev], mid+1, r, pos, delta);
    return cur;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/10_Persistent_Segment_Tree.cpp`

```cpp file="Tree/Exercises/10_Persistent_Segment_Tree.cpp"
```

## PATH & CONNECTIVITY

### 12. 🔗 Lowest Common Ancestor (LCA)

**Category:** Path & Connectivity | Type: Tree Algorithm

**Theory:** The deepest node that is an ancestor of both u and v. Multiple approaches:

- Naive: Walk both up to root → O(n)
- Binary Lifting: Precompute 2^j ancestors → O(n log n) pre, O(log n) query ✅
- Euler Tour + Sparse Table / RMQ → O(n log n) pre, O(1) query ⚡

**Key Insight:** LCA(u,v) = node with minimum depth in Euler Tour between first occurrences of u and v. Used for path queries, distance between nodes = depth[u] + depth[v] - 2\*depth[LCA(u,v)].

```cpp
// Binary lifting LCA (up[][] precomputed)
int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int j = 0; j < LOG; j++)
        if ((diff >> j) & 1) u = up[u][j];
    if (u == v) return u;
    for (int j = LOG-1; j >= 0; j--)
        if (up[u][j] != up[v][j]) { u=up[u][j]; v=up[v][j]; }
    return up[u][0];
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/11_LCA_Naive.cpp`

```cpp file="Tree/Exercises/11_LCA_Naive.cpp"
```

### 13. ⬆️ Binary Lifting

**Category:** Path & Connectivity | Type: Optimization

**Theory:** (Covered in Binary Search guide too!) Precompute up[v][j] = 2^j-th ancestor of v. Enables jumping k levels up in O(log k) by decomposing k into powers of 2.

**Key Insight:** Foundation for LCA, path queries, and HLD. Preprocessing is O(n log n) with simple DP: up[v][j] = up[up[v][j-1]][j-1]

```cpp
// Preprocessing
for (int j = 1; j < LOG; j++)
    for (int v = 1; v <= n; v++)
        up[v][j] = up[up[v][j-1]][j-1];

// k-th ancestor of v
int kthAncestor(int v, int k) {
    for (int j = 0; j < LOG; j++)
        if ((k >> j) & 1) v = up[v][j];
    return v;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/12_Binary_Lifting_LCA.cpp`

```cpp file="Tree/Exercises/12_Binary_Lifting_LCA.cpp"
```

### 14. ⚡ Heavy-Light Decomposition (HLD)

**Category:** Path & Connectivity | Type: Tree Decomposition

**Theory:** Decompose the tree into heavy chains — each node's heaviest child (child with largest subtree) forms a chain. Every root-to-leaf path passes through at most O(log n) chains.

**Key Insight:** Map chain positions to a flat array, then use a Segment Tree on it. Any path u→v query becomes O(log n) segment tree range queries. Total: O(log²n) per path query.

```cpp
// heavy[v] = heaviest child of v
int sz[N], heavy[N], head[N], pos[N], cur_pos = 0;
void decompose(int v, int h) {
    head[v] = h; pos[v] = cur_pos++;
    if (heavy[v] != -1) decompose(heavy[v], h); // continue chain
    for (int u : adj[v])
        if (u != parent[v] && u != heavy[v])
            decompose(u, u); // new chain starts
}
// path query: walk chains from u,v up to LCA
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/13_Heavy_Light_Decomposition.cpp`

```cpp file="Tree/Exercises/13_Heavy_Light_Decomposition.cpp"
```

### 15. 🎯 Centroid Decomposition

**Category:** Path & Connectivity | Type: Tree Decomposition

**Theory:** Repeatedly find the centroid (node whose removal splits tree into parts each of size ≤ n/2), solve the problem for all paths passing through the centroid, remove it, and recurse on subtrees.

**Key Insight:** The centroid decomposition tree has height O(log n). Every path between two nodes passes through their LCA in the centroid decomposition tree. Classic for "count pairs of nodes with path satisfying property X".

```cpp
int sz[N]; bool removed[N];
int getCentroid(int v, int p, int treeSize) {
    for (int u : adj[v])
        if (u != p && !removed[u])
            if (sz[u] > treeSize/2) return getCentroid(u, v, treeSize);
    return v;
}
void solve(int v) {
    int c = getCentroid(v, -1, sz[v]);
    removed[c] = true;
    // process all paths through c
    for (int u : adj[c])
        if (!removed[u]) solve(u);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/14_Centroid_Decomposition.cpp`

```cpp file="Tree/Exercises/14_Centroid_Decomposition.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you find a centroid, and why does it always exist?**

Compute the subtree sizes. Start at the root and move to a child whose subtree has more than N/2 nodes, as long as there is one. At most one child can be that large. When no child is too large, the part above has N − size[v] nodes, which is less than N/2, because we entered v for being larger than N/2. So all parts have at most N/2 nodes. The walk always ends, since sizes get smaller. A tree has one or two centroids.

### 16. ✂️ Link-Cut Tree

**Category:** Path & Connectivity | Type: Dynamic Tree

**Theory:** A dynamic tree structure supporting link (add edge) and cut (remove edge) operations while answering path queries — all in O(log n) amortized. Internally uses Splay Trees on preferred paths (similar to HLD but fully dynamic). Key Insight: "Preferred paths" are like dynamic HLD chains. access(v) makes the path from v to root all preferred. After access, the splay tree on that path gives O(log n) path queries.

```cpp
// Core operations (conceptual):
void access(Node* v);       // make path to root preferred
void link(Node* u, Node* v); // add edge u-v
void cut(Node* v);           // cut v from its parent
Node* findRoot(Node* v);     // find root of v's tree
// All built on top of splay tree with path aggregates
```

> 🔥 Used when: edges are added/removed dynamically and you still need path queries

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/15_Link_Cut_Tree.cpp`

```cpp file="Tree/Exercises/15_Link_Cut_Tree.cpp"
```

#### 🎤 Interview Q&A

**❓ What does a link-cut tree offer over HLD?**

HLD works on a fixed tree. A link-cut tree also supports adding and removing edges, with path queries in amortised O(log N). It splits the tree into preferred paths, and each path is stored in a splay tree ordered by depth. The operation access(v) makes the path from the root to v one splay tree, and all others are built from it. Reversing this path with a lazy flag changes the root. The constant is large, so for static trees I prefer HLD.

### 17. 🐌 Mo's on Trees

**Category:** Path & Connectivity | Type: Advanced CP

**Theory:** Apply Mo's algorithm (offline range queries with optimal ordering) to tree paths using Euler Tour. Convert a path query (u, v) into a range query on the Euler Tour array, then process all queries in Mo's order to minimize add/remove operations.

**Key Insight:** Using Euler Tour, a path u→v corresponds to a range. If LCA(u,v) is an ancestor, it needs special handling (add LCA separately). Mo's ordering gives O((n+q)√n) total.

```cpp
// Euler tour gives in[v] and out[v]
// For path (u,v) where in[u] <= in[v]:
//   if LCA(u,v)==u: query range [in[u], in[v]]
//   else: query range [out[u], in[v]] + add LCA separately
// Sort queries by Mo's block ordering on these ranges
// add(v)/remove(v) toggle node v's contribution
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/16_Mo_On_Trees.cpp`

```cpp file="Tree/Exercises/16_Mo_On_Trees.cpp"
```

## SPECIALIZED TREES

### 18. 🔤 Trie (Prefix Tree)

**Category:** Specialized Trees | Type: Data Structure

**Theory:** A tree where each path from root to a node represents a prefix of some string. All strings sharing a common prefix share the same path. Each node has up to 26 children (for lowercase letters). Supports insert, search, prefix-check in O(L) where L = string length.

**Key Insight:** Unlike hash maps, Trie naturally supports prefix queries, lexicographic ordering, and XOR maximization (using binary Trie for numbers).

```cpp
struct Trie {
    int ch[N][26], cnt[N], tot = 1;
    void insert(string& s) {
        int cur = 0;
        for (char c : s) {
            int x = c - 'a';
            if (!ch[cur][x]) ch[cur][x] = tot++;
            cur = ch[cur][x];
        }
        cnt[cur]++;
    }
    bool search(string& s) {
        int cur = 0;
        for (char c : s) { cur = ch[cur][c-'a']; if (!cur) return false; }
        return cnt[cur] > 0;
    }
};
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/17_Trie_XOR_Trie.cpp`

```cpp file="Tree/Exercises/17_Trie_XOR_Trie.cpp"
```

### 19. 🤖 Aho-Corasick

**Category:** Specialized Trees | Type: String / Tree

**Theory:** Build a Trie of all patterns, then add failure links (like KMP's failure function) to form an automaton. This allows searching all patterns in a text simultaneously in O(n + m + matches) where n = text length, m = total pattern length.

**Key Insight:** Failure link of node v = longest proper suffix of the string at v that is also a prefix of some pattern (= a node in the trie). After building failure links, traverse text through the automaton — each state transition is O(1).

```cpp
// Build trie, then BFS to set failure links:
queue<int> q;
for (int c = 0; c < 26; c++) {
    if (ch[0][c]) { fail[ch[0][c]] = 0; q.push(ch[0][c]); }
}
while (!q.empty()) {
    int v = q.front(); q.pop();
    for (int c = 0; c < 26; c++) {
        if (ch[v][c]) { fail[ch[v][c]] = ch[fail[v]][c];
q.push(ch[v][c]); }
        else ch[v][c] = ch[fail[v]][c]; // shortcut
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/18_Aho_Corasick.cpp`

```cpp file="Tree/Exercises/18_Aho_Corasick.cpp"
```

### 20. 🗜️ Huffman Tree

**Category:** Specialized Trees | Type: Greedy / Coding

**Theory:** An optimal prefix-free binary tree for data compression. Greedy algorithm: repeatedly merge the two nodes with smallest frequencies into a new parent node. Result is a tree where frequent characters have shorter codes.

**Key Insight:** Uses a min-heap. The Huffman tree minimizes the total weighted path length = Σ(freq[i] × depth[i]). This is provably optimal for symbol-by-symbol prefix-free coding.

```cpp
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
for (int i = 0; i < n; i++) pq.push({freq[i], i});
while (pq.size() > 1) {
    auto [f1, l] = pq.top(); pq.pop();
    auto [f2, r] = pq.top(); pq.pop();
    int newNode = createNode(l, r);
    pq.push({f1+f2, newNode}); // merge two smallest
}
// root = pq.top().second
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/19_Huffman_Tree.cpp`

```cpp file="Tree/Exercises/19_Huffman_Tree.cpp"
```

## TREE PROPERTIES

### 21. 📏 Diameter of Tree

**Category:** Tree Properties | Type: Tree Algorithm

**Theory:** The longest path between any two nodes in a tree. Two classic approaches:

- Two BFS/DFS: From any node, find farthest node u. From u, find farthest node v. Path u→v is the diameter. ✅ O(n)
- Tree DP: For each node, diameter through it = longest + second longest child depth. O(n)

**Key Insight:** The two-BFS trick works because the farthest node from any node is always a diameter endpoint.

```cpp
// Two DFS approach
int farthest(int start) {
    fill(dist, dist+n, -1); dist[start] = 0;
    queue<int> q; q.push(start);
    int last = start;
    while (!q.empty()) { last = q.front(); q.pop();
        for (int u : adj[last]) if (dist[u]==-1) {
dist[u]=dist[last]+1; q.push(u); }
    }
    return last;
}
int u = farthest(0), v = farthest(u); // diameter = dist[v]
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/20_Tree_Diameter.cpp`

```cpp file="Tree/Exercises/20_Tree_Diameter.cpp"
```

### 22. 🔁 Tree Isomorphism

**Category:** Tree Properties | Type: Tree Algorithm

**Theory:** Determine if two trees have the same structure (ignoring node labels). Approach: compute a canonical hash/string for each tree by recursively hashing subtrees. Two trees are isomorphic iff their canonical forms match.

**Key Insight:** Root both trees at their centroids (for unrooted isomorphism). Recursively sort children's canonical strings and hash upward. If rooted: canonical(v) = sorted(canonical(children)) as a string.

```cpp
// Canonical form via string hashing
map<vector<int>, int> hashMap;
int canonical(int v, int p) {
    vector<int> childHashes;
    for (int u : adj[v]) if (u != p)
        childHashes.push_back(canonical(u, v));
    sort(childHashes.begin(), childHashes.end());
    if (!hashMap.count(childHashes))
        hashMap[childHashes] = hashMap.size();
    return hashMap[childHashes];
}
// isomorphic iff canonical(root1, -1) == canonical(root2, -1)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/21_Tree_Isomorphism.cpp`

```cpp file="Tree/Exercises/21_Tree_Isomorphism.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you test if two trees are the same up to renaming?**

For rooted trees give every node a canonical id: collect the ids of its children, sort them, and map this list to a number with a dictionary. Two subtrees are isomorphic exactly when their ids are equal. That is O(N log N). For trees without a root, use the centres or centroids as roots. There are at most two, so I compare one of the first tree with both of the second. Hashing each list is shorter to code but has a small chance of collisions.

### 23. 🧮 Tree DP

**Category:** Tree Properties | Type: DP Technique

**Theory:** Dynamic programming on tree structure. Define dp[v] = some value for the subtree rooted at v. Compute bottom-up (post-order): children's dp values are ready when processing parent.

**Classic problems:** Max Independent Set, Tree Knapsack, Min Vertex Cover, max path sum.

**Key Insight:** Tree DP has no "back edges" unlike graph DP — parent-child relationship gives a clear DAG structure. Rerooting technique allows computing dp for all roots in O(n).

```cpp
// Max Independent Set on Tree
int dp[N][2]; // dp[v][0] = max if v NOT taken, dp[v][1] = max if v taken
void dfs(int v, int p) {
    dp[v][0] = 0; dp[v][1] = 1; // 1 for taking v itself
    for (int u : adj[v]) { if (u == p) continue;
        dfs(u, v);
        dp[v][0] += max(dp[u][0], dp[u][1]); // v not taken → child free
        dp[v][1] += dp[u][0];                 // v taken → child NOT taken
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/22_Tree_DP_Max_Independent_Set.cpp`

```cpp file="Tree/Exercises/22_Tree_DP_Max_Independent_Set.cpp"
```

### 24. 🌐 Matrix Tree Theorem (Kirchhoff's)

**Category:** Tree Properties | Type: Algebraic Theory

**Theory:** The number of spanning trees of a graph equals any cofactor of its Laplacian matrix L = D - A (Degree matrix minus Adjacency matrix). Equivalently, it equals any eigenvalue product (excluding the zero eigenvalue) divided by n.

**Key Insight:** Delete any one row and column from L, then compute the determinant of the resulting (n-1)×(n-1) matrix = number of spanning trees. Uses Gaussian elimination → O(n³).

```cpp
// Build Laplacian matrix L
for (auto [u,v] : edges) {
    L[u][u]++; L[v][v]++;
    L[u][v]--; L[v][u]--;
}
// Delete last row & column → get (n-1)×(n-1) matrix M
// Answer = det(M) computed via Gaussian elimination
double det = 1;
for (int i = 0; i < n-1; i++) {
    // pivot and eliminate (standard Gaussian)
    det *= M[i][i];
}
```

🔢 For exact answers use modular arithmetic with Gaussian elimination over a prime field

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Tree/Exercises/23_Matrix_Tree_Theorem.cpp`

```cpp file="Tree/Exercises/23_Matrix_Tree_Theorem.cpp"
```

#### 🎤 Interview Q&A

**❓ What does Kirchhoff's matrix tree theorem say?**

Build the Laplacian matrix L = D − A, with degrees on the diagonal and −1 for each edge. Remove any one row and the same column; the determinant of the rest is the number of spanning trees. For the complete graph it gives Cayley's formula N^(N−2). The determinant is computed with Gaussian elimination in O(N³), usually modulo a prime, because the numbers are huge. With weights in place of 1, it gives the sum over all spanning trees of the product of their edge weights.

## ⚡ Cheat Sheet — Quick Reference Summary

| # | Algorithm | Time Complexity | Use When |
|---|---|---|---|
| 1 | DFS | O(n) | Subtree problems, ordering |
| 2 | BFS | O(n) | Level-order, shortest path |
| 3 | Euler Tour | O(n) pre | Flatten tree to array |
| 4 | Simple BST | O(h) avg | Ordered dynamic data |
| 5 | AVL/Red-Black | O(log n) | Self-balancing BST |
| 6 | Splay Tree | O(log n) amortized | Working set, Link-Cut base |
| 7 | Treap | O(log n) expected | Split/merge operations |
| 8 | Segment Tree | O(log n) | Range query + point update |
| 9 | Lazy Propagation | O(log n) | Range update + range query |
| 10 | Fenwick Tree | O(log n) | Prefix sums, simpler code |
| 11 | Persistent Seg Tree | O(log n) per ver | Historical/versioned queries |
| 12 | LCA | O(log n) query | Common ancestor, path dist |
| 13 | Binary Lifting | O(log n) query | k-th ancestor, foundation |
| 14 | HLD | O(log²n) | Path queries on tree |
| 15 | Centroid Decomp | O(n log n) | Counting paths with property |
| 16 | Link-Cut Tree | O(log n) amortized | Dynamic trees |
| 17 | Mo's on Trees | O((n+q)√n) | Offline path queries |
| 18 | Trie | O(L) | Prefix search, XOR |
| 19 | Aho-Corasick | O(n+m+match) | Multi-pattern matching |
| 20 | Huffman Tree | O(n log n) | Optimal compression |
| 21 | Diameter | O(n) | Longest path in tree |
| 22 | Tree Isomorphism | O(n log n) | Same structure check |
| 23 | Tree DP | O(n) | Subtree optimization |
| 24 | Matrix Tree Theorem | O(n³) | Count spanning trees |

