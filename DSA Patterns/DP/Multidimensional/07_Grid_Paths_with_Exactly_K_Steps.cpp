/*
 * Problem:
 * Given an N×M grid (0-indexed), some cells are blocked (-1).
 * Start at (0,0), reach (N-1,M-1) using EXACTLY K steps.
 * Each step: move right or down.
 * Count number of such paths modulo 1e9+7.
 *
 * Input:
 * N=3, M=3, K=4
 * grid:
 * 0  0  0
 * 0 -1  0
 * 0  0  0
 *
 * Output: 2
 * K = 4 is exactly the shortest length, so only right/down moves fit: 6 paths.
 * Paths through the blocked centre (1,1): RDRD, RDDR, DRRD, DRDR = 4
 * 6 - 4 = 2 paths remain: RRDD and DDRR
 *
 * Intuition:
 * - dp[i][j][s] = number of ways to reach (i,j) in exactly s steps
 * - s ranges from 0 to K
 * - Transitions: from (i-1,j) or (i,j-1) with s-1 steps
 *   dp[i][j][s] = dp[i-1][j][s-1] + dp[i][j-1][s-1]
 * - Base: dp[0][0][0] = 1 (at start with 0 steps)
 * - Skip blocked cells (grid[i][j] == -1)
 * - Answer: dp[N-1][M-1][K]
 *
 * TC: O(N * M * K)
 * SC: O(N * M) with rolling on step dimension
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i][j][s] = ways to reach (i,j) in exactly s steps
 * - Each step either comes from above (i-1,j) or from left (i,j-1)
 * - Blocked cells contribute 0 ways (skip them)
 * - Use rolling array on s (only need previous step):
 *   cur[i][j] = ways to reach (i,j) in current step s
 *   prev[i][j] = ways to reach (i,j) in step s-1
 * - Note: K must equal (i+j) at destination: K = (N-1)+(M-1) + extra
 *   Extra back-and-forth moves not possible (only right/down allowed)
 *   So if K != (N-1)+(M-1) the answer is 0.
 * - The step dimension becomes necessary when all 4 directions are allowed: then
 *   remove the "s must equal i+j" test and also add the ways from below and right.
 */

const int MOD = 1e9 + 7;

long long countPathsExactlyK(vector<vector<int>>& grid, int K) {
    int n = grid.size(), m = grid[0].size();

    // dp[i][j] = ways to reach (i,j) at current step
    vector<vector<long long>> prev(n, vector<long long>(m, 0));
    vector<vector<long long>> curr(n, vector<long long>(m, 0));

    if (grid[0][0] != -1) prev[0][0] = 1;

    for (int s = 1; s <= K; s++) {
        for (int i = 0; i < n; i++)
            fill(curr[i].begin(), curr[i].end(), 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == -1) continue;  // blocked cell
                if (i + j > s) continue;          // can't reach in s steps
                if (s - (i + j) > 0) continue;    // right/down only: s must equal i+j

                // From above
                if (i > 0 && grid[i-1][j] != -1) curr[i][j] = (curr[i][j] + prev[i-1][j]) % MOD;
                // From left
                if (j > 0 && grid[i][j-1] != -1) curr[i][j] = (curr[i][j] + prev[i][j-1]) % MOD;
                // Base: (0,0) at step 0 handled by initialization
            }
        }
        swap(prev, curr);
    }

    return prev[n-1][m-1];
}

int main() {
    int n, m, K;
    cin >> n >> m >> K;
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> grid[i][j];
    cout << countPathsExactlyK(grid, K) << "\n";

    /*
     * TC: O(N * M * K)
     * SC: O(N * M)
     */
}
