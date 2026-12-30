/*
 * Problem:
 * Given a 3D grid of dimensions L×R×C (layers × rows × cols),
 * start at (0,0,0) and reach (L-1,R-1,C-1).
 * You can only move to (l+1,r,c), (l,r+1,c), or (l,r,c+1)
 * (increase exactly one coordinate by 1 per step).
 * Find the maximum sum path from start to end.
 *
 * Input:
 * L=2, R=2, C=2
 * grid[0]:         grid[1]:
 * 1 2              3 4
 * 5 6              7 8
 *
 * Output: 21
 * Best path: (0,0,0)→(0,1,0)→(1,1,0)→(1,1,1): 1+5+7+8 = 21
 * Others: via (0,1,1) 1+5+6+8 = 20, via (1,0,0),(1,1,0) 1+3+7+8 = 19
 *
 * Intuition:
 * - dp[l][r][c] = max sum to reach cell (l,r,c) from (0,0,0)
 * - Transitions: came from (l-1,r,c), (l,r-1,c), or (l,r,c-1)
 * - dp[l][r][c] = grid[l][r][c] + max(dp[l-1][r][c], dp[l][r-1][c], dp[l][r][c-1])
 * - Base: dp[0][0][0] = grid[0][0][0]
 * - Answer: dp[L-1][R-1][C-1]
 *
 * TC: O(L * R * C)
 * SC: O(L * R * C) → O(R * C) with layer rolling
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Classic DP: each cell depends on the 3 cells that can reach it
 *   (from left layer, from upper row, from left column)
 * - Process layer by layer, row by row, col by col
 * - Handle boundary: if index < 0 → treat as -INF (unreachable)
 * - dp[l][r][c] = best path sum ending at (l,r,c)
 */

int maxPath3D(vector<vector<vector<int>>>& grid) {
    int L = grid.size(), R = grid[0].size(), C = grid[0][0].size();
    const int NEG_INF = INT_MIN / 2;

    vector<vector<vector<int>>> dp(L, vector<vector<int>>(R, vector<int>(C, NEG_INF)));
    dp[0][0][0] = grid[0][0][0];

    for (int l = 0; l < L; l++) {
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                if (l == 0 && r == 0 && c == 0) continue;  // base case already set

                int best = NEG_INF;
                if (l > 0 && dp[l-1][r][c] != NEG_INF) best = max(best, dp[l-1][r][c]);
                if (r > 0 && dp[l][r-1][c] != NEG_INF) best = max(best, dp[l][r-1][c]);
                if (c > 0 && dp[l][r][c-1] != NEG_INF) best = max(best, dp[l][r][c-1]);

                if (best != NEG_INF) dp[l][r][c] = best + grid[l][r][c];
            }
        }
    }
    return dp[L-1][R-1][C-1];
}

int main() {
    int L, R, C;
    cin >> L >> R >> C;
    vector<vector<vector<int>>> grid(L, vector<vector<int>>(R, vector<int>(C)));
    for (int l = 0; l < L; l++)
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
                cin >> grid[l][r][c];
    cout << maxPath3D(grid) << "\n";

    /*
     * TC: O(L * R * C)
     * SC: O(L * R * C)
     */
}
