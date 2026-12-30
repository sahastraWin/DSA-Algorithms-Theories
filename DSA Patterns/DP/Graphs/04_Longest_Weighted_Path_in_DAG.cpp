/*
 * Problem: Given a DAG with weighted edges, find the longest weighted path
 * from any node to any other node.
 *
 * Input:
 * 4 4
 * 0 1 5
 * 0 2 3
 * 1 3 7
 * 2 3 2
 *
 * Output: 12  (path: 0 -> 1 -> 3, cost = 5 + 7 = 12)
 *
 * Intuition:
 * - dp[v] = max weighted path length ENDING at v
 * - Same as longest path but accumulate weights instead of +1
 * - Transition: dp[next] = max(dp[next], dp[node] + weight(node, next))
 * - Process in topo order so dp[node] is ready when needed
 * - Answer = max(dp[v]) over all v
 *
 * Note: For SHORTEST path in DAG, use same idea with min and INF init
 *
 * TC: O(V + E)
 * SC: O(V + E)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<pair<int,int>> adj[MAXN];  // {neighbor, weight}
int indegree[MAXN];
long long dp[MAXN];
int n, m;

long long longestWeightedPath() {
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    long long ans = 0;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        ans = max(ans, dp[node]);

        for (auto [next, w] : adj[node]) {
            dp[next] = max(dp[next], dp[node] + w);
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
        int u, v, w; cin >> u >> v >> w;
        adj[u].push_back({v, w});
        indegree[v]++;
    }
    cout << longestWeightedPath() << "\n";
}
