/*
 * Problem: Given a directed graph with N nodes (0-indexed),
 * count the number of Hamiltonian paths
 * (paths that visit every node exactly once).
 *
 * Input:
 * 4
 * 0 1 1 1
 * 1 0 1 0
 * 1 1 0 1
 * 1 0 1 0
 * (adj[i][j] = 1 means edge from i to j)
 *
 * Output: 12
 * (paths are counted by starting node, so in this undirected graph
 *  each of the 6 different paths is counted once in each direction)
 *
 * Intuition:
 * - dp[mask][v] = number of ways to visit exactly the nodes in mask,
 *   ending at node v
 * - Bit i set = node i has been visited
 * - Base: dp[1<<v][v] = 1 for all v (start a path at any node)
 * - Transition: from (mask, v), move to unvisited u with edge v→u:
 *   dp[mask|(1<<u)][u] += dp[mask][v]
 * - Answer: sum of dp[fullMask][v] for all v
 *   (all nodes visited, ended at v)
 * - Compare with TSP: same structure, just count instead of minimize
 *
 * TC: O(2^N * N^2)
 * SC: O(2^N * N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;
int adj[MAXN][MAXN];
long long dp[1 << MAXN][MAXN];
int n;

long long countHamiltonianPaths() {
    int full = (1 << n);

    // Start paths from every node
    for (int v = 0; v < n; v++)
        dp[1 << v][v] = 1;

    for (int mask = 1; mask < full; mask++) {
        for (int v = 0; v < n; v++) {
            if (!dp[mask][v]) continue;
            if (!(mask & (1 << v))) continue;

            for (int u = 0; u < n; u++) {
                if (mask & (1 << u)) continue;   // already visited
                if (!adj[v][u]) continue;          // no edge

                dp[mask | (1 << u)][u] += dp[mask][v];
            }
        }
    }

    int fullMask = (1 << n) - 1;
    long long ans = 0;
    for (int v = 0; v < n; v++)
        ans += dp[fullMask][v];
    return ans;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> adj[i][j];

    cout << countHamiltonianPaths() << "\n";

    /*
     * TC: O(2^N * N^2)
     * SC: O(2^N * N)
     */
}
