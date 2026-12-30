/*
 * Topological Sort using Kahn's Algorithm (BFS-based)
 *
 * Intuition:
 * - In a DAG, some nodes have no incoming edges (indegree = 0)
 * - These can be processed first (no dependencies)
 * - After processing a node, reduce indegree of its neighbors
 * - Nodes with indegree 0 are ready → push to queue
 * - This gives a LINEAR ORDERING where all edges go left → right
 * - DP can then run in this order safely
 *
 * Why this enables DP:
 * - When we process node u in topo order,
 *   ALL nodes that have edges INTO u are already processed
 * - So dp[u] can safely use dp[predecessor] values
 *
 * TC: O(V + E)
 * SC: O(V + E)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int indegree[MAXN];
int n, m;

vector<int> topoSort() {
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        order.push_back(node);

        for (int next : adj[node]) {
            indegree[next]--;
            if (indegree[next] == 0)
                q.push(next);
        }
    }

    // If order.size() != n → cycle exists (not a DAG)
    return order;
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        indegree[v]++;
    }
    vector<int> order = topoSort();
    for (int x : order) cout << x << " ";
}
