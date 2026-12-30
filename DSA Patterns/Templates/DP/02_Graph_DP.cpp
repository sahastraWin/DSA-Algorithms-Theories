/*
 * ============================================================
 * QUESTION: Longest Path in a Directed Acyclic Graph (DAG)
 * ============================================================
 * Given a DAG with n nodes (0-indexed) and m directed weighted edges,
 * find the length (sum of weights) of the LONGEST PATH in the graph.
 *
 * Example:
 *   n=5, m=6
 *   Edges: 0->1(3), 0->2(6), 1->2(4), 1->3(4), 2->4(2), 3->4(5)
 *   Output: 13  (path: 0->1->3->4 = 3+4+5 = 12... no, 0->1->2->4=3+4+2=9;
 *                actually 0->2(6)->4(2)=8; 0->1(3)->3(4)->4(5)=12)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - In a DAG there are no cycles, so we can define DP over the
 *   topological order of nodes.
 * - dp[u] = length of longest path STARTING at node u.
 * - For each node u in REVERSE topological order (leaves first):
 *     dp[u] = max over all outgoing edges (u->v, weight w):
 *             w + dp[v]
 * - Leaf nodes (no outgoing edges): dp[u] = 0.
 * - We use memoized DFS — once a node is fully explored (visited[u]=2),
 *   dp[u] is fixed and never recomputed.
 * - visited states: 0=unvisited, 1=in DFS stack, 2=fully computed.
 * - The answer is max(dp[u]) over all nodes u.
 * - Key insight: Process each node AFTER all its successors are done.
 *   DFS post-order naturally gives reverse topological order.
 *
 * ============================================================
 * TC: O(V + E)  — each node/edge processed once
 * SC: O(V + E)  — adjacency list + dp array + recursion stack
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<pair<int, int>> adj[MAXN]; // adj[u] = {v, weight}
vector<int> dp;
vector<int> visited; // 0=unvisited, 1=in-stack, 2=fully computed

void dfs(int u)
{
    visited[u] = 1;
    for (auto [v, w] : adj[u])
    {
        if (visited[v] == 0)
            dfs(v);
        // After dfs(v), dp[v] is computed
        dp[u] = max(dp[u], w + dp[v]);
    }
    visited[u] = 2; // fully computed
}

int main()
{
    int n, m;
    cin >> n >> m;

    dp.assign(n, 0);
    visited.assign(n, 0);

    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }

    // Run DFS from every unvisited node
    for (int i = 0; i < n; i++)
        if (visited[i] == 0)
            dfs(i);

    int ans = *max_element(dp.begin(), dp.end());
    cout << ans << "\n";
    return 0;
}
