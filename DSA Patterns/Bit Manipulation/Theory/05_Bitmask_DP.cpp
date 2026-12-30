/*
 * Bitmask DP - The Power Combination
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// dp[mask][i] = min cost to visit all cities in 'mask', ending at city i
// Start at city 0

int tsp(vector<vector<int>>& dist, int n) {
    int FULL = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX));
    dp[1][0] = 0;  // visited only city 0, currently at city 0

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u))) continue;     // u not in mask
            if (dp[mask][u] == INT_MAX) continue; // unreachable

            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;    // v already visited
                int newMask = mask | (1 << v);
                dp[newMask][v] = min(dp[newMask][v],
                                     dp[mask][u] + dist[u][v]);
            }
        }
    }

    int ans = INT_MAX;
    for (int u = 1; u < n; u++)
        if (dp[FULL][u] != INT_MAX)
            ans = min(ans, dp[FULL][u] + dist[u][0]);
    return ans;
}
// Time: O(2^n × n²),  Space: O(2^n × n)
// Feasible for n ≤ 20

// dp[mask] = min cost to complete tasks represented by mask
// (mask has k bits set → k workers used so far, each on one task)

int assignTasks(vector<vector<int>>& cost, int n) {
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;

    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INT_MAX) continue;
        int worker = __builtin_popcount(mask); // next worker to assign
        if (worker == n) continue;

        for (int task = 0; task < n; task++) {
            if (mask & (1 << task)) continue;  // task already assigned
            dp[mask | (1 << task)] = min(
                dp[mask | (1 << task)],
                dp[mask] + cost[worker][task]
            );
        }
    }

    return dp[(1 << n) - 1];
}

int main() {
    vector<vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
    assert(tsp(d, 4) == 80);
    vector<vector<int>> c = {{9, 2, 7}, {3, 6, 4}, {1, 8, 5}};
    assert(assignTasks(c, 3) == 7);
    cout << "Bitmask DP: all checks passed\n";
    return 0;
}
