/*
 * DFS Template for Tree Problems
 *
 * Key Insight:
 * - We pass 'parent' to avoid going back up
 * - DFS naturally processes subtrees bottom-up
 * - When dfs(node) returns, ALL subtree info is ready
 *
 * This bottom-up property is WHY trees are perfect for DP:
 * child results → combine → parent result
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int n;

void dfs(int node, int par) {
    // Step 1: Initialize dp[node] with base case (leaf case)

    for (int child : adj[node]) {
        if (child == par) continue;  // Don't go to parent!

        dfs(child, node);  // Process subtree first

        // Step 2: Use dp[child] to update dp[node]
        // THIS is where Tree DP happens
    }

    // Step 3: dp[node] is now fully computed
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(0, -1);  // root = 0, no parent
}
