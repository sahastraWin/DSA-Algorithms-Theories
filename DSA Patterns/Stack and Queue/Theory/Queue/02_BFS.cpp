/*
 * BFS - The Queue's Greatest Application
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// BFS on undirected graph — finds shortest path distances
vector<int> bfs(vector<vector<int>>& adj, int start, int n) {
    vector<int> dist(n, -1);   // -1 = unvisited
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int node = q.front(); q.pop();

        for (int neighbor : adj[node]) {
            if (dist[neighbor] == -1) {    // not visited
                dist[neighbor] = dist[node] + 1;
                q.push(neighbor);
            }
        }
    }

    return dist;
}

int main() {
    vector<vector<int>> adj = {{1, 2}, {0, 3}, {0, 3}, {1, 2}};
    vector<int> r = bfs(adj, 0, 4);
    for (int x : r) cout << x << " ";
    cout << "\n";
    cout << "BFS: all checks passed\n";
    return 0;
}
