#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG  = 20;

vector<int> adj[MAXN];
int in_time[MAXN];          // entry time
int out_time[MAXN];         // exit time
int order[MAXN];            // order[i] = node at DFS position i
int node_val[MAXN];         // original node values
int flat_val[MAXN];         // flat_val[i] = value of node at position i

// ── Euler Tour (LCA via RMQ) ──
int euler_tour[2 * MAXN];   // size = 2*N-1
int depth_tour[2 * MAXN];
int first_occ[MAXN];        // first occurrence of node in euler_tour
int depth[MAXN];

// ── Sparse Table for RMQ ──
int sparse[2 * MAXN][LOG];  // sparse[i][k] = index of min in [i, i+2^k-1]
int log2_table[2 * MAXN];

// ── BIT (Fenwick Tree) for subtree queries ──
long long bit[MAXN];
int bit_n;

// ─────────────────────────────────────────────
// FENWICK TREE OPERATIONS
// ─────────────────────────────────────────────
void bit_update(int i, long long delta) {
    for (i++; i <= bit_n; i += i & (-i))  // convert to 1-indexed internally
        bit[i] += delta;
}

long long bit_query(int i) {               // prefix sum [0, i]
    long long sum = 0;
    for (i++; i > 0; i -= i & (-i))
        sum += bit[i];
    return sum;
}

long long bit_range_query(int l, int r) {  // sum [l, r]
    if (l > r) return 0;
    return bit_query(r) - (l > 0 ? bit_query(l - 1) : 0);
}

// ─────────────────────────────────────────────
// 1. DFS: COMPUTE IN/OUT TIMES (EULER TOUR)
//    Produces flat array for subtree queries
// ─────────────────────────────────────────────
int timer_subtree = 0;

void dfs_euler_subtree(int node, int par) {
    in_time[node]          = timer_subtree;
    order[timer_subtree]   = node;
    flat_val[timer_subtree] = node_val[node];  // map value to flat position
    timer_subtree++;

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        dfs_euler_subtree(neighbor, node);
    }

    out_time[node] = timer_subtree - 1;
}

// ─────────────────────────────────────────────
// 2. DFS: EULER TOUR FOR LCA (revisit-based)
//    euler_tour size = 2*N - 1
// ─────────────────────────────────────────────
int timer_lca = 0;

void dfs_euler_lca(int node, int par, int d) {
    depth[node]          = d;
    first_occ[node]      = timer_lca;
    euler_tour[timer_lca] = node;
    depth_tour[timer_lca] = d;
    timer_lca++;

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;

        dfs_euler_lca(neighbor, node, d + 1);

        // Revisit current node after returning from child
        euler_tour[timer_lca] = node;
        depth_tour[timer_lca] = d;
        timer_lca++;
    }
}

// ─────────────────────────────────────────────
// 3. SPARSE TABLE BUILD (for RMQ on depth_tour)
//    Query: index of minimum depth in range [l, r]
// ─────────────────────────────────────────────
void build_sparse_table(int euler_size) {
    // Precompute log2 table
    log2_table[1] = 0;
    for (int i = 2; i <= euler_size; i++)
        log2_table[i] = log2_table[i / 2] + 1;

    // Initialize sparse table with single elements
    for (int i = 0; i < euler_size; i++)
        sparse[i][0] = i;                  // store INDEX not value

    // Fill sparse table
    for (int k = 1; (1 << k) <= euler_size; k++) {
        for (int i = 0; i + (1 << k) - 1 < euler_size; i++) {
            int left  = sparse[i][k-1];
            int right = sparse[i + (1 << (k-1))][k-1];

            // Store index of minimum depth
            sparse[i][k] = (depth_tour[left] <= depth_tour[right])
                           ? left : right;
        }
    }
}

// RMQ: returns index of minimum in depth_tour[l..r]
int rmq(int l, int r) {
    int k    = log2_table[r - l + 1];
    int left  = sparse[l][k];
    int right = sparse[r - (1 << k) + 1][k];
    return (depth_tour[left] <= depth_tour[right]) ? left : right;
}

// LCA using Euler Tour + Sparse Table
int lca_euler(int u, int v) {
    int l = first_occ[u];
    int r = first_occ[v];
    if (l > r) swap(l, r);
    int idx = rmq(l, r);
    return euler_tour[idx];
}

// ─────────────────────────────────────────────
// 4. SUBTREE SUM QUERY + POINT UPDATE USING BIT
// ─────────────────────────────────────────────

// Initialize BIT with node values
void build_bit(int n) {
    bit_n = n;
    fill(bit, bit + n + 1, 0);
    for (int v = 0; v < n; v++)
        bit_update(in_time[v], node_val[v]);
}

// Point update: add delta to node v
void update_node(int v, long long delta) {
    bit_update(in_time[v], delta);
}

// Subtree sum query: sum of all values in subtree of v
long long query_subtree_sum(int v) {
    return bit_range_query(in_time[v], out_time[v]);
}

// ─────────────────────────────────────────────
// 5. SUBTREE QUERIES WITH SEGMENT TREE
//    Supports range update + range query
// ─────────────────────────────────────────────
long long seg[4 * MAXN], lazy[4 * MAXN];

void seg_build(int node, int l, int r) {
    lazy[node] = 0;
    if (l == r) {
        seg[node] = flat_val[l];
        return;
    }
    int mid = (l + r) / 2;
    seg_build(2*node,   l,     mid);
    seg_build(2*node+1, mid+1, r);
    seg[node] = seg[2*node] + seg[2*node+1];
}

void seg_push_down(int node, int l, int r) {
    if (lazy[node] == 0) return;
    int mid = (l + r) / 2;
    seg[2*node]   += lazy[node] * (mid - l + 1);
    lazy[2*node]  += lazy[node];
    seg[2*node+1] += lazy[node] * (r - mid);
    lazy[2*node+1]+= lazy[node];
    lazy[node] = 0;
}

void seg_range_update(int node, int l, int r, int ql, int qr, long long val) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        seg[node]  += val * (r - l + 1);
        lazy[node] += val;
        return;
    }
    seg_push_down(node, l, r);
    int mid = (l + r) / 2;
    seg_range_update(2*node,   l,     mid, ql, qr, val);
    seg_range_update(2*node+1, mid+1, r,   ql, qr, val);
    seg[node] = seg[2*node] + seg[2*node+1];
}

long long seg_range_query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return seg[node];
    seg_push_down(node, l, r);
    int mid = (l + r) / 2;
    return seg_range_query(2*node,   l,     mid, ql, qr)
         + seg_range_query(2*node+1, mid+1, r,   ql, qr);
}

// Subtree range update: add val to ALL nodes in subtree of v
void update_subtree(int v, long long val, int n) {
    seg_range_update(1, 0, n-1, in_time[v], out_time[v], val);
}

// Subtree sum query
long long query_subtree_seg(int v, int n) {
    return seg_range_query(1, 0, n-1, in_time[v], out_time[v]);
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed):
    //        0(val=1)
    //       / \
    //    1(2)  2(3)
    //   / \
    // 3(4)  4(5)
    int n = 5;
    node_val[0]=1; node_val[1]=2; node_val[2]=3;
    node_val[3]=4; node_val[4]=5;

    auto add_edge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    add_edge(0,1); add_edge(0,2);
    add_edge(1,3); add_edge(1,4);

    // ── Test 1: Euler Tour (in/out times) ──
    dfs_euler_subtree(0, -1);

    cout << "=== Euler Tour (in/out times) ===\n";
    cout << "Node | in | out\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << in_time[i]
             << " |  " << out_time[i] << "\n";

    cout << "\nFlat array (by in-time position):\n";
    cout << "Pos:  ";
    for (int i = 0; i < n; i++) cout << i << " ";
    cout << "\nNode: ";
    for (int i = 0; i < n; i++) cout << order[i] << " ";
    cout << "\n";

    // ── Test 2: BIT Subtree Sum Query ──
    build_bit(n);

    cout << "\n=== BIT Subtree Sum Queries ===\n";
    cout << "Sum of subtree(0) = "
         << query_subtree_sum(0) << "\n";  // Expected: 1+2+3+4+5=15
    cout << "Sum of subtree(1) = "
         << query_subtree_sum(1) << "\n";  // Expected: 2+4+5=11
    cout << "Sum of subtree(2) = "
         << query_subtree_sum(2) << "\n";  // Expected: 3

    // Point update: add 10 to node 3
    update_node(3, 10);
    cout << "\nAfter adding 10 to node 3:\n";
    cout << "Sum of subtree(0) = "
         << query_subtree_sum(0) << "\n";  // Expected: 25
    cout << "Sum of subtree(1) = "
         << query_subtree_sum(1) << "\n";  // Expected: 21

    // ── Test 3: Segment Tree with Range Update ──
    seg_build(1, 0, n-1);

    cout << "\n=== Segment Tree Subtree Queries ===\n";
    cout << "Sum of subtree(0) = "
         << query_subtree_seg(0, n) << "\n";  // Expected: 15
    cout << "Sum of subtree(1) = "
         << query_subtree_seg(1, n) << "\n";  // Expected: 11

    // Range update: add 3 to all nodes in subtree of 1
    update_subtree(1, 3, n);
    cout << "\nAfter adding 3 to all nodes in subtree(1):\n";
    cout << "Sum of subtree(0) = "
         << query_subtree_seg(0, n) << "\n";  // Expected: 15+9=24
    cout << "Sum of subtree(1) = "
         << query_subtree_seg(1, n) << "\n";  // Expected: 11+9=20

    // ── Test 4: LCA via Euler Tour + Sparse Table ──
    dfs_euler_lca(0, -1, 0);
    int euler_size = 2 * n - 1;
    build_sparse_table(euler_size);

    cout << "\n=== LCA via Euler Tour + Sparse Table ===\n";
    cout << "Euler tour: ";
    for (int i = 0; i < euler_size; i++)
        cout << euler_tour[i] << " ";
    cout << "\n";

    cout << "LCA(3, 4) = " << lca_euler(3, 4) << "\n";  // Expected: 1
    cout << "LCA(3, 2) = " << lca_euler(3, 2) << "\n";  // Expected: 0
    cout << "LCA(1, 2) = " << lca_euler(1, 2) << "\n";  // Expected: 0
    cout << "LCA(0, 3) = " << lca_euler(0, 3) << "\n";  // Expected: 0

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  DFS Euler Tour (in/out times):
    O(N) — each node visited once

  DFS Euler Tour (LCA revisit-based):
    O(N) — euler_tour size = 2*N-1

  Sparse Table Build:
    O(N log N) — filling sparse[i][k] for all i, k

  RMQ Query (Sparse Table):
    O(1) — direct lookup with precomputed log2

  LCA via Euler + Sparse Table:
    O(1) per query after O(N log N) preprocess
    Faster than Binary Lifting O(log N) per query

  BIT Point Update:       O(log N)
  BIT Prefix Query:       O(log N)
  BIT Range Query:        O(log N)
  BIT Subtree Sum Query:  O(log N)

  Segment Tree Build:            O(N)
  Segment Tree Range Update:     O(log N)
  Segment Tree Range Query:      O(log N)
  Segment Tree Subtree Update:   O(log N) ← via Euler tour mapping
  Segment Tree Subtree Query:    O(log N) ← via Euler tour mapping

SPACE COMPLEXITY:

  Euler Tour arrays (in/out/order/flat_val): O(N)
  Euler Tour LCA arrays (euler/depth/first_occ): O(N)
  Sparse Table:  O(N log N)
  BIT:           O(N)
  Segment Tree:  O(N)
  Recursion stack: O(H), worst O(N) for chain
  ─────────────────────────────────────────────────────────────────
*/
