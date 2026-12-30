/*
 * 0-1 BFS - Deque for 0/1 Weighted Graphs
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> bfs01(vector<vector<pair<int,int>>>& adj, int src, int n) {
    // adj[u] = { {v, weight} } where weight is 0 or 1
    vector<int> dist(n, INT_MAX);
    deque<int> dq;

    dist[src] = 0;
    dq.push_back(src);

    while (!dq.empty()) {
        int node = dq.front(); dq.pop_front();

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                if (weight == 0)
                    dq.push_front(neighbor);   // free move — goes to front
                else
                    dq.push_back(neighbor);    // costs 1 — goes to back
            }
        }
    }

    return dist;
}

int main() {
    vector<vector<pair<int,int>>> adj(4);
    adj[0] = {{1, 1}, {2, 0}}; adj[2] = {{1, 0}}; adj[1] = {{3, 1}};
    assert((bfs01(adj, 0, 4) == vector<int>{0, 0, 0, 1}));
    cout << "0-1 BFS: all checks passed\n";
    return 0;
}
