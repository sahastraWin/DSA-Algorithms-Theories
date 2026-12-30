/*
 * Unique Paths
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int uniquePaths(int m, int n) {
    vector<vector<long long>> dp(m, vector<long long>(n, 1));
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
    return dp[m - 1][n - 1];
}

int main() {
    assert(uniquePaths(3, 7) == 28);
    cout << "Unique Paths: all checks passed\n";
    return 0;
}
