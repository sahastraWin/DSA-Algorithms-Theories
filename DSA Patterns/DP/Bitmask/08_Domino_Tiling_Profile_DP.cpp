/*
 * Problem: Count the number of ways to tile an N×M grid using 1×2 dominoes.
 * (Dominoes can be placed horizontally or vertically)
 *
 * Input: N=2, M=3
 * Output: 3
 *
 * Intuition:
 * - "Broken profile" = the boundary between filled and unfilled cells
 *   as we scan left-to-right, top-to-bottom
 * - State: dp[col][mask] = ways to fill columns 0..col-1 completely,
 *   where mask represents which cells in column col are already filled
 *   (by a horizontal domino extending from column col-1)
 * - Bit i set in mask = row i in current column is already filled
 * - Transition: recursively try to fill current column from top to bottom
 *   → at each unfilled row, place vertical domino (fills rows i and i+1)
 *     OR place horizontal domino (fills row i in next column too)
 * - Answer: dp[M][0] (all M columns filled, no overflow into column M)
 *
 * TC: O(M * 2^N * 2^N) → simplified O(M * 3^N) due to valid transitions
 * SC: O(2^N) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

int n, m;
long long dp[12][1 << 11];
// dp[col][mask] = ways to tile first col columns,
// with mask indicating pre-filled cells in column col

// Recursively fill column 'col' starting from row 'row'
// 'ways' = number of ways to reach the state (col, original mask)
// 'cur' = which cells in col are already filled (from horizontal dominoes)
// 'nxt' = which cells in col+1 are filled (by horizontal dominoes placed now)
void fillColumn(int col, int row, int cur, int nxt, long long ways) {
    if (row == n) {
        // Entire current column processed
        dp[col + 1][nxt] += ways;
        return;
    }
    if (cur & (1 << row)) {
        // Row already filled → skip to next row
        fillColumn(col, row + 1, cur, nxt, ways);
    } else {
        // Option 1: Place horizontal domino → fill this cell + same row in next col
        if (col + 1 < m)
            fillColumn(col, row + 1, cur, nxt | (1 << row), ways);

        // Option 2: Place vertical domino → fill this row and next row in same col
        if (row + 1 < n && !(cur & (1 << (row + 1))))
            fillColumn(col, row + 2, cur | (1 << row) | (1 << (row + 1)), nxt, ways);

        // Leaving the cell empty is NOT an option: every cell must be covered.
        // If neither domino fits, the recursion simply stops (no valid tiling here).
    }
}

int main() {
    cin >> n >> m;

    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1; // start: column 0, no pre-filled cells

    for (int col = 0; col < m; col++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!dp[col][mask]) continue;
            fillColumn(col, 0, mask, 0, dp[col][mask]);
        }
    }

    cout << dp[m][0] << "\n";

    /*
     * TC: O(M * 3^N) effective (valid profile transitions)
     * SC: O(M * 2^N)
     */
}
