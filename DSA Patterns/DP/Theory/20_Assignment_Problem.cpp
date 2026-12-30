/*
 * Assignment Problem / Minimum Cost Matching
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int assignmentProblem(vector<vector<int>>& cost) {
    int n = cost.size();
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;

    for (int mask = 1; mask < (1 << n); mask++) {
        int i = __builtin_popcount(mask) - 1;  // current worker
        for (int j = 0; j < n; j++) {
            if (!(mask & (1 << j))) continue;  // j not in mask
            if (dp[mask ^ (1 << j)] == INT_MAX) continue;
            dp[mask] = min(dp[mask], dp[mask ^ (1 << j)] + cost[i][j]);
        }
    }
    return dp[(1 << n) - 1];
}

int main() {
    vector<vector<int>> c = {{9, 2, 7}, {3, 6, 4}, {1, 8, 5}};
    assert(assignmentProblem(c) == 7);
    cout << "Assignment Problem / Minimum Cost Matching: all checks passed\n";
    return 0;
}
