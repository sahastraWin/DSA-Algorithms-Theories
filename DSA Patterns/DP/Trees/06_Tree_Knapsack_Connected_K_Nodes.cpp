/*
 * Problem: Given a tree rooted at 0 with N nodes,
 * select exactly K nodes forming a connected subtree including root,
 * maximizing total node values.
 *
 * This is the "Tree Knapsack" problem.
 *
 * Input:
 * N=5, K=3
 * Values: 10 20 30 40 50
 * Edges: 0-1, 0-2, 1-3, 1-4
 *
 * Output: 80 (nodes 0,1,4 → 10+20+50 = 80)
 * Other choices: {0,1,3} = 70, {0,1,2} = 60. Every choice must contain the root 0
 * and stay connected, so node 4 can only be taken together with node 1.
 *
 * Intuition:
 * - dp[node][j] = max value selecting exactly j nodes from subtree of node,
 *   where node itself is always included (connected constraint)
 * - This is like a knapsack where items are subtrees
 * - For each child, we decide: how many nodes (0 to sz[child]) to take from child's subtree
 * - Merging two knapsacks: O(sz[node] * sz[child]) per merge
 * - Total TC across all merges: O(N^2) due to subtree size argument
 *
 * Transition:
 * dp[node][j+k] = max(dp[node][j+k], dp[node][j] + dp[child][k])
 * for j = current budget used in node's subtree so far
 * for k = 0 to sz[child]  (0 means don't take any from child subtree)
 *
 * IMPORTANT: k=0 means we skip child entirely (take 0 from that subtree)
 * k>=1 means we include child (must include child node itself for connectivity)
 *
 * TC: O(N^2) - subtree merging argument
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
vector<int> adj[MAXN];
int val[MAXN], sz[MAXN];
int dp[MAXN][MAXN];
// dp[node][j] = max value taking exactly j nodes from subtree of node (node always included)
int n, k;

void dfs(int node, int par) {
    sz[node] = 1;
    dp[node][1] = val[node];  // take only this node

    for (int child : adj[node]) {
        if (child == par) continue;
        dfs(child, node);

        // Merge child into node's knapsack
        // Process in reverse to avoid using same child twice
        // Current sz[node] nodes already considered
        for (int j = min(sz[node], k); j >= 1; j--) {
            if (dp[node][j] == 0 && j != 1) continue; // skip invalid states (optimization)
            // k_child = nodes taken from child subtree (0 = skip child entirely)
            for (int kc = 1; kc <= min(sz[child], k - j); kc++) {
                dp[node][j + kc] = max(dp[node][j + kc], dp[node][j] + dp[child][kc]);
            }
        }
        sz[node] += sz[child];
    }
}

int main() {
    cin >> n >> k;
    for (int i = 0; i < n; i++) cin >> val[i];
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // Initialize dp to -infinity except dp[node][0]
    for (int i = 0; i < n; i++)
        for (int j = 0; j <= k; j++)
            dp[i][j] = -1;
    for (int i = 0; i < n; i++) dp[i][0] = 0; // 0 nodes = 0 value (skip)

    dfs(0, -1);
    cout << dp[0][k] << "\n";
}
