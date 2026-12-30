/*
 * Problem: Count the number of distinct paths from node S to node T in a DAG.
 * Given N nodes, M directed edges, source S, destination T.
 *
 * Input:
 * 5 6
 * 0 1
 * 0 2
 * 1 3
 * 2 3
 * 1 4
 * 3 4
 * S=0, T=4
 *
 * Output: 3
 * Paths: 0->1->4, 0->1->3->4, 0->2->3->4
 *
 * Intuition:
 * - dp[v] = number of ways to reach v from S
 * - dp[S] = 1 (one way: stay at S)
 * - For each node v in topo order:
 *   for each edge v -> u: dp[u] += dp[v]
 * - Think of it as: every path reaching v can be extended
 *   through edge v->u to reach u
 * - Topo order ensures dp[v] is finalized before we use it
 *
 * TC: O(V + E)
 * SC: O(V + E)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int indegree[MAXN];
long long dp[MAXN];  // dp[v] = # paths from S to v
int n, m;

long long countPaths(int S, int T) {
    dp[S] = 1;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    while (!q.empty()) {
        int node = q.front(); q.pop();

        for (int next : adj[node]) {
            dp[next] += dp[node];  // propagate paths
            indegree[next]--;
            if (indegree[next] == 0)
                q.push(next);
        }
    }
    return dp[T];
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        indegree[v]++;
    }
    int S, T; cin >> S >> T;
    cout << countPaths(S, T) << "\n";
}
