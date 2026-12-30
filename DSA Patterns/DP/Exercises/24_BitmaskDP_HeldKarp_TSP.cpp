/*
=============================================================================
    DP PATTERN 24: BITMASK DP (HELD-KARP TSP)
    Category: Advanced DP
    State: dp[mask][last_city]
=============================================================================
INTUITION:
  Solve Travelling Salesman Problem (TSP) or assignment problems with N <= 20.
  A bitmask 'mask' represents which cities have been visited.
  dp[mask][u] = minimum cost to visit exactly the cities in 'mask',
                ending at city u, starting from city 0.

  RECURRENCE:
    For each unvisited city v (not in mask):
      dp[mask | (1<<v)][v] = min(dp[mask][u] + dist[u][v])

  BASE:
    dp[1<<0][0] = 0  (start at city 0, only city 0 visited)

  ANSWER:
    min over all u: dp[(1<<n) - 1][u] + dist[u][0]

  TIME: O(2^n * n^2)   SPACE: O(2^n * n)
  Works for n <= 20 (2^20 ≈ 1M states, each with n transitions).

  RELATED: Minimum cost to visit all nodes, assignment problem.
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int tsp(int n, vector<vector<int>> &dist)
{
    int full = (1 << n) - 1;
    // dp[mask][u] = min cost to reach state (mask, u)
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0; // start at city 0

    for (int mask = 1; mask <= full; mask++)
    {
        for (int u = 0; u < n; u++)
        {
            if (dp[mask][u] == INF)
                continue;
            if (!(mask & (1 << u)))
                continue; // u must be in mask
            for (int v = 0; v < n; v++)
            {
                if (mask & (1 << v))
                    continue; // v already visited
                int newMask = mask | (1 << v);
                dp[newMask][v] = min(dp[newMask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }

    int ans = INF;
    for (int u = 1; u < n; u++) // return to city 0
        ans = min(ans, dp[full][u] + dist[u][0]);
    return ans;
}

// Reconstruct the tour
vector<int> tspPath(int n, vector<vector<int>> &dist)
{
    int full = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    vector<vector<int>> parent(1 << n, vector<int>(n, -1));
    dp[1][0] = 0;

    for (int mask = 1; mask <= full; mask++)
    {
        for (int u = 0; u < n; u++)
        {
            if (dp[mask][u] == INF || !(mask & (1 << u)))
                continue;
            for (int v = 0; v < n; v++)
            {
                if (mask & (1 << v))
                    continue;
                int nm = mask | (1 << v);
                int newCost = dp[mask][u] + dist[u][v];
                if (newCost < dp[nm][v])
                {
                    dp[nm][v] = newCost;
                    parent[nm][v] = u;
                }
            }
        }
    }

    int last = -1, minCost = INF;
    for (int u = 1; u < n; u++)
        if (dp[full][u] + dist[u][0] < minCost)
        {
            minCost = dp[full][u] + dist[u][0];
            last = u;
        }

    vector<int> path = {0};
    int mask = full, cur = last;
    while (cur != 0)
    {
        path.push_back(cur);
        int prev = parent[mask][cur];
        mask ^= (1 << cur);
        cur = prev;
    }
    reverse(path.begin(), path.end());
    path.push_back(0); // return to start
    return path;
}

int main()
{
    cout << "TSP (Held-Karp Bitmask DP):\n";

    // 4 cities, symmetric distances
    int n = 4;
    vector<vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}};
    cout << "  Min tour cost (4 cities): " << tsp(n, dist) << "\n"; // Expected: 80

    auto path = tspPath(n, dist);
    cout << "  Tour: ";
    for (int c : path)
        cout << c << " ";
    cout << "\n"; // 0 -> 1 -> 3 -> 2 -> 0 = 80

    return 0;
}
