/*
 * Problem: Given N cities and distance matrix dist[i][j],
 * find the minimum cost Hamiltonian cycle:
 * start at city 0, visit every city exactly once, return to 0.
 *
 * Input:
 * 4
 * 0  10 15 20
 * 10  0 35 25
 * 15 35  0 30
 * 20 25 30  0
 *
 * Output: 80
 * Tour: 0→1→3→2→0 = 10+25+30+15 = 80
 *
 * Intuition:
 * - dp[mask][v] = minimum cost to reach city v,
 *   having visited exactly the set of cities in mask
 * - mask always has bit 0 set (we start from city 0)
 * - Bit i set in mask = city i has been visited
 * - Start: dp[1][0] = 0 (at city 0, only city 0 visited)
 * - Transition: from (mask, v), move to unvisited city u:
 *   dp[mask|(1<<u)][u] = min(..., dp[mask][v] + dist[v][u])
 * - Answer: min over all v≠0 of dp[fullMask][v] + dist[v][0]
 *
 * Why this works:
 * - Two tours visiting same set in different order but ending
 *   at same city have same future cost → memoize!
 * - Without mask: we'd need to track full order = N! states
 * - With mask: 2^N * N states (exponentially better)
 *
 * TC: O(2^N * N^2)
 * SC: O(2^N * N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;
const int INF = 1e9;
int dist[MAXN][MAXN];
int dp[1 << MAXN][MAXN];
int n;

int tsp() {
    int full = (1 << n);
    for (int mask = 0; mask < full; mask++)
        fill(dp[mask], dp[mask] + n, INF);

    dp[1][0] = 0; // at city 0, visited {0}

    for (int mask = 1; mask < full; mask++) {
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] == INF) continue;
            if (!(mask & (1 << v))) continue; // v must be in mask

            // Move to unvisited city u
            for (int u = 0; u < n; u++) {
                if (mask & (1 << u)) continue; // already visited
                int newMask = mask | (1 << u);
                dp[newMask][u] = min(dp[newMask][u],
                                     dp[mask][v] + dist[v][u]);
            }
        }
    }

    // Complete the tour: return to city 0
    int fullMask = (1 << n) - 1;
    int ans = INF;
    for (int v = 1; v < n; v++) {
        if (dp[fullMask][v] != INF)
            ans = min(ans, dp[fullMask][v] + dist[v][0]);
    }
    return ans;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];

    int ans = tsp();
    cout << (ans == INF ? -1 : ans) << "\n";

    /*
     * TC: O(2^N * N^2)
     * SC: O(2^N * N)
     */
}
