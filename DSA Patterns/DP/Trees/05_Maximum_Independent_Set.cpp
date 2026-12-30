/*
 * Problem: Given a tree with N nodes, select maximum number of nodes
 * such that no two selected nodes are adjacent (share an edge).
 * This is Maximum Independent Set on Tree.
 *
 * Input:
 * 6
 * 0 1
 * 0 2
 * 1 3
 * 1 4
 * 2 5
 *
 * Output: 4  (select nodes 0, 3, 4, 5: node 0 touches only 1 and 2)
 *
 * Intuition:
 * - Classic Tree DP with 2 states per node
 * - dp[node][0] = max nodes in subtree of node, when node is NOT selected
 * - dp[node][1] = max nodes in subtree of node, when node IS selected
 *
 * - If node is NOT selected (state 0):
 *   child can be selected OR not selected -> take max for each child
 *   dp[node][0] += max(dp[child][0], dp[child][1])
 *
 * - If node IS selected (state 1):
 *   child CANNOT be selected (adjacency constraint)
 *   dp[node][1] += dp[child][0]
 *   Also add 1 for selecting current node itself
 *
 * - Base case (leaf node):
 *   dp[leaf][0] = 0 (don't take leaf)
 *   dp[leaf][1] = 1 (take leaf)
 *
 * - Answer = max(dp[root][0], dp[root][1])
 *
 * TC: O(N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int dp[MAXN][2];
// dp[node][0] = max independent set size in subtree, node NOT taken
// dp[node][1] = max independent set size in subtree, node IS taken
int n;

void dfs(int node, int par) {
    dp[node][0] = 0;  // not taken
    dp[node][1] = 1;  // taken (count self)

    for (int child : adj[node]) {
        if (child == par) continue;
        dfs(child, node);

        // If node not taken: child can be taken or not
        dp[node][0] += max(dp[child][0], dp[child][1]);

        // If node taken: child must not be taken
        dp[node][1] += dp[child][0];
    }
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(0, -1);
    cout << max(dp[0][0], dp[0][1]) << "\n";
}
