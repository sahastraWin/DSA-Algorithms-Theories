/*
 * UNIVERSAL TREE DP TEMPLATE
 * Copy this and fill in the blanks for any Tree DP problem
 *
 * TC: O(N) for single-state DP, O(N^2) for knapsack-style
 * SC: O(N) + O(N) recursion stack (beware: N=1e5 -> ~1e5 stack frames, safe)
 *     For N=1e6+, convert to iterative DFS using explicit stack
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int n;

// ── DEFINE YOUR DP ARRAY HERE ──
// int dp[MAXN];          // single state
// int dp[MAXN][2];       // binary choice (take/skip)
// int dp[MAXN][K];       // knapsack over subtree

// ── DEFINE GLOBAL ANSWER IF NEEDED ──
// int ans = 0;  // when answer isn't just dp[root]

void dfs(int node, int par) {
    // ── BASE CASE INIT ──
    // dp[node] = initial_value;

    for (int child : adj[node]) {
        if (child == par) continue;  // skip parent edge!

        dfs(child, node);  // solve child subtree first

        // ── TRANSITION: use dp[child] to update dp[node] ──
        // dp[node] = f(dp[node], dp[child]);
    }

    // ── OPTIONALLY UPDATE GLOBAL ANSWER ──
    // ans = max(ans, g(dp[node]));
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(0, -1);

    // ── OUTPUT ──
    // cout << dp[0] or ans
}
