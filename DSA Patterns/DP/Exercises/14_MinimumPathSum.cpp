/*
=============================================================================
    DP PATTERN 14: MINIMUM PATH SUM
    Category: Grid & Matrix
    State: dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])
=============================================================================
INTUITION:
  Given a grid of non-negative numbers, find a path from top-left to
  bottom-right (moving only right or down) that minimizes the sum of values.

  RECURRENCE:
    dp[i][j] = grid[i][j] + min(dp[i-1][j],  // came from top
                                dp[i][j-1])   // came from left
  Special cases:
    First row: dp[0][j] = dp[0][j-1] + grid[0][j]  (can only come from left)
    First col: dp[i][0] = dp[i-1][0] + grid[i][0]  (can only come from above)

  SPACE OPTIMIZATION: modify grid in-place or use a single 1D array.

  TC: O(m*n)   SC: O(1) in-place or O(n) 1D array
*/

#include <bits/stdc++.h>
using namespace std;

int minPathSum(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));

    dp[0][0] = grid[0][0];
    for (int j = 1; j < n; j++) dp[0][j] = dp[0][j-1] + grid[0][j];
    for (int i = 1; i < m; i++) dp[i][0] = dp[i-1][0] + grid[i][0];

    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1]);

    return dp[m-1][n-1];
}

// Maximum path sum (right or down)
int maxPathSum(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));

    dp[0][0] = grid[0][0];
    for (int j = 1; j < n; j++) dp[0][j] = dp[0][j-1] + grid[0][j];
    for (int i = 1; i < m; i++) dp[i][0] = dp[i-1][0] + grid[i][0];

    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = grid[i][j] + max(dp[i-1][j], dp[i][j-1]);

    return dp[m-1][n-1];
}

// Triangle: minimum path sum from top to bottom (any adjacent below)
int minimumTotal(vector<vector<int>>& triangle) {
    int n = triangle.size();
    vector<int> dp = triangle[n-1]; // start from bottom row
    for (int i = n - 2; i >= 0; i--)
        for (int j = 0; j <= i; j++)
            dp[j] = triangle[i][j] + min(dp[j], dp[j+1]);
    return dp[0];
}

int main() {
    cout << "Minimum Path Sum:\n";
    vector<vector<int>> grid1 = {{1,3,1},{1,5,1},{4,2,1}};
    cout << "  [[1,3,1],[1,5,1],[4,2,1]]: " << minPathSum(grid1) << "\n"; // Expected: 7

    vector<vector<int>> grid2 = {{1,2,3},{4,5,6}};
    cout << "  [[1,2,3],[4,5,6]]:          " << minPathSum(grid2) << "\n"; // Expected: 12

    cout << "\nTriangle Min Path:\n";
    vector<vector<int>> tri = {{2},{3,4},{6,5,7},{4,1,8,3}};
    cout << "  [[2],[3,4],[6,5,7],[4,1,8,3]]: " << minimumTotal(tri) << "\n"; // Expected: 11

    return 0;
}
