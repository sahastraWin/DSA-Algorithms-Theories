/*
 * Problem: Find the longest path (by number of edges) in a DAG.
 * Nodes are 0-indexed. Given N nodes and M directed edges.
 *
 * Input:
 * 6 6
 * 5 2
 * 5 0
 * 4 0
 * 4 1
 * 2 3
 * 3 1
 *
 * Output: 3  (path: 5 -> 2 -> 3 -> 1)
 *
 * Intuition:
 * - dp[v] = length of longest path ENDING at v
 * - For each node v in topo order:
 *   for each edge (u -> v): dp[v] = max(dp[v], dp[u] + 1)
 * - Base case: dp[v] = 0 (path of just node v, 0 edges)
 * - Why topo order? When we process v, ALL u with edge u->v
 *   are already processed, so dp[u] is finalized
 * - Answer = max(dp[v]) over all v
 *
 * TC: O(V + E)
 * SC: O(V + E)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int indegree[MAXN];
int dp[MAXN];  // dp[v] = longest path ending at v
int n, m;

int longestPathDAG() {
    // Kahn's topo sort
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    int ans = 0;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        ans = max(ans, dp[node]);

        for (int next : adj[node]) {
            // Relax edge node -> next
            dp[next] = max(dp[next], dp[node] + 1);
            indegree[next]--;
            if (indegree[next] == 0)
                q.push(next);
        }
    }
    return ans;
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        indegree[v]++;
    }
    // dp[] initialized to 0 by default (global array)
    cout << longestPathDAG() << "\n";
}
