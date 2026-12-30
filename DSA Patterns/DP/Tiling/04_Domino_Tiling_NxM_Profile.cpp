/*
 * Problem: Count ways to tile an N×M grid (N rows, M columns)
 * using 1×2 dominoes (horizontal or vertical).
 * Answer modulo 1e9+7.
 *
 * Input: N=2, M=3
 * Output: 3
 *
 * Input: N=3, M=4
 * Output: 11
 *
 * Intuition (Broken Profile DP):
 * - Process cells ONE BY ONE: left to right, top to bottom
 * - "Profile" = boundary between filled and unfilled cells
 * - State: dp[mask] where mask is a bitmask of N bits
 *   bit i = 1 means cell in row i of CURRENT column is already filled
 *   (by a horizontal domino placed in the previous column)
 * - At each cell (row r, col c):
 *   If cell is already filled (bit r set in mask):
 *   → Skip, move to next cell
 *   If cell is empty:
 *   → Place HORIZONTAL domino: fills (r, c) and (r, c+1)
 *     → set bit r in NEXT column's mask
 *   → Place VERTICAL domino: fills (r, c) and (r+1, c)
 *     → only if row r+1 is also empty (bit r+1 not set)
 * - After processing all N cells of a column:
 *   move to next column, new mask = out_mask
 *
 * IMPLEMENTATION TRICK:
 * Process column by column, cell by cell within column.
 * Use two dp arrays: cur[] and nxt[]
 * cur[mask] = ways to fill current column with pre-fill mask
 * nxt[mask] = ways for next column
 *
 * TC: O(M * 2^N * N) where N = rows (smaller dimension → N ≤ 20 ideally)
 *     For practical use: keep N ≤ 20
 * SC: O(2^N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
int N, M;

// Recursively fill column 'col' starting from row 'row'
// cur_mask: which cells in col are pre-filled
// nxt_mask: which cells in col+1 are filled by H dominoes placed now
// dp: current dp array to update nxt dp
void fillColumn(int row, int col, int cur_mask, int nxt_mask,
                vector<long long>& cur_dp, vector<long long>& nxt_dp) {
    if (row == N) {
        // Entire column processed
        nxt_dp[nxt_mask] = (nxt_dp[nxt_mask] + cur_dp[cur_mask]) % MOD;
        return;
    }

    if (cur_mask & (1 << row)) {
        // Cell (row, col) already filled → move to next row
        fillColumn(row + 1, col, cur_mask, nxt_mask, cur_dp, nxt_dp);
    } else {
        // Cell (row, col) is empty: try placements

        // Option 1: Horizontal domino → fills (row, col+1) in next column
        if (col + 1 < M) {
            fillColumn(row + 1, col, cur_mask,
                       nxt_mask | (1 << row), cur_dp, nxt_dp);
        }

        // Option 2: Vertical domino → fills (row, col) and (row+1, col)
        if (row + 1 < N && !(cur_mask & (1 << (row + 1)))) {
            fillColumn(row + 2, col, cur_mask, nxt_mask, cur_dp, nxt_dp);
        }

        // Option 3: If we're at last column → can't place horizontal
        // If no vertical possible either → this state is invalid (just don't call)
    }
}

long long tilingNxM(int n, int m) {
    N = n; M = m;

    vector<long long> dp(1 << N, 0);
    dp[0] = 1;  // initially: no pre-filled cells, 1 way

    for (int col = 0; col < M; col++) {
        vector<long long> ndp(1 << N, 0);
        for (int mask = 0; mask < (1 << N); mask++) {
            if (!dp[mask]) continue;
            fillColumn(0, col, mask, 0, dp, ndp);
        }
        dp = ndp;
    }

    return dp[0];  // no spillover after last column
}

int main() {
    cin >> N >> M;
    // Optimization: make N the smaller dimension
    if (N > M) swap(N, M);
    cout << tilingNxM(N, M) << "\n";

    /*
     * TC: O(M * 2^N * N)  [N = smaller dimension]
     * SC: O(2^N)
     */
}
