#include <bits/stdc++.h>
using namespace std;

int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
    int rows = obstacleGrid.size(), cols = obstacleGrid[0].size();

    if (obstacleGrid[0][0] == 1 || obstacleGrid[rows - 1][cols - 1] == 1) return 0;

    // dp[r][c] = number of ways to reach (r, c)
    vector<vector<long long>> dp(rows, vector<long long>(cols, 0));
    dp[0][0] = 1;

    for (int c = 1; c < cols; c++)
        dp[0][c] = (obstacleGrid[0][c] == 1) ? 0 : dp[0][c - 1];

    for (int r = 1; r < rows; r++)
        dp[r][0] = (obstacleGrid[r][0] == 1) ? 0 : dp[r - 1][0];

    for (int r = 1; r < rows; r++) {
        for (int c = 1; c < cols; c++) {
            if (obstacleGrid[r][c] == 1) dp[r][c] = 0;
            else dp[r][c] = dp[r - 1][c] + dp[r][c - 1];
        }
    }
    return (int)dp[rows - 1][cols - 1];
}

int main() {
    vector<vector<int>> obstacleGrid = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    cout << uniquePathsWithObstacles(obstacleGrid) << "\n"; // 2
    return 0;
}

/*
🧠 INTUITION:
Number of ways to reach a cell = ways from above + ways from the left. A blocked
cell has zero ways, which automatically cuts off every path through it.

⏱️ TC / SC:
Time O(rows * cols), Space O(rows * cols)
*/
