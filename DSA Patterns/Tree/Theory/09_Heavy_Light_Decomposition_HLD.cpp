#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN];
int parent_node[MAXN];
int depth[MAXN];
int subtree_size[MAXN];
int heavy_child[MAXN];
int chain_head[MAXN];
int in_hld[MAXN];               // position of node in HLD flat array
int node_at[MAXN];              // node_at[pos] = node at HLD position pos
int node_val[MAXN];             // original node values
int timer_hld = 0;

// ─────────────────────────────────────────────
// SEGMENT TREE (supports range update + range query)
// ─────────────────────────────────────────────
long long seg[4 * MAXN];
long long lazy_seg[4 * MAXN];

void seg_build(int node, int l, int r) {
    lazy_seg[node] = 0;
    if (l == r) {
        seg[node] = node_val[node_at[l]];
        return;
    }
    int mid = (l + r) / 2;
    seg_build(2*node,   l,     mid);
    seg_build(2*node+1, mid+1, r);
    seg[node] = seg[2*node] + seg[2*node+1];
}

void seg_push_down(int node, int l, int r) {
    if (lazy_seg[node] == 0) return;
    int mid = (l + r) / 2;
    seg[2*node]    += lazy_seg[node] * (mid - l + 1);
    lazy_seg[2*node]    += lazy_seg[node];
    seg[2*node+1]  += lazy_seg[node] * (r - mid);
    lazy_seg[2*node+1]  += lazy_seg[node];
    lazy_seg[node] = 0;
}

void seg_update(int node, int l, int r, int ql, int qr, long long val) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        seg[node]      += val * (r - l + 1);
        lazy_seg[node] += val;
        return;
    }
    seg_push_down(node, l, r);
    int mid = (l + r) / 2;
    seg_update(2*node,   l,     mid, ql, qr, val);
    seg_update(2*node+1, mid+1, r,   ql, qr, val);
    seg[node] = seg[2*node] + seg[2*node+1];
}

long long seg_query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return seg[node];
    seg_push_down(node, l, r);
    int mid = (l + r) / 2;
    return seg_query(2*node,   l,     mid, ql, qr)
         + seg_query(2*node+1, mid+1, r,   ql, qr);
}

// ─────────────────────────────────────────────
// HLD DFS 1: subtree sizes + heavy child
// ─────────────────────────────────────────────
void dfs1(int node, int par, int d) {
    parent_node[node]  = par;
    depth[node]        = d;
    subtree_size[node] = 1;
    heavy_child[node]  = -1;
    int max_size = 0;

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        dfs1(neighbor, node, d + 1);
        subtree_size[node] += subtree_size[neighbor];
        if (subtree_size[neighbor] > max_size) {
            max_size          = subtree_size[neighbor];
            heavy_child[node] = neighbor;
        }
    }
}

// ─────────────────────────────────────────────
// HLD DFS 2: assign positions + chain heads
// Always visit heavy child FIRST to keep chain contiguous
// ─────────────────────────────────────────────
void dfs2(int node, int par, int head) {
    chain_head[node]    = head;
    in_hld[node]        = timer_hld;
    node_at[timer_hld]  = node;
    timer_hld++;

    // Visit heavy child first — extends current chain
    if (heavy_child[node] != -1)
        dfs2(heavy_child[node], node, head);

    // Visit light children — each starts a NEW chain
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child[node]) continue;
        dfs2(neighbor, node, neighbor);  // neighbor is head of its own chain
    }
}

// ─────────────────────────────────────────────
// HLD PATH QUERY: sum on path u → v
// ─────────────────────────────────────────────
long long hld_path_query(int u, int v, int n) {
    long long result = 0;

    while (chain_head[u] != chain_head[v]) {
        // Always process the node whose chain head is DEEPER
        if (depth[chain_head[u]] < depth[chain_head[v]])
            swap(u, v);

        // Query from chain_head[u] to u (contiguous range in HLD array)
        result += seg_query(1, 0, n-1, in_hld[chain_head[u]], in_hld[u]);

        // Jump to parent of chain head (cross a light edge upward)
        u = parent_node[chain_head[u]];
    }

    // u and v are now on the same chain
    // Query between them (shallower to deeper)
    if (depth[u] > depth[v]) swap(u, v);
    result += seg_query(1, 0, n-1, in_hld[u], in_hld[v]);

    return result;
}

// ─────────────────────────────────────────────
// HLD PATH UPDATE: add val to all nodes on path u → v
// ─────────────────────────────────────────────
void hld_path_update(int u, int v, long long val, int n) {
    while (chain_head[u] != chain_head[v]) {
        if (depth[chain_head[u]] < depth[chain_head[v]])
            swap(u, v);

        seg_update(1, 0, n-1, in_hld[chain_head[u]], in_hld[u], val);
        u = parent_node[chain_head[u]];
    }

    if (depth[u] > depth[v]) swap(u, v);
    seg_update(1, 0, n-1, in_hld[u], in_hld[v], val);
}

// ─────────────────────────────────────────────
// HLD SUBTREE QUERY: sum of subtree of v
// (Euler tour property preserved in HLD ordering)
// ─────────────────────────────────────────────
long long hld_subtree_query(int v, int n) {
    // Subtree of v = [in_hld[v], in_hld[v] + subtree_size[v] - 1]
    return seg_query(1, 0, n-1,
                     in_hld[v],
                     in_hld[v] + subtree_size[v] - 1);
}

void hld_subtree_update(int v, long long val, int n) {
    seg_update(1, 0, n-1,
               in_hld[v],
               in_hld[v] + subtree_size[v] - 1,
               val);
}

// ─────────────────────────────────────────────
// HLD LCA: get LCA using chain head jumps
// ─────────────────────────────────────────────
int hld_lca(int u, int v) {
    while (chain_head[u] != chain_head[v]) {
        if (depth[chain_head[u]] < depth[chain_head[v]])
            swap(u, v);
        u = parent_node[chain_head[u]];
    }
    return (depth[u] < depth[v]) ? u : v;
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed):
    //          0(val=1)
    //        /         \
    //      1(val=2)     2(val=3)
    //     /    \           \
    //   3(4)   4(5)        5(6)
    //   /       \
    // 6(7)      7(8)
    //  /
    // 8(9)
    int n = 9;
    for (int i = 0; i < n; i++) node_val[i] = i + 1;

    auto add_edge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    add_edge(0,1); add_edge(0,2);
    add_edge(1,3); add_edge(1,4);
    add_edge(2,5);
    add_edge(3,6);
    add_edge(4,7);
    add_edge(6,8);

    // ── Preprocess HLD ──
    dfs1(0, -1, 0);
    dfs2(0, -1, 0);
    seg_build(1, 0, n-1);

    // ── Print HLD structure ──
    cout << "=== HLD Structure ===\n";
    cout << "Node | Depth | SubtreeSize | HeavyChild | ChainHead | HLD_pos\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << i
             << "  |   " << depth[i]
             << "   |      " << subtree_size[i]
             << "       |     " << heavy_child[i]
             << "      |     " << chain_head[i]
             << "     |    " << in_hld[i] << "\n";
    }

    cout << "\nHLD flat array:\n";
    cout << "pos:  ";
    for (int i = 0; i < n; i++) cout << i << " ";
    cout << "\nnode: ";
    for (int i = 0; i < n; i++) cout << node_at[i] << " ";
    cout << "\n";

    // ── Test: Path Queries ──
    cout << "\n=== Path Sum Queries ===\n";
    cout << "Path sum (0→8): " << hld_path_query(0, 8, n) << "\n";
    // Path: 0→1→3→6→8, values: 1+2+4+7+9 = 23
    cout << "Path sum (8→5): " << hld_path_query(8, 5, n) << "\n";
    // Path: 8→6→3→1→0→2→5, values: 9+7+4+2+1+3+6 = 32

    // ── Test: Path Update ──
    hld_path_update(0, 8, 10, n);  // add 10 to all nodes on path 0→8
    cout << "\nAfter adding 10 to path (0→8):\n";
    cout << "Path sum (0→8): " << hld_path_query(0, 8, n) << "\n";
    // 5 nodes on path each +10: 23 + 50 = 73

    // ── Test: Subtree Query ──
    cout << "\n=== Subtree Queries ===\n";
    // Rebuild for clean test
    timer_hld = 0;
    fill(seg, seg + 4*n, 0);
    fill(lazy_seg, lazy_seg + 4*n, 0);
    dfs1(0, -1, 0);
    dfs2(0, -1, 0);
    seg_build(1, 0, n-1);

    cout << "Subtree sum (0): " << hld_subtree_query(0, n) << "\n";  // 1+2+..+9=45
    cout << "Subtree sum (1): " << hld_subtree_query(1, n) << "\n";  // 2+4+5+7+8+9=35
    cout << "Subtree sum (3): " << hld_subtree_query(3, n) << "\n";  // 4+7+9=20

    // ── Test: LCA via HLD ──
    cout << "\n=== LCA via HLD ===\n";
    cout << "LCA(8, 5) = " << hld_lca(8, 5) << "\n";  // Expected: 0
    cout << "LCA(8, 7) = " << hld_lca(8, 7) << "\n";  // Expected: 1
    cout << "LCA(6, 4) = " << hld_lca(6, 4) << "\n";  // Expected: 1

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  HLD Preprocessing:
    DFS 1 (subtree sizes + heavy child): O(N)
    DFS 2 (positions + chain heads):     O(N)
    Segment Tree build:                  O(N)
    Total preprocess:                    O(N)

  Path Query (sum/max on path u→v):
    At most O(log N) chain switches (light edges crossed)
    Each chain switch = 1 segment tree query = O(log N)
    Total per query: O(log²N)

  Path Update (add val to all nodes on path):
    Same as query: O(log²N)

  Subtree Query:
    Single segment tree range query: O(log N)

  Subtree Update:
    Single segment tree range update: O(log N)

  LCA via HLD:
    O(log N) — at most log N chain jumps, O(1) per jump

SPACE COMPLEXITY:

  HLD arrays (parent, depth, size, heavy, head, in, at): O(N)
  Segment Tree: O(N)
  Adjacency list: O(N)
  Recursion stack: O(H), worst O(N) for chain tree
  Total: O(N)

NOTE ON log²N vs log N:
  log²N = O(log N chain jumps) × O(log N seg tree per jump)
  For N=10^5: log²N ≈ 17² ≈ 289 operations per query
  Fast enough for most competitive programming constraints
  If needed, Euler Tour + Sparse Table gives O(log N) per query
  but cannot handle updates
  ─────────────────────────────────────────────────────────────────
*/
