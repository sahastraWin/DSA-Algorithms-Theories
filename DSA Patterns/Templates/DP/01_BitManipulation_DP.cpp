/*
 * ============================================================
 * QUESTION: Traveling Salesman Problem (Bitmask DP)
 * ============================================================
 * Given n cities and a cost matrix cost[i][j] representing the
 * travel cost from city i to city j, find the MINIMUM COST to
 * visit ALL cities exactly once and return to the starting city 0.
 *
 * Example:
 *   n = 4
 *   cost = { {0,10,15,20}, {10,0,35,25}, {15,35,0,30}, {20,25,30,0} }
 *   Output: 80  (0->1->3->2->0 costs 10+25+30+15=80)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - We need to track WHICH cities have been visited.
 *   A bitmask (integer) is perfect: if bit j is set => city j visited.
 * - Define: dp[mask][i] = min cost to reach city i, having visited
 *   exactly the cities whose bits are set in 'mask'.
 * - Start: dp[1][0] = 0 → only city 0 visited (bit 0 set), at city 0.
 * - Transition: from state (mask, i), try going to every unvisited j:
 *     dp[mask | (1<<j)][j] = min(..., dp[mask][i] + cost[i][j])
 * - Answer: for all cities i != 0, take min of dp[FULL][i] + cost[i][0]
 *   (return home after visiting all cities).
 * - Process masks in INCREASING order so smaller masks are solved first.
 * - Key insight: 2^n subsets × n endpoints = manageable for n <= 20.
 *
 * ============================================================
 * TC: O(2^n * n^2)
 * SC: O(2^n * n)
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<vector<int>> cost(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> cost[i][j];

    int FULL = (1 << n) - 1;
    const int INF = 1e9;

    // dp[mask][i] = min cost to reach city i with visited-set = mask
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0; // start at city 0, only city 0 visited (bit 0 set)

    for (int mask = 1; mask <= FULL; mask++)
    {
        for (int i = 0; i < n; i++)
        {
            if (!(mask & (1 << i)))
                continue; // city i must be in mask
            if (dp[mask][i] == INF)
                continue; // unreachable state

            for (int j = 0; j < n; j++)
            {
                if (mask & (1 << j))
                    continue; // city j already visited
                int newMask = mask | (1 << j);
                int newCost = dp[mask][i] + cost[i][j];
                dp[newMask][j] = min(dp[newMask][j], newCost);
            }
        }
    }

    // Find min cost to visit all cities and return to city 0
    int ans = INF;
    for (int i = 1; i < n; i++)
    {
        if (dp[FULL][i] != INF)
            ans = min(ans, dp[FULL][i] + cost[i][0]);
    }

    cout << ans << "\n";
    return 0;
}
