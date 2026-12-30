/*
 * Problem:
 * Given an N×M grid where grid[i][j] = coins at cell (i,j).
 * Robot 1 starts at (0,0), Robot 2 starts at (0,M-1).
 * Both move simultaneously, each step both move DOWN exactly one row.
 * In every step the column of each robot changes by -1, 0 or +1.
 * If both on same cell: coins collected ONCE.
 * Find maximum coins both can collect reaching row N-1.
 *
 * Input:
 * N=3, M=4
 * grid:
 * 3 1 1 2
 * 2 5 1 1
 * 1 5 5 1
 *
 * Output: 21
 * Row 0: 3 + 2 = 5, row 1: 5 + 1 = 6, row 2: 5 + 5 = 10 → 5 + 6 + 10 = 21
 *
 * Intuition:
 * - Both robots always at same row (move down simultaneously)
 * - After step t: both at row t
 * - State: dp[t][c1][c2] = max coins when at row t, robot1 at col c1, robot2 at col c2
 * - At each step, each robot can move: left(-1), stay(0), right(+1)
 *   3 × 3 = 9 combinations per step
 * - Coins: grid[t][c1] + (c1 != c2 ? grid[t][c2] : 0)
 * - Transition: dp[t][c1][c2] = coins(t,c1,c2) + max over previous (pc1, pc2):
 *   dp[t-1][pc1][pc2] where |pc1-c1|<=1 and |pc2-c2|<=1
 * - Use rolling on t dimension
 * - Answer: max over all (c1,c2) of dp[N-1][c1][c2]
 *
 * TC: O(N * M^2 * 9) = O(N * M^2)
 * SC: O(M^2) with rolling
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Key observation: both robots always at same row
 * - Track column positions of both robots (c1, c2)
 * - At each new row, each robot can shift column by -1, 0, or +1
 * - dp[c1][c2] = max coins collected up to current row
 *   with robot1 at c1, robot2 at c2
 * - For each (c1,c2) at new row, look back at all valid (pc1,pc2):
 *   pc1 in {c1-1, c1, c1+1} and pc2 in {c2-1, c2, c2+1}
 * - Add coins at current positions (deduplicate if c1==c2)
 */

const int NEG_INF = INT_MIN / 2;

int twoRobotCoins(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();

    // dp[c1][c2] = max coins, robot1 at col c1, robot2 at col c2 (current row)
    vector<vector<int>> dp(m, vector<int>(m, NEG_INF));
    vector<vector<int>> ndp(m, vector<int>(m, NEG_INF));

    // Initialize at row 0
    // Only the two corners are legal starts, every other state stays NEG_INF
    dp[0][m-1] = grid[0][0] + (m > 1 ? grid[0][m-1] : 0);

    for (int row = 1; row < n; row++) {
        for (int c1 = 0; c1 < m; c1++)
            fill(ndp[c1].begin(), ndp[c1].end(), NEG_INF);

        for (int c1 = 0; c1 < m; c1++) {
            for (int c2 = 0; c2 < m; c2++) {
                int coins = grid[row][c1] + (c1 != c2 ? grid[row][c2] : 0);

                // Try all previous column combinations
                for (int dc1 = -1; dc1 <= 1; dc1++) {
                    for (int dc2 = -1; dc2 <= 1; dc2++) {
                        int pc1 = c1 - dc1, pc2 = c2 - dc2;
                        if (pc1 < 0 || pc1 >= m) continue;
                        if (pc2 < 0 || pc2 >= m) continue;
                        if (dp[pc1][pc2] == NEG_INF) continue;

                        ndp[c1][c2] = max(ndp[c1][c2], dp[pc1][pc2] + coins);
                    }
                }
            }
        }
        swap(dp, ndp);
    }

    int ans = 0;
    for (int c1 = 0; c1 < m; c1++)
        for (int c2 = 0; c2 < m; c2++)
            if (dp[c1][c2] != NEG_INF)
                ans = max(ans, dp[c1][c2]);
    return ans;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> grid[i][j];
    cout << twoRobotCoins(grid) << "\n";

    /*
     * TC: O(N * M^2 * 9) = O(N * M^2)
     * SC: O(M^2)
     */
}
