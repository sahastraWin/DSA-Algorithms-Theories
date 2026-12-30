/*
 * Problem:
 * Given an N×N grid with values (0=empty, 1=cherry, -1=thorn/blocked).
 * Two people start at (0,0) simultaneously.
 * Both want to reach (N-1,N-1) moving only RIGHT or DOWN.
 * Person 1 picks cherries along the way, Person 2 also picks.
 * If both are on same cell, cherry counted ONCE.
 * Find maximum cherries both can collect together.
 *
 * Input:
 * N=3
 * grid:
 * 1 1 1
 * 1 0 1
 * 1 1 1
 *
 * Output: 8
 *
 * Intuition:
 * - WRONG APPROACH: Run person 1 greedily, then person 2 on remaining grid
 *   This fails because greedy path for person 1 may block optimal for person 2
 * - CORRECT: Simulate BOTH moving simultaneously in ONE DP
 * - Key insight: both take same number of steps (step = right+down moves)
 *   After t steps: person at row r has col = t - r
 *   So at step t: person1 at (r1, t-r1), person2 at (r2, t-r2)
 * - State: dp[t][r1][r2]
 *   t  = number of steps taken (0 to 2*(N-1))
 *   r1 = row of person 1
 *   r2 = row of person 2
 *   (columns derived: c1 = t-r1, c2 = t-r2)
 * - Cherries collected: grid[r1][c1] + grid[r2][c2]
 *   If r1==r2 (same cell): count cherry once
 * - Transition: both move simultaneously
 *   Each can move RIGHT (row stays) or DOWN (row+1)
 *   4 combinations: (stay,stay), (stay,down), (down,stay), (down,down)
 * - Answer: dp[2*(N-1)][N-1][N-1]
 *
 * TC: O(N^3) — t goes 0..2N, r1,r2 go 0..N-1
 * SC: O(N^2) with space optimization (rolling on t)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Think of both persons moving simultaneously step by step
 * - At each step t, person1 is at row r1 (col = t-r1)
 *                    person2 is at row r2 (col = t-r2)
 * - dp[r1][r2] after t steps = max cherries collected
 * - Transition: from previous step, both came from one of:
 *   (r1-1,r2-1): both moved down
 *   (r1-1,r2):   person1 down, person2 right
 *   (r1,r2-1):   person1 right, person2 down
 *   (r1,r2):     both moved right
 * - If either person is out of bounds or on thorn: invalid (-INF)
 * - Cherries: grid[r1][c1] + grid[r2][c2], subtract 1 if r1==r2 (same cell)
 * - Use -INF to mark invalid states
 */

int cherryPickup(vector<vector<int>>& grid) {
    int n = grid.size();
    const int NEG_INF = INT_MIN;

    // dp[r1][r2] = max cherries when person1 at row r1, person2 at row r2
    // after t steps (t = step counter in outer loop)
    vector<vector<int>> dp(n, vector<int>(n, NEG_INF));
    dp[0][0] = grid[0][0];  // both start at (0,0)

    for (int t = 1; t <= 2 * (n - 1); t++) {
        vector<vector<int>> ndp(n, vector<int>(n, NEG_INF));

        for (int r1 = max(0, t - (n-1)); r1 <= min(t, n-1); r1++) {
            int c1 = t - r1;
            if (c1 < 0 || c1 >= n) continue;
            if (grid[r1][c1] == -1) continue;  // thorn

            for (int r2 = r1; r2 <= min(t, n-1); r2++) {
                // r2 >= r1 to avoid counting same pair twice (symmetry)
                int c2 = t - r2;
                if (c2 < 0 || c2 >= n) continue;
                if (grid[r2][c2] == -1) continue;  // thorn

                // Cherries collected at current positions
                int cherries = grid[r1][c1] + (r1 != r2 ? grid[r2][c2] : 0);

                // Try all 4 previous states
                int best = NEG_INF;
                // Both came from (r1-1, r2-1): both moved down
                if (r1 > 0 && r2 > 0 && dp[r1-1][r2-1] != NEG_INF)
                    best = max(best, dp[r1-1][r2-1]);
                // Person1 down, Person2 right: (r1-1, r2)
                if (r1 > 0 && dp[r1-1][r2] != NEG_INF)
                    best = max(best, dp[r1-1][r2]);
                // Person1 right, Person2 down: (r1, r2-1)
                if (r2 > 0 && dp[r1][r2-1] != NEG_INF)
                    best = max(best, dp[r1][r2-1]);
                // Both moved right: (r1, r2)
                if (dp[r1][r2] != NEG_INF)
                    best = max(best, dp[r1][r2]);

                if (best != NEG_INF)
                    ndp[r1][r2] = max(ndp[r1][r2], best + cherries);
            }
        }
        dp = ndp;
    }

    return max(0, dp[n-1][n-1]);
}

int main() {
    int n; cin >> n;
    vector<vector<int>> grid(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> grid[i][j];
    cout << cherryPickup(grid) << "\n";

    /*
     * TC: O(N^3)
     * SC: O(N^2)
     */
}
