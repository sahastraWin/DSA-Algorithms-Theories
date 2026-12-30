#include <bits/stdc++.h>
using namespace std;

const int MAXN  = 100005;
const int LOG   = 20;      // 2^20 > 10^6, safe for N up to 10^6

vector<int> adj[MAXN];
int depth[MAXN];
int up[MAXN][LOG];         // up[v][k] = 2^k-th ancestor of v
bool visited[MAXN];        // for Tarjan's

// ─────────────────────────────────────────────
// 1. NAIVE LCA — O(N) per query
//    Good for: single query, small N, understanding
// ─────────────────────────────────────────────
int parent_naive[MAXN];

void dfs_naive(int node, int par, int d) {
    parent_naive[node] = par;
    depth[node]        = d;
    for (int neighbor : adj[node]) {
        if (neighbor != par)
            dfs_naive(neighbor, node, d + 1);
    }
}

int lca_naive(int u, int v) {
    // Step 1: bring deeper node up to same depth
    while (depth[u] > depth[v]) u = parent_naive[u];
    while (depth[v] > depth[u]) v = parent_naive[v];

    // Step 2: move both up until they meet
    while (u != v) {
        u = parent_naive[u];
        v = parent_naive[v];
    }
    return u;
}

// ─────────────────────────────────────────────
// 2. BINARY LIFTING LCA
//    Preprocess: O(N log N) time, O(N log N) space
//    Query:      O(log N) per query
// ─────────────────────────────────────────────

// DFS to fill depth[] and up[][0] (direct parent)
void dfs_lifting(int node, int par, int d) {
    depth[node]  = d;
    up[node][0]  = par;    // direct parent

    // Fill sparse table for this node
    for (int k = 1; k < LOG; k++) {
        if (up[node][k-1] != -1)
            up[node][k] = up[up[node][k-1]][k-1];
        else
            up[node][k] = -1;  // sentinel: no ancestor exists
    }

    for (int neighbor : adj[node]) {
        if (neighbor != par)
            dfs_lifting(neighbor, node, d + 1);
    }
}

void preprocess(int root, int n) {
    // Initialize all ancestors to -1 (no ancestor)
    for (int i = 0; i < n; i++)
        for (int k = 0; k < LOG; k++)
            up[i][k] = -1;

    dfs_lifting(root, -1, 0);
}

int lca_lifting(int u, int v) {
    // Step 1: bring deeper node to same depth as shallower
    if (depth[u] < depth[v]) swap(u, v);

    int diff = depth[u] - depth[v];

    // Lift u by 'diff' using binary jumps
    for (int k = 0; k < LOG; k++) {
        if ((diff >> k) & 1) {          // if k-th bit of diff is set
            u = up[u][k];
        }
    }

    // Step 2: if now equal, one was ancestor of other
    if (u == v) return u;

    // Step 3: lift both until just below LCA
    for (int k = LOG - 1; k >= 0; k--) {
        if (up[u][k] != up[v][k]) {     // ancestors differ → safe to jump
            u = up[u][k];
            v = up[v][k];
        }
    }

    // Now u and v are children of LCA
    return up[u][0];
}

// ─────────────────────────────────────────────
// DISTANCE BETWEEN TWO NODES USING LCA
// ─────────────────────────────────────────────
int dist(int u, int v) {
    int l = lca_lifting(u, v);
    return depth[u] + depth[v] - 2 * depth[l];
}

// ─────────────────────────────────────────────
// KTH ANCESTOR OF A NODE — direct use of up table
// ─────────────────────────────────────────────
int kth_ancestor(int node, int k) {
    for (int i = 0; i < LOG; i++) {
        if ((k >> i) & 1) {
            node = up[node][i];
            if (node == -1) return -1;  // k > depth of node
        }
    }
    return node;
}

// ─────────────────────────────────────────────
// 3. TARJAN'S OFFLINE LCA — O(N + Q) total
//    All queries must be known before DFS starts
// ─────────────────────────────────────────────

// DSU for Tarjan's
int dsu_parent[MAXN];
int ancestor[MAXN];      // ancestor[find(v)] = LCA representative

int dsu_find(int x) {
    if (dsu_parent[x] != x)
        dsu_parent[x] = dsu_find(dsu_parent[x]);  // path compression
    return dsu_parent[x];
}

void dsu_union(int x, int y) {
    dsu_parent[dsu_find(x)] = dsu_find(y);
}

vector<pair<int,int>> queries[MAXN];  // queries[u] = {(v, query_index)}
int lca_answer[MAXN];                  // answers indexed by query index

void dfs_tarjan(int node, int par) {
    dsu_parent[node] = node;            // make_set
    ancestor[node]   = node;

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        dfs_tarjan(neighbor, node);

        dsu_union(node, neighbor);      // merge child into current
        ancestor[dsu_find(node)] = node;
    }

    visited[node] = true;

    // Answer all queries involving this node
    for (auto [v, query_idx] : queries[node]) {
        if (visited[v]) {
            lca_answer[query_idx] = ancestor[dsu_find(v)];
        }
    }
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed, rooted at 0):
    //        0
    //       / \
    //      1   2
    //     / \   \
    //    3   4   5
    //       / \
    //      6   7
    int n = 8;
    auto add_edge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3); add_edge(1, 4);
    add_edge(2, 5);
    add_edge(4, 6); add_edge(4, 7);

    // ── Test 1: Naive LCA ──
    dfs_naive(0, -1, 0);
    cout << "=== Naive LCA ===\n";
    cout << "LCA(6, 3) = " << lca_naive(6, 3) << "\n";  // Expected: 1
    cout << "LCA(6, 5) = " << lca_naive(6, 5) << "\n";  // Expected: 0
    cout << "LCA(6, 7) = " << lca_naive(6, 7) << "\n";  // Expected: 4
    cout << "LCA(1, 4) = " << lca_naive(1, 4) << "\n";  // Expected: 1

    // ── Test 2: Binary Lifting LCA ──
    preprocess(0, n);
    cout << "\n=== Binary Lifting LCA ===\n";
    cout << "LCA(6, 3) = " << lca_lifting(6, 3) << "\n";  // Expected: 1
    cout << "LCA(6, 5) = " << lca_lifting(6, 5) << "\n";  // Expected: 0
    cout << "LCA(6, 7) = " << lca_lifting(6, 7) << "\n";  // Expected: 4
    cout << "LCA(1, 4) = " << lca_lifting(1, 4) << "\n";  // Expected: 1

    // ── Test 3: Distance between nodes ──
    cout << "\n=== Distances ===\n";
    cout << "dist(6, 7) = " << dist(6, 7) << "\n";  // Expected: 2
    cout << "dist(3, 7) = " << dist(3, 7) << "\n";  // Expected: 4
    cout << "dist(6, 5) = " << dist(6, 5) << "\n";  // Expected: 5

    // ── Test 4: Kth ancestor ──
    cout << "\n=== Kth Ancestor ===\n";
    cout << "1st ancestor of 6 = " << kth_ancestor(6, 1) << "\n";  // Expected: 4
    cout << "2nd ancestor of 6 = " << kth_ancestor(6, 2) << "\n";  // Expected: 1
    cout << "3rd ancestor of 6 = " << kth_ancestor(6, 3) << "\n";  // Expected: 0
    cout << "4th ancestor of 6 = " << kth_ancestor(6, 4) << "\n";  // Expected: -1

    // ── Test 5: Tarjan's Offline LCA ──
    // Reset visited
    fill(visited, visited + n, false);

    // Register queries: {u, v, query_index}
    vector<pair<int,int>> query_list = {{6,3}, {6,5}, {6,7}, {1,4}};
    for (int i = 0; i < (int)query_list.size(); i++) {
        auto [u, v] = query_list[i];
        queries[u].push_back({v, i});
        queries[v].push_back({u, i});
    }

    dfs_tarjan(0, -1);

    cout << "\n=== Tarjan Offline LCA ===\n";
    cout << "LCA(6, 3) = " << lca_answer[0] << "\n";  // Expected: 1
    cout << "LCA(6, 5) = " << lca_answer[1] << "\n";  // Expected: 0
    cout << "LCA(6, 7) = " << lca_answer[2] << "\n";  // Expected: 4
    cout << "LCA(1, 4) = " << lca_answer[3] << "\n";  // Expected: 1

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Naive LCA:
    DFS preprocess:  O(N)
    Per query:       O(N) — walking up from both nodes to root
    Q queries total: O(N * Q)

  Binary Lifting:
    Preprocess DFS:  O(N log N) — fill up[v][k] for all v, k
    Per query:       O(log N)   — at most LOG jumps
    Q queries total: O(N log N + Q log N)

  Kth Ancestor:
    O(log N) per query — same binary jump idea

  Tarjan's Offline LCA:
    DFS:             O(N)
    DSU operations:  O(N * alpha(N)) ≈ O(N) with path compression
    Q queries total: O(N + Q) — each query answered in O(alpha(N))
    BEST when Q is very large and all queries known upfront

SPACE COMPLEXITY:

  Naive LCA:
    O(N) — parent[] and depth[] arrays
    O(H) — recursion stack

  Binary Lifting:
    O(N log N) — up[MAXN][LOG] table
    O(H)       — recursion stack during preprocess

  Tarjan's Offline LCA:
    O(N + Q) — DSU arrays + query lists
    O(H)     — recursion stack during DFS

─────────────────────────────────────────────────────────────────
*/
