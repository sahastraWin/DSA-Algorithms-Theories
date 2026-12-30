#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 20. TREE DIAMETER
// ============================================================================
/*
INTUITION:
  The DIAMETER of a tree = the longest path between any two nodes
  (measured in number of edges, or sum of edge weights for weighted trees).

  TWO-BFS APPROACH (unweighted):
    BFS1: from any node u, find the farthest node v.
    BFS2: from v, find the farthest node w.
    dist(v, w) = diameter.

  PROOF: v is always an endpoint of some diameter. (Can be proven by
  contradiction: if v weren't, a longer path would exist from u's BFS.)

  DFS APPROACH (works for both):
    At each node, the best path THROUGH it = depth1 + depth2 (two longest arms).
    Track the global maximum of (depth1 + depth2) across all nodes.
    Return max depth upward for the parent's computation.

  Think: the diameter is the "width" of the tree — the longest possible
  stretch. Two BFS passes zero in on the endpoints; the DFS approach
  finds it by considering each node as the "peak" of some path.
*/
int treeDiam = 0;

int diamDFS(int u, int parent, vector<vector<int>>& adj) {
    int max1 = 0, max2 = 0; // two longest arms
    for (int v : adj[u]) {
        if (v == parent) continue;
        int d = diamDFS(v, u, adj) + 1;
        if (d > max1)       { max2 = max1; max1 = d; }
        else if (d > max2)  { max2 = d; }
    }
    treeDiam = max(treeDiam, max1 + max2);
    return max1;
}

int diameter(int n, vector<vector<int>>& adj) {
    treeDiam = 0;
    diamDFS(0, -1, adj);
    return treeDiam;
}

// Two-BFS approach
int diameterBFS(int n, vector<vector<int>>& adj) {
    auto bfsFar = [&](int src) -> pair<int,int> { // returns {farthest_node, dist}
        vector<int> d(n, -1); d[src] = 0;
        queue<int> q; q.push(src);
        int far = src;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (d[u] > d[far]) far = u;
            for (int v : adj[u]) if (d[v]==-1) { d[v]=d[u]+1; q.push(v); }
        }
        return {far, d[far]};
    };
    auto [v, _1] = bfsFar(0);
    auto [w, diam] = bfsFar(v);
    return diam;
}
/*
  DFS approach: TC: O(n), SC: O(h)  h = height (O(n) worst case)
  Two-BFS:      TC: O(n), SC: O(n)
*/

int main() {
    cout << "===== 20. TREE DIAMETER =====\n";
    int dn=6; vector<vector<int>> dadj(dn);
    auto addD=[&](int u,int v){dadj[u].push_back(v);dadj[v].push_back(u);};
    addD(0,1);addD(0,2);addD(1,3);addD(3,4);addD(3,5);
    cout << "Diameter (DFS):  " << diameter(dn, dadj) << "\n"; // 4
    cout << "Diameter (BFS):  " << diameterBFS(dn, dadj) << "\n"; // 4
    return 0;
}
