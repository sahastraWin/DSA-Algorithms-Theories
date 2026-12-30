/*
 * ============================================================
 * QUESTION: Minimum Path Sum in a Grid
 * ============================================================
 * Given an m x n grid filled with non-negative integers, find a
 * path from the TOP-LEFT (0,0) to the BOTTOM-RIGHT (m-1,n-1)
 * that MINIMIZES the sum of all numbers along the path.
 * You can only move RIGHT or DOWN at each step.
 *
 * Example:
 *   Grid:
 *     1 3 1
 *     1 5 1
 *     4 2 1
 *   Output: 7  (path: 1->3->1->1->1 = 7)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - At any cell (i,j), you could only have arrived from:
 *     (i-1,j) moving DOWN, or
 *     (i,j-1) moving RIGHT.
 * - dp[i][j] = min cost to reach (i,j).
 * - Transition: dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])
 * - Base cases:
 *     dp[0][0] = grid[0][0]              (start)
 *     dp[0][j] = dp[0][j-1] + grid[0][j] (only right in first row)
 *     dp[i][0] = dp[i-1][0] + grid[i][0] (only down in first col)
 *
 * SPACE OPTIMIZATION (1D dp):
 * - We only need the PREVIOUS ROW to compute current row.
 * - dp[j] before update = dp[i-1][j] (came from above)
 * - dp[j-1] after update = dp[i][j-1] (came from left)
 * - First column: dp[0] accumulates row by row (only from above).
 * - Key insight: update left-to-right so dp[j-1] is already current-row.
 *
 * ============================================================
 * TC: O(m * n)
 * SC: O(n)  — single row dp array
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

    // 1D space-optimized dp
    // dp[j] = min cost to reach current row, column j
    vector<int> dp(n, INT_MAX);
    dp[0] = 0; // will accumulate grid values row by row

    for (int i = 0; i < m; i++)
    {
        // First column: can only come from the cell directly above
        dp[0] += grid[i][0];
        for (int j = 1; j < n; j++)
        {
            // dp[j]   = from above (old dp[j], previous row)
            // dp[j-1] = from left  (already updated this row)
            dp[j] = grid[i][j] + min(dp[j], dp[j - 1]);
        }
    }

    cout << dp[n - 1] << "\n";
    return 0;
}
