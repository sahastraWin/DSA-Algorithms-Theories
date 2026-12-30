/*
 * Problem: Count the number of ways to tile a 3×N board
 * using 1×2 dominoes. Note: N must be even (else answer=0).
 *
 * Input: N = 2
 * Output: 3   (3 rows, 2 columns)
 * Way 1: three horizontal dominoes stacked, one per row
 * Way 2: horizontal on row 0, two verticals below it
 * Way 3: two verticals on rows 0-1, horizontal on row 2
 *
 * Intuition:
 * - 3×N is trickier: can't use pure Fibonacci
 * - State: after placing tiles in column i,
 *   which cells in column i+1 are ALREADY filled?
 * - Since 3 rows: 8 possible states (2^3 bitmask)
 * - dp[i][mask] = ways to tile columns 0..i-1 completely,
 *   where 'mask' = which cells in column i are pre-filled
 *   (filled by horizontal dominoes from column i-1)
 * - Transition: recursively fill column i from top to bottom,
 *   deciding for each empty cell: place horizontal (fills next col)
 *   or place vertical (fills row below in same col)
 *   or must be filled later by vertical from row above
 *
 * Profile DP approach:
 * - Precompute all valid transitions: (in_mask) → list of (out_mask)
 *   in_mask: cells already filled in current column
 *   out_mask: cells we fill in next column (by placing H dominoes)
 *   For remaining empty cells in current column: must fill with V dominoes
 *   (meaning they pair with cell below them in same column)
 *
 * TC: O(N * 2^3 * 2^3) = O(N * 64) = O(N)
 * SC: O(2^3) = O(8)
 */

#include <bits/stdc++.h>
using namespace std;

const int ROWS = 3;
vector<int> transitions[1 << ROWS]; // transitions[in_mask] = list of out_masks

// Recursively compute valid transitions for a column
// row: current row being processed (0 to ROWS-1)
// in_mask: which cells in current col are pre-filled (from prev col H dominos)
// out_mask: which cells in next col we fill (by placing H dominos now)
void computeTransitions(int row, int in_mask, int out_mask) {
    if (row == ROWS) {
        // Full column processed: this (in_mask -> out_mask) is valid
        transitions[in_mask].push_back(out_mask);
        return;
    }

    if (in_mask & (1 << row)) {
        // Cell (row) already filled → move to next row
        computeTransitions(row + 1, in_mask, out_mask);
    } else {
        // Cell (row) is empty: two options

        // Option 1: Place HORIZONTAL domino → fills this cell in next col
        computeTransitions(row + 1, in_mask, out_mask | (1 << row));

        // Option 2: Place VERTICAL domino → fills this row AND next row in same col
        // Only if next row exists AND next row is also empty in in_mask
        if (row + 1 < ROWS && !(in_mask & (1 << (row + 1)))) {
            computeTransitions(row + 2, in_mask, out_mask);
            // We "consume" row and row+1 with one vertical domino (no out_mask change)
        }
    }
}

long long tiling3xN(int n) {
    if (n % 2 != 0) return 0;  // odd N: impossible

    // Precompute transitions
    for (int mask = 0; mask < (1 << ROWS); mask++)
        computeTransitions(0, mask, 0);

    // dp[mask] = ways to have current column with 'mask' pre-filled
    vector<long long> dp(1 << ROWS, 0);
    dp[0] = 1;  // start: no cells pre-filled

    for (int col = 0; col < n; col++) {
        vector<long long> ndp(1 << ROWS, 0);
        for (int in_mask = 0; in_mask < (1 << ROWS); in_mask++) {
            if (!dp[in_mask]) continue;
            for (int out_mask : transitions[in_mask]) {
                ndp[out_mask] += dp[in_mask];
            }
        }
        dp = ndp;
    }

    return dp[0];  // after N columns, no spillover into column N
}

int main() {
    int n; cin >> n;
    cout << tiling3xN(n) << "\n";

    /*
     * TC: O(N * 4^ROWS) = O(N * 64) = O(N)
     * SC: O(2^ROWS) = O(8)
     */
}
