/*
 * Topological Sort (Kahn's Algorithm) - Queue for DAGs
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> topoSort(vector<vector<int>>& adj, int n) {
    vector<int> inDegree(n, 0);

    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            inDegree[v]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (inDegree[i] == 0)
            q.push(i);

    vector<int> order;

    while (!q.empty()) {
        int node = q.front(); q.pop();
        order.push_back(node);

        for (int neighbor : adj[node]) {
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0)
                q.push(neighbor);
        }
    }

    // If order.size() != n, there's a cycle
    return order.size() == n ? order : vector<int>{};
}

int main() {
    vector<vector<int>> adj = {{1, 2}, {3}, {3}, {}}, cyc = {{1}, {0}};
    vector<int> o = topoSort(adj, 4);
    assert(o.size() == 4 && o[0] == 0 && o[3] == 3);
    assert(topoSort(cyc, 2).size() < 2);        // a cycle leaves nodes out
    cout << "Topological Sort (Kahn's Algorithm): all checks passed\n";
    return 0;
}
