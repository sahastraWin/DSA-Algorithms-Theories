/*
=============================================================================
    DP PATTERN 23: VERTEX COVER / INDEPENDENT SET (TREE)
    Category: Tree DP
    State: dp[u][0] = not included, dp[u][1] = included
=============================================================================
INTUITION:
  INDEPENDENT SET: Select maximum nodes such that no two are adjacent.
  VERTEX COVER: Select minimum nodes such that every edge has at least one endpoint selected.

  TREE DP with 2 states per node:
    dp[u][0] = best answer for subtree rooted at u, where u is NOT selected
    dp[u][1] = best answer for subtree rooted at u, where u IS selected

  FOR MAXIMUM INDEPENDENT SET:
    dp[u][1] = 1 + sum(dp[v][0] for all children v)  // u selected, children must NOT be
    dp[u][0] = sum(max(dp[v][0], dp[v][1]) for all v) // u not selected, children can be either

  FOR MINIMUM VERTEX COVER:
    dp[u][1] = 1 + sum(min(dp[v][0], dp[v][1]) for all v) // u in cover, children optional
    dp[u][0] = sum(dp[v][1] for all v)                     // u not in cover, all children must be

  NOTE: |Vertex Cover| + |Max Independent Set| = n for trees.

  TC: O(n)   SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

// Max Independent Set size
int maxIS;
pair<int,int> dfsIS(int u, int parent, vector<vector<int>>& adj) {
    // Returns {dp[u][0], dp[u][1]}
    int notTake = 0, take = 1;
    for (int v : adj[u]) {
        if (v == parent) continue;
        auto [childNot, childTake] = dfsIS(v, u, adj);
        notTake += max(childNot, childTake); // u not taken: child can be either
        take += childNot;                   // u taken: child must NOT be taken
    }
    return {notTake, take};
}

int maxIndependentSet(int n, vector<pair<int,int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
    auto [a, b] = dfsIS(0, -1, adj);
    return max(a, b);
}

// Min Vertex Cover size
pair<int,int> dfsVC(int u, int parent, vector<vector<int>>& adj) {
    // Returns {dp[u][0], dp[u][1]}
    int notCover = 0, cover = 1;
    for (int v : adj[u]) {
        if (v == parent) continue;
        auto [childNot, childCover] = dfsVC(v, u, adj);
        notCover += childCover;             // u not covered: child MUST be in cover
        cover += min(childNot, childCover); // u covered: child can be either
    }
    return {notCover, cover};
}

int minVertexCover(int n, vector<pair<int,int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
    auto [a, b] = dfsVC(0, -1, adj);
    return min(a, b);
}

int main() {
    cout << "Max Independent Set / Min Vertex Cover:\n";

    // Tree: 0-1, 0-2, 1-3, 1-4
    //       0
    //      / \
    //     1   2
    //    / \
    //   3   4
    vector<pair<int,int>> edges1 = {{0,1},{0,2},{1,3},{1,4}};
    int n = 5;
    cout << "  Tree (5 nodes): Max IS = " << maxIndependentSet(n, edges1) << "\n"; // Expected: 4
    cout << "  Tree (5 nodes): Min VC = " << minVertexCover(n, edges1)   << "\n"; // Expected: 1

    // Verify: IS + VC = n
    cout << "  IS + VC = " << maxIndependentSet(n, edges1) + minVertexCover(n, edges1) << " (should = " << n << ")\n";

    // Path graph: 0-1-2-3-4
    vector<pair<int,int>> edges2 = {{0,1},{1,2},{2,3},{3,4}};
    cout << "\n  Path (5 nodes): Max IS = " << maxIndependentSet(5, edges2) << "\n"; // Expected: 3
    cout << "  Path (5 nodes): Min VC = " << minVertexCover(5, edges2) << "\n";     // Expected: 2

    return 0;
}
