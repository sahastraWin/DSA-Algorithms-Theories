/*
 * Problem: Travelling Salesman Problem (TSP)
 * Given N cities (0-indexed) and cost matrix cost[i][j],
 * find the minimum cost tour that:
 * - Starts at city 0
 * - Visits every city exactly once
 * - Returns to city 0
 *
 * Input:
 * 4
 * 0 10 15 20
 * 10 0 35 25
 * 15 35 0 30
 * 20 25 30 0
 *
 * Output: 80
 * Tour: 0 -> 1 -> 3 -> 2 -> 0 (cost = 10+25+30+15 = 80)
 *
 * Intuition:
 * - Brute force: N! permutations → too slow for N > 12
 * - Key insight: we only care about WHICH cities we've visited,
 *   not the exact order we visited them (for future decisions)
 * - State: dp[mask][v] = min cost to reach city v, having visited exactly the cities in mask
 * - mask is a bitmask: bit i = 1 means city i has been visited
 * - Start: dp[1][0] = 0 (visited city 0, currently at 0, cost=0)
 *   (mask = 1 = binary 0001, meaning only city 0 visited)
 * - Transition: from state (mask, v), go to unvisited city u:
 *   dp[mask | (1<<u)][u] = min(..., dp[mask][v] + cost[v][u])
 * - Final answer: min over all v of dp[(1<<n)-1][v] + cost[v][0]
 *   (all cities visited, return to 0)
 *
 * TC: O(2^N * N^2) — 2^N masks, N cities, N transitions each
 * SC: O(2^N * N)
 * Works for N <= 20 (2^20 = 1M, * 20 = 20M states)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;
const int INF = 1e9;
int cost[MAXN][MAXN];
int dp[1 << MAXN][MAXN];
int n;

int tsp() {
    // Initialize all states to INF
    for (int mask = 0; mask < (1 << n); mask++)
        for (int i = 0; i < n; i++)
            dp[mask][i] = INF;

    dp[1][0] = 0;  // start at city 0, only city 0 visited

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] == INF) continue;
            if (!(mask & (1 << v))) continue;  // v must be in mask

            // Try going to unvisited city u
            for (int u = 0; u < n; u++) {
                if (mask & (1 << u)) continue;  // u already visited
                if (cost[v][u] == INF) continue; // no direct edge

                int newMask = mask | (1 << u);
                dp[newMask][u] = min(dp[newMask][u], dp[mask][v] + cost[v][u]);
            }
        }
    }

    // Find minimum cost to complete the tour
    int fullMask = (1 << n) - 1;  // all cities visited
    int ans = INF;
    for (int v = 1; v < n; v++) {  // last city before returning to 0
        if (dp[fullMask][v] != INF && cost[v][0] != INF)
            ans = min(ans, dp[fullMask][v] + cost[v][0]);
    }
    return ans;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            if (cost[i][j] == 0 && i != j) cost[i][j] = INF; // no edge
        }

    int ans = tsp();
    if (ans == INF) cout << "No tour possible\n";
    else cout << ans << "\n";
}
