/*
=============================================================================
    DP PATTERN 15: UNIQUE PATHS (WITH OBSTACLES)
    Category: Grid & Matrix
    State: dp[i][j] = dp[i-1][j] + dp[i][j-1]
=============================================================================
INTUITION:
  Count the number of distinct paths from top-left to bottom-right of an
  m x n grid, moving only right or down. Some cells may have obstacles.

  WITHOUT OBSTACLES:
    dp[i][j] = dp[i-1][j] + dp[i][j-1]
    Answer is C(m+n-2, m-1) (combinatorial).

  WITH OBSTACLES:
    If grid[i][j] == 1 (obstacle): dp[i][j] = 0
    Else: dp[i][j] = dp[i-1][j] + dp[i][j-1]

  Think: every path to (i,j) either came from above (i-1,j) or from the
  left (i,j-1). Sum those counts. Blocked cells contribute 0.

  TC: O(m*n)   SC: O(m*n) or O(n) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

// No obstacles
int uniquePaths(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, 1));
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = dp[i-1][j] + dp[i][j-1];
    return dp[m-1][n-1];
}

// With obstacles (1 = obstacle, 0 = free)
int uniquePathsWithObstacles(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    if (grid[0][0] == 1 || grid[m-1][n-1] == 1) return 0;

    vector<vector<long long>> dp(m, vector<long long>(n, 0));
    dp[0][0] = 1;

    for (int j = 1; j < n; j++) dp[0][j] = (grid[0][j] == 1) ? 0 : dp[0][j-1];
    for (int i = 1; i < m; i++) dp[i][0] = (grid[i][0] == 1) ? 0 : dp[i-1][0];

    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = (grid[i][j] == 1) ? 0 : dp[i-1][j] + dp[i][j-1];

    return dp[m-1][n-1];
}

int main() {
    cout << "Unique Paths (no obstacles):\n";
    cout << "  3x7 grid: " << uniquePaths(3, 7) << "\n"; // Expected: 28
    cout << "  3x3 grid: " << uniquePaths(3, 3) << "\n"; // Expected: 6

    cout << "\nUnique Paths with Obstacles:\n";
    vector<vector<int>> grid1 = {{0,0,0},{0,1,0},{0,0,0}};
    cout << "  3x3 with center blocked: " << uniquePathsWithObstacles(grid1) << "\n"; // Expected: 2

    vector<vector<int>> grid2 = {{0,1},{0,0}};
    cout << "  2x2 with top-right blocked: " << uniquePathsWithObstacles(grid2) << "\n"; // Expected: 1

    return 0;
}
