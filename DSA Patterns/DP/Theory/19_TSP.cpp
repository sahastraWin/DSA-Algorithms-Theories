/*
 * Travelling Salesman Problem (TSP)
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int tsp(vector<vector<int>>& dist) {
    int n = dist.size();
    int FULL = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX / 2));
    dp[1][0] = 0;  // start at city 0

    for (int mask = 1; mask <= FULL; mask++) {
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i))) continue;       // i not in mask
            if (dp[mask][i] == INT_MAX / 2) continue; // unreachable
            for (int j = 0; j < n; j++) {
                if (mask & (1 << j)) continue;       // j already visited
                int newMask = mask | (1 << j);
                dp[newMask][j] = min(dp[newMask][j], dp[mask][i] + dist[i][j]);
            }
        }
    }

    int ans = INT_MAX;
    for (int i = 1; i < n; i++)
        if (dp[FULL][i] != INT_MAX / 2)
            ans = min(ans, dp[FULL][i] + dist[i][0]);
    return ans;
}

int main() {
    vector<vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
    assert(tsp(d) == 80);
    cout << "Travelling Salesman Problem (TSP): all checks passed\n";
    return 0;
}
