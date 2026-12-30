/*
=============================================================================
  LCA USING BINARY LIFTING (Lowest Common Ancestor)
=============================================================================
  INTUITION:
  LCA(u, v) = deepest node that is an ancestor of BOTH u and v.

  Algorithm using binary lifting:
    Step 1: Make u and v the SAME DEPTH.
      If depth[u] > depth[v], lift u up by (depth[u] - depth[v]).
      If depth[v] > depth[u], lift v up by (depth[v] - depth[u]).
      (Use kthAncestor to do this in O(log n).)

    Step 2: If u == v after equalization → LCA is u (one is ancestor of other).

    Step 3: Binary lift BOTH simultaneously.
      For j from LOG-1 down to 0:
        If up[u][j] != up[v][j] → safe to jump both (not yet at LCA).
          u = up[u][j], v = up[v][j]
      After loop: u and v are one step BELOW the LCA.
      LCA = up[u][0].

  Think: bring both nodes to the same level, then race them up together
  until they're about to converge — their parent is the LCA.

  Build:  TC: O(n log n), SC: O(n log n)
  Query:  TC: O(log n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int LOG = 17;

struct LCA {
    int n;
    vector<vector<int>> up;
    vector<int> depth;

    LCA(int n, vector<vector<int>>& adj, int root = 0)
        : n(n), up(n, vector<int>(LOG, root)), depth(n, 0) {
        // BFS to compute depths and direct parents
        vector<bool> visited(n, false);
        queue<int> q;
        q.push(root);
        visited[root] = true;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    depth[u] = depth[v] + 1;
                    up[u][0] = v;
                    q.push(u);
                }
            }
        }
        // Build binary lifting table
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++)
                up[v][j] = up[up[v][j - 1]][j - 1];
    }

    int kthAncestor(int v, int k) {
        for (int j = 0; j < LOG; j++)
            if ((k >> j) & 1)
                v = up[v][j];
        return v;
    }

    int lca(int u, int v) {
        // Step 1: equalize depths
        if (depth[u] < depth[v]) swap(u, v);
        u = kthAncestor(u, depth[u] - depth[v]);

        // Step 2: same node?
        if (u == v) return u;

        // Step 3: lift both until one step below LCA
        for (int j = LOG - 1; j >= 0; j--)
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        return up[u][0];
    }

    // Distance between two nodes = depth[u] + depth[v] - 2*depth[lca(u,v)]
    int distance(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }
};

int main() {
    /*
      Tree structure:
              0
             / \
            1   2
           / \   \
          3   4   5
         /
        6
    */
    int n = 7;
    vector<vector<int>> adj(n);
    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    addEdge(0, 1); addEdge(0, 2);
    addEdge(1, 3); addEdge(1, 4);
    addEdge(2, 5);
    addEdge(3, 6);

    LCA lcaTree(n, adj, 0);

    cout << "Tree: 0 is root\n";
    cout << "  0-1, 0-2, 1-3, 1-4, 2-5, 3-6\n\n";

    cout << "Depths: ";
    for (int i = 0; i < n; i++) cout << "node" << i << "=" << lcaTree.depth[i] << " ";
    cout << "\n\n";

    cout << "LCA Queries:\n";
    cout << "LCA(3, 4) = " << lcaTree.lca(3, 4) << "\n"; // 1
    cout << "LCA(3, 5) = " << lcaTree.lca(3, 5) << "\n"; // 0
    cout << "LCA(6, 4) = " << lcaTree.lca(6, 4) << "\n"; // 1
    cout << "LCA(6, 5) = " << lcaTree.lca(6, 5) << "\n"; // 0
    cout << "LCA(1, 3) = " << lcaTree.lca(1, 3) << "\n"; // 1 (3 is child of 1)
    cout << "LCA(0, 6) = " << lcaTree.lca(0, 6) << "\n"; // 0 (root)

    cout << "\nDistances:\n";
    cout << "dist(3, 4) = " << lcaTree.distance(3, 4) << "\n"; // 2
    cout << "dist(6, 5) = " << lcaTree.distance(6, 5) << "\n"; // 5
    cout << "dist(3, 6) = " << lcaTree.distance(3, 6) << "\n"; // 1

    return 0;
}
