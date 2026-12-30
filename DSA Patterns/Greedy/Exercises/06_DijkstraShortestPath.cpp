/*
=============================================================================
        GREEDY PATTERN 6: DIJKSTRA'S ALGORITHM — Shortest Paths
=============================================================================
INTUITION:
  Single-source shortest paths in a graph with NON-NEGATIVE edge weights.

  GREEDY CHOICE: always process (finalize) the unvisited vertex with the
  SMALLEST current distance.

  WHY GREEDY WORKS HERE?
    When we pop vertex u with distance d from the min-heap, d is FINAL.
    No future path through unprocessed vertices (all with distance >= d)
    can produce a shorter path to u (since all weights >= 0).

  LAZY DELETION: push (newDist, v) instead of updating the heap.
  When popped, if stored dist > dist[u] -> stale entry, skip.

  TC: O((V + E) log V)
  SC: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
const ll LINF = 1e18;

vector<ll> dijkstra(int src, int n, vector<vector<pii>>& adj) {
    vector<ll> dist(n, LINF);
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    dist[src] = 0;
    pq.push({0LL, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue; // stale entry
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    int n = 5;
    vector<vector<pii>> adj(n);
    auto addEdge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    addEdge(0, 1, 4);
    addEdge(0, 2, 1);
    addEdge(2, 1, 2);
    addEdge(1, 3, 1);
    addEdge(3, 4, 3);

    auto dist = dijkstra(0, n, adj);
    cout << "Dijkstra from 0: ";
    for (ll d : dist) cout << d << " ";
    cout << "\n"; // Expected: 0 3 1 4 7

    return 0;
}
