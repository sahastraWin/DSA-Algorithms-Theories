/*
 * Problem: Find the diameter of a tree
 * Diameter = longest path between any two nodes (in terms of edges)
 *
 * Input:
 * 5
 * 0 1
 * 0 2
 * 1 3
 * 1 4
 *
 * Output: 3  (path: 3-1-0-2 or 4-1-0-2)
 *
 * Intuition:
 * - For every node, it can be the "highest point" (LCA) of the diameter
 * - At each node, the diameter passing through it =
 *   longest path going DOWN into left subtree + longest path going DOWN into right subtree
 * - dp[node] = longest path FROM node going downward into its subtree
 * - Base case: dp[leaf] = 0 (no edges going down)
 * - At each node: try combining top-2 longest downward paths
 * - Transition: dp[node] = 1 + max(dp[children])
 * - Answer = max over ALL nodes of (top1 + top2 child depths)
 *
 * KEY INSIGHT: The answer node (top of diameter path) might NOT be the root!
 * So we track global max across all nodes during DFS
 *
 * TC: O(N)
 * SC: O(N) recursion stack + O(N) for dp array
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int depth[MAXN];  // depth[v] = longest downward path from v
int diameter = 0;
int n;

void dfs(int node, int par) {
    depth[node] = 0;

    int top1 = 0, top2 = 0;  // two longest child depths

    for (int child : adj[node]) {
        if (child == par) continue;
        dfs(child, node);

        int childDepth = depth[child] + 1;  // +1 for edge to child

        // Maintain top 2 depths
        if (childDepth >= top1) {
            top2 = top1;
            top1 = childDepth;
        } else if (childDepth > top2) {
            top2 = childDepth;
        }
    }

    depth[node] = top1;  // longest downward path from node
    diameter = max(diameter, top1 + top2);  // path through this node
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(0, -1);
    cout << diameter << "\n";
}
