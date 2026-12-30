#include <bits/stdc++.h>
using namespace std;

int minPathSum(vector<vector<int>>& grid) {
    int rows = grid.size(), cols = grid[0].size();

    // dp[r][c] = min cost to reach (r, c) from (0, 0)
    vector<vector<int>> dp(rows, vector<int>(cols, 0));
    dp[0][0] = grid[0][0];

    for (int c = 1; c < cols; c++) dp[0][c] = dp[0][c - 1] + grid[0][c];
    for (int r = 1; r < rows; r++) dp[r][0] = dp[r - 1][0] + grid[r][0];

    for (int r = 1; r < rows; r++) {
        for (int c = 1; c < cols; c++) {
            dp[r][c] = grid[r][c] + min(dp[r - 1][c], dp[r][c - 1]);
        }
    }
    return dp[rows - 1][cols - 1];
}

// Single-row optimization
int minPathSumOptimized(vector<vector<int>>& grid) {
    int rows = grid.size(), cols = grid[0].size();

    // dp[c] = min cost to reach column c in the current row
    vector<int> dp(cols, INT_MAX);
    dp[0] = 0;

    for (int r = 0; r < rows; r++) {
        dp[0] += grid[r][0]; // left edge: only from above
        for (int c = 1; c < cols; c++) {
            dp[c] = grid[r][c] + min(dp[c], dp[c - 1]); // above vs left
        }
    }
    return dp[cols - 1];
}

int main() {
    vector<vector<int>> grid = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    cout << minPathSum(grid) << "\n";          // 7
    cout << minPathSumOptimized(grid) << "\n"; // 7
    return 0;
}

/*
🧠 INTUITION:
Each cell can only be entered from above or from the left, so the cheapest way
into a cell is its own cost plus the cheaper of those two neighbours. Edges have
only one possible predecessor.

⏱️ TC / SC:
2D        : Time O(rows * cols), Space O(rows * cols)
Optimized : Time O(rows * cols), Space O(cols)
*/
