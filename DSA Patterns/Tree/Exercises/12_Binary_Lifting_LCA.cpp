#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 12. BINARY LIFTING — Fast LCA & Ancestor Queries
// ============================================================================
/*
INTUITION:
  Binary Lifting precomputes: up[v][j] = 2^j-th ancestor of v.
  This lets us jump 2^j levels up in a single step.

  PRECOMPUTE:
    up[v][0] = parent of v.
    up[v][j] = up[up[v][j-1]][j-1]   (2^j = 2^(j-1) + 2^(j-1))
    "The 2^j-th ancestor of v = the 2^(j-1)-th ancestor of the 2^(j-1)-th ancestor."

  LCA QUERY in O(log n):
    1. Bring both nodes to SAME DEPTH using binary representation of depth difference.
       (e.g., diff = 5 = 101₂ → jump 4 steps, then 1 step)
    2. If they're the same → return.
    3. Binary search for the highest j where up[u][j] ≠ up[v][j].
       After the loop, up[u][0] = up[v][0] = LCA.

  Think: instead of climbing stairs one step at a time, use an ELEVATOR
  that goes up in powers of 2: 1 floor, 2 floors, 4 floors, 8 floors...
  You combine these jumps (like binary representation) to reach any floor
  in O(log n) jumps — exactly like binary search.
*/
struct BinaryLifting
{
    int n, LOG;
    vector<vector<int>> up;
    vector<int> depth;
    vector<vector<int>> adj;

    BinaryLifting(int n) : n(n), LOG(17), up(n, vector<int>(17, -1)),
                           depth(n, 0), adj(n) {}

    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int par, int dep)
    {
        up[u][0] = (par == -1) ? u : par; // parent (root's parent = itself)
        depth[u] = dep;
        for (int j = 1; j < LOG; j++)
            up[u][j] = up[up[u][j - 1]][j - 1]; // 2^j-th ancestor
        for (int v : adj[u])
            if (v != par)
                dfs(v, u, dep + 1);
    }

    void build(int root) { dfs(root, -1, 0); }

    int liftUp(int v, int steps)
    { // lift v up 'steps' levels
        for (int j = 0; j < LOG; j++)
            if ((steps >> j) & 1)
                v = up[v][j];
        return v;
    }

    int lca(int u, int v)
    {
        if (depth[u] < depth[v])
            swap(u, v);
        u = liftUp(u, depth[u] - depth[v]); // equalize depths
        if (u == v)
            return u;
        for (int j = LOG - 1; j >= 0; j--)
            if (up[u][j] != up[v][j])
            {
                u = up[u][j];
                v = up[v][j];
            }
        return up[u][0]; // parent of current u (and v) = LCA
    }

    int kthAncestor(int v, int k) { return liftUp(v, k); }
};
/*
  Build: TC: O(n log n), SC: O(n log n)
  LCA Query: TC: O(log n), SC: O(1)
  K-th Ancestor: TC: O(log n), SC: O(1)
*/

int main()
{
    cout << "===== 12. BINARY LIFTING =====\n";
    BinaryLifting bl(7);
    auto addBL = [&](int u, int v)
    { bl.addEdge(u, v); };
    addBL(0, 1);
    addBL(0, 2);
    addBL(1, 3);
    addBL(1, 4);
    addBL(2, 5);
    addBL(2, 6);
    bl.build(0);
    cout << "LCA(3,4)=" << bl.lca(3, 4) << "\n";                   // 1
    cout << "LCA(3,5)=" << bl.lca(3, 5) << "\n";                   // 0
    cout << "1st ancestor of 3: " << bl.kthAncestor(3, 1) << "\n"; // 1 (1 level up)
    return 0;
}
