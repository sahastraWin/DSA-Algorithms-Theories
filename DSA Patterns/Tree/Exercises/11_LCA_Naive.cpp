#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 11. LCA — LOWEST COMMON ANCESTOR (Naive DFS + Parent Array)
// ============================================================================
/*
INTUITION:
  LCA(u, v) = deepest node that is an ancestor of BOTH u and v.

  NAIVE O(n) per query:
    Find path from root to u, path from root to v.
    Compare from the root: last node where paths agree = LCA.

  OR equivalently: bring both nodes to the SAME DEPTH,
  then move both up together until they meet.

  ALGORITHM:
    1. Compute depth[] and parent[] for all nodes via BFS/DFS.
    2. For LCA(u, v):
       a. Make u and v same depth by lifting the deeper one.
       b. Move both up one step at a time until u == v.

  This naive version is O(n) per query. For competitive programming,
  use BINARY LIFTING (pattern 12) for O(log n) per query.

  Think: two people at different floors of a building taking stairs up.
  First equalize their floors (bring deeper one up), then move together
  until they reach the same floor = their LCA.
*/
struct LCA_Naive {
    int n;
    vector<int> parent, depth;
    vector<vector<int>> adj;

    LCA_Naive(int n) : n(n), parent(n, -1), depth(n, 0), adj(n) {}

    void addEdge(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }

    void dfs(int u, int par, int dep) {
        parent[u] = par; depth[u] = dep;
        for (int v : adj[u]) if (v != par) dfs(v, u, dep + 1);
    }

    void build(int root) { dfs(root, -1, 0); }

    int lca(int u, int v) {
        // Step 1: bring to same depth
        while (depth[u] > depth[v]) u = parent[u];
        while (depth[v] > depth[u]) v = parent[v];
        // Step 2: move together until they meet
        while (u != v) { u = parent[u]; v = parent[v]; }
        return u;
    }
};
/*
  Build: TC: O(n)
  Query: TC: O(n) worst case (path to root)
  SC: O(n)
*/

int main() {
    cout << "===== 11. LCA (NAIVE) =====\n";
    LCA_Naive lcaN(7);
    auto addLCA=[&](int u,int v){lcaN.addEdge(u,v);};
    addLCA(0,1);addLCA(0,2);addLCA(1,3);addLCA(1,4);addLCA(2,5);addLCA(2,6);
    lcaN.build(0);
    cout << "LCA(3,4)=" << lcaN.lca(3,4) << "\n"; // 1
    cout << "LCA(4,5)=" << lcaN.lca(4,5) << "\n"; // 0
    return 0;
}
