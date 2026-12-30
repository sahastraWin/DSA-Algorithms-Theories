/*
 * Problem: Given a weighted directed graph with N nodes and M edges,
 * find shortest path between every pair of nodes (i, j).
 * Handle negative edges (but NO negative cycles).
 *
 * Input:
 * 4 5
 * 0 1 3
 * 0 3 7
 * 1 2 2
 * 3 2 -1
 * 2 0 -4
 *
 * Output: dist[i][j] for all pairs
 *
 * Intuition:
 * - dp[i][j][k] = shortest path from i to j using only nodes {0,1,...,k} as intermediates
 * - Key insight: either the shortest path from i to j uses node k as intermediate, or it doesn't
 *   → dp[i][j][k] = min(dp[i][j][k-1],  dp[i][k][k-1] + dp[k][j][k-1])
 * - Optimize space: k dimension can be dropped (in-place update works!)
 *   because dp[i][k] and dp[k][j] don't change when processing intermediate k
 *   (path from i to k using k as intermediate = path from i to k = dp[i][k] already)
 * - Final: dist[i][j] = shortest path using ALL nodes as potential intermediates
 *
 * Negative cycle detection:
 * - After Floyd-Warshall, if dist[i][i] < 0 for any i → negative cycle exists
 *
 * TC: O(V^3) — three nested loops
 * SC: O(V^2) — distance matrix
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
const long long INF = 1e18;
long long dist[MAXN][MAXN];
int n, m;

void floydWarshall() {
    // k = intermediate node
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Can we go i->k->j shorter than i->j directly?
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
}

bool hasNegativeCycle() {
    for (int i = 0; i < n; i++)
        if (dist[i][i] < 0) return true;
    return false;
}

int main() {
    cin >> n >> m;

    // Initialize
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dist[i][j] = (i == j) ? 0 : INF;

    for (int i = 0; i < m; i++) {
        int u, v; long long w;
        cin >> u >> v >> w;
        dist[u][v] = min(dist[u][v], w);  // handle multiple edges
        // dist[v][u] = min(dist[v][u], w); // undirected
    }

    floydWarshall();

    if (hasNegativeCycle()) {
        cout << "Negative cycle detected\n";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF) cout << "INF ";
            else cout << dist[i][j] << " ";
        }
        cout << "\n";
    }
}
