/*
 * Problem: Given a weighted directed graph (can have negative edges),
 * find shortest paths from source S to all other nodes.
 * Detect if a negative cycle is reachable from S.
 *
 * Input:
 * 5 8  (nodes 0-indexed)
 * 0 1 -1
 * 0 2 4
 * 1 2 3
 * 1 3 2
 * 1 4 2
 * 3 2 5
 * 3 1 1
 * 4 3 -3
 * Source = 0
 *
 * Output: dist = [0, -1, 2, -2, 1]
 *
 * Intuition:
 * - dp[v] = shortest path from source to v
 * - Key insight: shortest path uses at most V-1 edges (no negative cycles)
 * - Relax ALL edges exactly V-1 times
 * - Each relaxation pass guarantees: paths using at most k edges are optimal
 *   after k-th pass → after V-1 passes, all paths (≤ V-1 edges) are optimal
 * - If we can still relax in the V-th pass → negative cycle reachable!
 * - "Relax edge u->v": if dist[u] + w < dist[v], update dist[v]
 *
 * Why V-1 iterations?
 * - Longest simple path has V-1 edges
 * - Each iteration "extends" paths by 1 more hop
 * - After V-1 iters, all shortest paths are found
 *
 * TC: O(V * E)
 * SC: O(V + E)
 */

#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

const long long INF = 1e18;
int n, m;

vector<long long> bellmanFord(vector<Edge>& edges, int src) {
    vector<long long> dist(n, INF);
    dist[src] = 0;

    // Relax all edges V-1 times
    for (int i = 0; i < n - 1; i++) {
        bool updated = false;
        for (auto& [u, v, w] : edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        if (!updated) break;  // early termination optimization
    }

    // Check for negative cycles (V-th relaxation)
    for (auto& [u, v, w] : edges) {
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return {};  // negative cycle detected
        }
    }

    return dist;
}

int main() {
    cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) cin >> edges[i].u >> edges[i].v >> edges[i].w;

    int src; cin >> src;
    auto dist = bellmanFord(edges, src);

    if (dist.empty()) {
        cout << "Negative cycle reachable from source\n";
    } else {
        for (int i = 0; i < n; i++) {
            if (dist[i] == INF) cout << "INF\n";
            else cout << dist[i] << "\n";
        }
    }
}
