#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 14. CENTROID DECOMPOSITION
// ============================================================================
/*
INTUITION:
  The CENTROID of a tree is the node whose removal results in no subtree
  having more than n/2 nodes. Every tree has at least one centroid.

  CENTROID DECOMPOSITION: repeatedly find and remove the centroid.
  Each centroid becomes the root of a "virtual" centroid decomposition tree.

  KEY PROPERTY: in the centroid decomposition tree, every root-to-leaf
  path has at most O(log n) nodes (because each removal halves the subtree size).

  ALGORITHM:
    1. Find centroid of current tree.
    2. Remove centroid → process distances/paths through the centroid.
    3. Recurse on each resulting subtree.

  APPLICATIONS:
    - Count paths of length exactly k.
    - Find nearest node with property P.
    - All-pairs path problems.
  For ANY path in the tree, there exists a centroid ancestor in the
  decomposition tree that "covers" this path (the path passes through it).

  Think: divide-and-conquer on trees. The centroid "sees" all paths
  through it. By processing each centroid, you cover ALL paths in O(n log n).
*/
struct CentroidDecomp {
    int n;
    vector<vector<int>> adj;
    vector<bool> removed;
    vector<int> sz, centParent;

    CentroidDecomp(int n) : n(n), adj(n), removed(n, false),
                             sz(n), centParent(n, -1) {}

    void addEdge(int u, int v){ adj[u].push_back(v); adj[v].push_back(u); }

    int getSubtreeSize(int u, int par) {
        sz[u] = 1;
        for (int v : adj[u]) if (v != par && !removed[v]) sz[u] += getSubtreeSize(v, u);
        return sz[u];
    }

    int getCentroid(int u, int par, int treeSize) {
        for (int v : adj[u])
            if (v != par && !removed[v] && sz[v] > treeSize / 2) return getCentroid(v, u, treeSize);
        return u; // no child has > half → u is centroid
    }

    void decompose(int u, int centPar) {
        int treeSize = getSubtreeSize(u, -1);
        int c = getCentroid(u, -1, treeSize);
        centParent[c] = centPar;
        removed[c] = true; // "remove" centroid before recursing
        for (int v : adj[c])
            if (!removed[v]) decompose(v, c);
    }

    void build(int root) { decompose(root, -1); }

    // Example: count pairs at distance exactly k (stub — problem specific)
    // For each centroid, collect distances to all nodes in its subtree,
    // then count pairs using two-pointer or hash map.
};
/*
  Build: TC: O(n log n), SC: O(n)
  Depth of centroid tree: O(log n)
  Typical query preprocessing: O(n log n) total
*/

int main() {
    cout << "===== 14. CENTROID DECOMPOSITION =====\n";
    CentroidDecomp cd(7);
    cd.addEdge(0,1);cd.addEdge(0,2);cd.addEdge(1,3);cd.addEdge(1,4);cd.addEdge(2,5);cd.addEdge(2,6);
    cd.build(0);
    cout << "Centroid parent of 0: " << cd.centParent[0] << "\n"; // -1 (root)
    cout << "Centroid parent of 1: " << cd.centParent[1] << "\n"; // 0
    return 0;
}
