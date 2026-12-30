/*
 * ============================================================
 * QUESTION: Cherry Pickup II (Multi-Dimensional DP)
 * ============================================================
 * Given an m x n grid, Robot 1 starts at (0, 0) and Robot 2
 * starts at (0, n-1). Both robots move simultaneously one row
 * at a time. Each robot can move diagonally-left, straight down,
 * or diagonally-right. A cherry at a cell is collected ONCE even
 * if both robots visit it. Maximize total cherries collected.
 *
 * Example:
 *   Grid:
 *     3 1 1
 *     2 5 1
 *     1 5 5
 *     2 1 1
 *   Output: 24  (Robot1: (0,0)->(1,1)->(2,1)->(3,0)=3+5+5+2=15,
 *                Robot2: (0,2)->(1,2)->(2,2)->(3,2)=1+1+5+1=8, total=23+1=24)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - Both robots are always on the SAME ROW (they move together).
 *   So state = (row, col1, col2) → 3 dimensions.
 * - dp[c1][c2] = max cherries collectable from current row downward
 *   when Robot1 is at col c1 and Robot2 is at col c2.
 * - Process rows BOTTOM-UP (from row m-1 upward to row 0).
 * - At each row i, for each (c1, c2):
 *     cherries = grid[i][c1] + (c1 != c2 ? grid[i][c2] : 0)
 *     Try all 9 combinations of moves (d1 in {-1,0,1}, d2 in {-1,0,1}):
 *       best = max over valid (nc1=c1+d1, nc2=c2+d2) of dp[nc1][nc2]
 *     dp[c1][c2] = cherries + best
 * - Initialize from LAST ROW (base case).
 * - Answer: dp[0][n-1] (both start positions at row 0).
 * - Key insight: two robots, same row, independent columns → 2D state per row.
 *
 * ============================================================
 * TC: O(m * n^2 * 9) = O(m * n^2)
 * SC: O(n^2)           — only two rows of n^2 state needed
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int m, n;
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> grid[i][j];

    const int NEG_INF = -1e9;

    // dp[c1][c2] = max cherries from current row onward
    vector<vector<int>> dp(n, vector<int>(n, NEG_INF));

    // Base case: last row
    for (int c1 = 0; c1 < n; c1++)
        for (int c2 = 0; c2 < n; c2++)
        {
            dp[c1][c2] = grid[m - 1][c1];
            if (c1 != c2)
                dp[c1][c2] += grid[m - 1][c2];
        }

    // Fill from second-to-last row upward
    for (int i = m - 2; i >= 0; i--)
    {
        vector<vector<int>> ndp(n, vector<int>(n, NEG_INF));
        for (int c1 = 0; c1 < n; c1++)
        {
            for (int c2 = 0; c2 < n; c2++)
            {
                // Cherries at current row (count once if both on same cell)
                int cherries = grid[i][c1] + (c1 != c2 ? grid[i][c2] : 0);

                // Try all 9 move combinations
                int best = NEG_INF;
                for (int d1 = -1; d1 <= 1; d1++)
                {
                    for (int d2 = -1; d2 <= 1; d2++)
                    {
                        int nc1 = c1 + d1, nc2 = c2 + d2;
                        if (nc1 >= 0 && nc1 < n && nc2 >= 0 && nc2 < n)
                            if (dp[nc1][nc2] != NEG_INF)
                                best = max(best, dp[nc1][nc2]);
                    }
                }
                if (best != NEG_INF)
                    ndp[c1][c2] = cherries + best;
            }
        }
        dp = ndp;
    }

    cout << dp[0][n - 1] << "\n";
    return 0;
}
