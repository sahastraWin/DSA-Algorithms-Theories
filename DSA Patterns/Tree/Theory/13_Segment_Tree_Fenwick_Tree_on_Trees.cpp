#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG  = 20;

// ─────────────────────────────────────────────
// TREE STRUCTURE
// ─────────────────────────────────────────────
vector<int> adj[MAXN];
int node_val[MAXN];
int n;

// ─────────────────────────────────────────────
// EULER TOUR ARRAYS
// ─────────────────────────────────────────────
int in_time[MAXN];
int out_time[MAXN];
int euler_order[MAXN];           // euler_order[pos] = node at that position
int timer_euler = 0;

// ─────────────────────────────────────────────
// HLD ARRAYS
// ─────────────────────────────────────────────
int parent_hld[MAXN];
int depth_hld[MAXN];
int subtree_sz[MAXN];
int heavy_child[MAXN];
int chain_head[MAXN];
int in_hld[MAXN];                // HLD flat array position
int hld_node_at[MAXN];          // hld_node_at[pos] = node at HLD position
int timer_hld = 0;

// Binary lifting for LCA
int up[MAXN][LOG];

// ─────────────────────────────────────────────
// FENWICK TREE (BIT)
// Supports: point update + prefix sum query
// ─────────────────────────────────────────────
struct BIT {
    int sz;
    vector<long long> tree;

    void init(int n) {
        sz = n;
        tree.assign(n + 1, 0);
    }

    void update(int i, long long delta) {  // 0-indexed
        for (i++; i <= sz; i += i & (-i))
            tree[i] += delta;
    }

    long long query(int i) {               // prefix sum [0,i]
        long long sum = 0;
        for (i++; i > 0; i -= i & (-i))
            sum += tree[i];
        return sum;
    }

    long long query(int l, int r) {        // range sum [l,r]
        if (l > r) return 0;
        return query(r) - (l > 0 ? query(l-1) : 0);
    }
} bit_euler, bit_hld;

// ─────────────────────────────────────────────
// SEGMENT TREE WITH LAZY PROPAGATION
// Supports: range update (add) + range sum query
// ─────────────────────────────────────────────
struct SegTree {
    int sz;
    vector<long long> seg, lazy;

    void init(int n) {
        sz = n;
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void build(vector<int>& arr, int node, int l, int r) {
        lazy[node] = 0;
        if (l == r) { seg[node] = arr[l]; return; }
        int mid = (l + r) / 2;
        build(arr, 2*node, l, mid);
        build(arr, 2*node+1, mid+1, r);
        seg[node] = seg[2*node] + seg[2*node+1];
    }

    void push_down(int node, int l, int r) {
        if (!lazy[node]) return;
        int mid = (l + r) / 2;
        seg[2*node]    += lazy[node] * (mid - l + 1);
        lazy[2*node]   += lazy[node];
        seg[2*node+1]  += lazy[node] * (r - mid);
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            seg[node]  += val * (r - l + 1);
            lazy[node] += val;
            return;
        }
        push_down(node, l, r);
        int mid = (l + r) / 2;
        update(2*node, l, mid, ql, qr, val);
        update(2*node+1, mid+1, r, ql, qr, val);
        seg[node] = seg[2*node] + seg[2*node+1];
    }

    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return seg[node];
        push_down(node, l, r);
        int mid = (l + r) / 2;
        return query(2*node, l, mid, ql, qr)
             + query(2*node+1, mid+1, r, ql, qr);
    }

    // Convenience wrappers
    void update(int l, int r, long long val) { update(1, 0, sz-1, l, r, val); }
    long long query(int l, int r)            { return query(1, 0, sz-1, l, r); }
} seg_euler, seg_hld;

// ─────────────────────────────────────────────
// DFS 1: Euler Tour (in/out times)
// ─────────────────────────────────────────────
void dfs_euler(int node, int par) {
    in_time[node]              = timer_euler;
    euler_order[timer_euler++] = node;

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        dfs_euler(neighbor, node);
    }

    out_time[node] = timer_euler - 1;
}

// ─────────────────────────────────────────────
// DFS 1: HLD — subtree sizes + heavy children
// ─────────────────────────────────────────────
void dfs_hld1(int node, int par, int d) {
    parent_hld[node] = par;
    depth_hld[node]  = d;
    subtree_sz[node] = 1;
    heavy_child[node] = -1;
    int max_sz = 0;

    // Binary lifting
    up[node][0] = (par == -1) ? node : par;
    for (int k = 1; k < LOG; k++)
        up[node][k] = up[up[node][k-1]][k-1];

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        dfs_hld1(neighbor, node, d + 1);
        subtree_sz[node] += subtree_sz[neighbor];
        if (subtree_sz[neighbor] > max_sz) {
            max_sz            = subtree_sz[neighbor];
            heavy_child[node] = neighbor;
        }
    }
}

// ─────────────────────────────────────────────
// DFS 2: HLD — assign positions + chain heads
// ─────────────────────────────────────────────
void dfs_hld2(int node, int par, int head) {
    chain_head[node]       = head;
    in_hld[node]           = timer_hld;
    hld_node_at[timer_hld] = node;
    timer_hld++;

    // Heavy child first → chain stays contiguous
    if (heavy_child[node] != -1)
        dfs_hld2(heavy_child[node], node, head);

    // Light children → new chains
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child[node]) continue;
        dfs_hld2(neighbor, node, neighbor);
    }
}

// ─────────────────────────────────────────────
// LCA VIA BINARY LIFTING
// ─────────────────────────────────────────────
int lca(int u, int v) {
    if (depth_hld[u] < depth_hld[v]) swap(u, v);
    int diff = depth_hld[u] - depth_hld[v];
    for (int k = 0; k < LOG; k++)
        if ((diff >> k) & 1) u = up[u][k];
    if (u == v) return u;
    for (int k = LOG-1; k >= 0; k--)
        if (up[u][k] != up[v][k]) { u = up[u][k]; v = up[v][k]; }
    return up[u][0];
}

// ─────────────────────────────────────────────
// TYPE 1: EULER TOUR + BIT
// Point update on node, subtree sum query
// ─────────────────────────────────────────────
void euler_bit_update(int node, long long delta) {
    bit_euler.update(in_time[node], delta);
}

long long euler_bit_subtree_query(int node) {
    return bit_euler.query(in_time[node], out_time[node]);
}

// ─────────────────────────────────────────────
// TYPE 2: EULER TOUR + SEGMENT TREE
// Range update on subtree, subtree sum query
// ─────────────────────────────────────────────
void euler_seg_subtree_update(int node, long long val) {
    seg_euler.update(in_time[node], out_time[node], val);
}

long long euler_seg_subtree_query(int node) {
    return seg_euler.query(in_time[node], out_time[node]);
}

// Check if u is ancestor of v (using Euler tour)
bool is_ancestor(int u, int v) {
    return in_time[u] <= in_time[v] && out_time[v] <= out_time[u];
}

// ─────────────────────────────────────────────
// TYPE 3: HLD + BIT
// Point update, path sum query
// ─────────────────────────────────────────────
void hld_bit_update(int node, long long delta) {
    bit_hld.update(in_hld[node], delta);
}

long long hld_bit_path_query(int u, int v) {
    long long result = 0;

    while (chain_head[u] != chain_head[v]) {
        if (depth_hld[chain_head[u]] < depth_hld[chain_head[v]])
            swap(u, v);
        result += bit_hld.query(in_hld[chain_head[u]], in_hld[u]);
        u = parent_hld[chain_head[u]];
    }

    if (depth_hld[u] > depth_hld[v]) swap(u, v);
    result += bit_hld.query(in_hld[u], in_hld[v]);
    return result;
}

// ─────────────────────────────────────────────
// TYPE 4: HLD + SEGMENT TREE
// Range update + range query on paths AND subtrees
// ─────────────────────────────────────────────
void hld_seg_path_update(int u, int v, long long val) {
    while (chain_head[u] != chain_head[v]) {
        if (depth_hld[chain_head[u]] < depth_hld[chain_head[v]])
            swap(u, v);
        seg_hld.update(in_hld[chain_head[u]], in_hld[u], val);
        u = parent_hld[chain_head[u]];
    }
    if (depth_hld[u] > depth_hld[v]) swap(u, v);
    seg_hld.update(in_hld[u], in_hld[v], val);
}

long long hld_seg_path_query(int u, int v) {
    long long result = 0;
    while (chain_head[u] != chain_head[v]) {
        if (depth_hld[chain_head[u]] < depth_hld[chain_head[v]])
            swap(u, v);
        result += seg_hld.query(in_hld[chain_head[u]], in_hld[u]);
        u = parent_hld[chain_head[u]];
    }
    if (depth_hld[u] > depth_hld[v]) swap(u, v);
    result += seg_hld.query(in_hld[u], in_hld[v]);
    return result;
}

// Subtree update via HLD (subtree = contiguous in HLD)
void hld_seg_subtree_update(int node, long long val) {
    seg_hld.update(in_hld[node], in_hld[node] + subtree_sz[node] - 1, val);
}

long long hld_seg_subtree_query(int node) {
    return seg_hld.query(in_hld[node], in_hld[node] + subtree_sz[node] - 1);
}

// ─────────────────────────────────────────────
// TYPE 5: MERGE SORT TREE ON EULER TOUR
// For kth smallest in subtree / count inversions
// ─────────────────────────────────────────────
struct MergeSortTree {
    int sz;
    vector<vector<int>> tree;

    void build(vector<int>& arr, int node, int l, int r) {
        tree[node] = {};
        if (l == r) { tree[node].push_back(arr[l]); return; }
        int mid = (l + r) / 2;
        build(arr, 2*node, l, mid);
        build(arr, 2*node+1, mid+1, r);
        // Merge sorted children
        merge(tree[2*node].begin(),   tree[2*node].end(),
              tree[2*node+1].begin(), tree[2*node+1].end(),
              back_inserter(tree[node]));
    }

    void init(vector<int>& arr) {
        sz = arr.size();
        tree.resize(4 * sz);
        build(arr, 1, 0, sz-1);
    }

    // Count elements <= val in range [ql, qr]
    int count_leq(int node, int l, int r, int ql, int qr, int val) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr)
            return upper_bound(tree[node].begin(), tree[node].end(), val)
                   - tree[node].begin();
        int mid = (l + r) / 2;
        return count_leq(2*node,   l,   mid, ql, qr, val)
             + count_leq(2*node+1, mid+1, r, ql, qr, val);
    }

    int count_leq(int l, int r, int val) {
        return count_leq(1, 0, sz-1, l, r, val);
    }

    // Kth smallest in range [ql, qr] — binary search on value
    int kth_smallest(int ql, int qr, int k) {
        int lo = INT_MIN, hi = INT_MAX;
        // Collect all unique values for binary search bounds
        // Simplified: use coordinate compression in practice
        // Here: binary search on answer
        vector<int>& root_vals = tree[1];
        lo = root_vals.front();
        hi = root_vals.back();
        while (lo < hi) {
            int mid = lo + (long long)(hi - lo) / 2;
            if (count_leq(ql, qr, mid) >= k) hi = mid;
            else                              lo = mid + 1;
        }
        return lo;
    }
} mst;

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed):
    //        0(val=3)
    //       / \
    //      1(1) 2(4)
    //     / \     \
    //   3(1)  4(5)  5(9)
    n = 6;
    node_val[0]=3; node_val[1]=1; node_val[2]=4;
    node_val[3]=1; node_val[4]=5; node_val[5]=9;

    auto add_edge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    add_edge(0,1); add_edge(0,2);
    add_edge(1,3); add_edge(1,4);
    add_edge(2,5);

    // ── Preprocess ──
    dfs_euler(0, -1);
    dfs_hld1(0, -1, 0);
    dfs_hld2(0, -1, 0);

    cout << "=== Euler Tour ===\n";
    cout << "Node | in | out\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  | " << in_time[i]
             << "  |  " << out_time[i] << "\n";

    cout << "\n=== HLD Positions ===\n";
    cout << "Node | HLD_pos | ChainHead | SubtreeSize\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |    " << in_hld[i]
             << "    |     " << chain_head[i]
             << "     |     " << subtree_sz[i] << "\n";

    // Build flat arrays
    vector<int> euler_flat(n), hld_flat(n);
    for (int i = 0; i < n; i++) euler_flat[in_time[i]] = node_val[i];
    for (int i = 0; i < n; i++) hld_flat[in_hld[i]]   = node_val[i];

    // ── Test 1: Euler Tour + BIT ──
    bit_euler.init(n);
    for (int i = 0; i < n; i++)
        bit_euler.update(in_time[i], node_val[i]);

    cout << "\n=== Euler Tour + BIT ===\n";
    cout << "Subtree sum(0) = " << euler_bit_subtree_query(0) << "\n"; // 3+1+4+1+5+9=23
    cout << "Subtree sum(1) = " << euler_bit_subtree_query(1) << "\n"; // 1+1+5=7
    cout << "Subtree sum(2) = " << euler_bit_subtree_query(2) << "\n"; // 4+9=13

    // Point update: add 10 to node 3
    euler_bit_update(3, 10);
    cout << "After +10 to node 3:\n";
    cout << "Subtree sum(1) = " << euler_bit_subtree_query(1) << "\n"; // 7+10=17

    // ── Test 2: Euler Tour + Seg Tree ──
    seg_euler.init(n);
    seg_euler.build(euler_flat, 1, 0, n-1);

    cout << "\n=== Euler Tour + Segment Tree ===\n";
    cout << "Subtree sum(0) = " << euler_seg_subtree_query(0) << "\n"; // 23
    cout << "Subtree sum(1) = " << euler_seg_subtree_query(1) << "\n"; // 7

    // Range update: add 3 to all nodes in subtree of 1
    euler_seg_subtree_update(1, 3);
    cout << "After +3 to subtree(1):\n";
    cout << "Subtree sum(0) = " << euler_seg_subtree_query(0) << "\n"; // 23+9=32
    cout << "Subtree sum(1) = " << euler_seg_subtree_query(1) << "\n"; // 7+9=16

    // ── Test 3: HLD + BIT ──
    bit_hld.init(n);
    for (int i = 0; i < n; i++)
        bit_hld.update(in_hld[i], node_val[i]);

    cout << "\n=== HLD + BIT ===\n";
    cout << "Path sum(3→5) = " << hld_bit_path_query(3, 5) << "\n";
    // Path: 3→1→0→2→5 = 1+1+3+4+9 = 18

    cout << "Path sum(3→4) = " << hld_bit_path_query(3, 4) << "\n";
    // Path: 3→1→4 = 1+1+5 = 7

    // Point update
    hld_bit_update(0, 10);
    cout << "After +10 to node 0:\n";
    cout << "Path sum(3→5) = " << hld_bit_path_query(3, 5) << "\n"; // 18+10=28

    // ── Test 4: HLD + Seg Tree ──
    seg_hld.init(n);
    seg_hld.build(hld_flat, 1, 0, n-1);

    cout << "\n=== HLD + Segment Tree ===\n";
    cout << "Path sum(3→5) = " << hld_seg_path_query(3, 5) << "\n";   // 18
    cout << "Path sum(0→5) = " << hld_seg_path_query(0, 5) << "\n";   // 3+4+9=16

    // Path update: add 5 to all nodes on path 3→5
    hld_seg_path_update(3, 5, 5);
    cout << "After +5 to path(3→5):\n";
    cout << "Path sum(3→5) = " << hld_seg_path_query(3, 5) << "\n";   // 18+25=43

    // Subtree query via HLD
    cout << "\nSubtree sum(1) via HLD = "
         << hld_seg_subtree_query(1) << "\n";  // 1+1+5=7 (original, no path update overlap)

    // ── Test 5: Merge Sort Tree on Euler Tour ──
    cout << "\n=== Merge Sort Tree (Kth Smallest in Subtree) ===\n";
    vector<int> euler_vals(n);
    for (int i = 0; i < n; i++) euler_vals[in_time[i]] = node_val[i];

    mst.init(euler_vals);

    // Kth smallest in subtree of node 0 (all nodes)
    cout << "2nd smallest in subtree(0) = "
         << mst.kth_smallest(in_time[0], out_time[0], 2) << "\n"; // 3
    cout << "1st smallest in subtree(1) = "
         << mst.kth_smallest(in_time[1], out_time[1], 1) << "\n"; // 1

    // Count elements <= 4 in subtree of node 0
    cout << "Count <= 4 in subtree(0) = "
         << mst.count_leq(in_time[0], out_time[0], 4) << "\n"; // 3,1,4,1 → 4 elements

    // LCA check
    cout << "\n=== LCA ===\n";
    cout << "LCA(3,5) = " << lca(3,5) << "\n"; // Expected: 0
    cout << "LCA(3,4) = " << lca(3,4) << "\n"; // Expected: 1
    cout << "LCA(2,5) = " << lca(2,5) << "\n"; // Expected: 2

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Preprocessing:
    Euler Tour DFS:              O(N)
    HLD DFS1 + DFS2:             O(N)
    Binary Lifting:              O(N log N)
    BIT build:                   O(N log N)
    Segment Tree build:          O(N)
    Merge Sort Tree build:       O(N log N)

  Euler Tour + BIT:
    Point update:                O(log N)
    Subtree sum query:           O(log N)

  Euler Tour + Segment Tree:
    Subtree range update:        O(log N)
    Subtree sum query:           O(log N)

  HLD + BIT:
    Point update:                O(log N)
    Path sum query:              O(log²N)  [O(log N) chains × O(log N) BIT]

  HLD + Segment Tree:
    Path range update:           O(log²N)
    Path sum query:              O(log²N)
    Subtree update:              O(log N)  [single contiguous range]
    Subtree query:               O(log N)

  Merge Sort Tree:
    Build:                       O(N log N) time, O(N log N) space
    Count ≤ val in range:        O(log²N)
    Kth smallest in range:       O(log³N)  [binary search × log²N count]
    No updates supported

SPACE COMPLEXITY:

  Euler Tour arrays:             O(N)
  HLD arrays:                    O(N)
  Binary Lifting:                O(N log N)
  BIT:                           O(N)
  Segment Tree:                  O(N)
  Merge Sort Tree:               O(N log N)
  Recursion stack:               O(H) = O(N) worst, O(log N) balanced

SUMMARY TABLE:
  Operation              BIT          Segment Tree

─────────────────────────────────────────────────
  Point update           O(log N)     O(log N)
  Range update           ✗            O(log N) with lazy
  Subtree query          O(log N)     O(log N)
  Path query             O(log²N)     O(log²N)
  Kth smallest           ✗            O(log³N) with merge sort
  Space                  O(N)         O(N)
  ─────────────────────────────────────────────────────────────────
*/
