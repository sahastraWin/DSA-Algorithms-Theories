/*
 * ============================================================
 * QUESTION: Tiling DP — Domino Tiling of 2 x N Board
 * ============================================================
 * Count the number of ways to tile a 2 x n board using
 * 1 x 2 dominoes (placed either horizontally or vertically).
 * Output the answer modulo 1e9+7.
 *
 * Example:
 *   n = 1 → Output: 1   (one vertical domino)
 *   n = 2 → Output: 2   (two vertical OR two horizontal)
 *   n = 3 → Output: 3
 *   n = 4 → Output: 5
 *   (Pattern is Fibonacci: 1, 1, 2, 3, 5, 8, 13, ...)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - Think about what happens at column i (rightmost unfilled column):
 *
 *   OPTION 1: Place 1 VERTICAL domino at column i.
 *     → Columns 0..i-1 must be filled → dp[i-1] ways.
 *
 *   OPTION 2: Place 2 HORIZONTAL dominoes at columns i-1 and i
 *     (top row: one horizontal, bottom row: one horizontal).
 *     → Columns 0..i-2 must be filled → dp[i-2] ways.
 *
 *   No other configurations exist for 2 rows!
 *   dp[i] = dp[i-1] + dp[i-2]  ← FIBONACCI RECURRENCE
 *
 * - Base cases:
 *     dp[0] = 1  (empty board: 1 way = do nothing)
 *     dp[1] = 1  (1 column: only 1 vertical domino)
 *
 * SPACE OPTIMIZATION:
 * - Only prev2 and prev1 needed at any time → O(1) space.
 *
 * EXTENSION NOTE:
 * - For 3 x n or m x n boards, use PROFILE DP (bitmask per column).
 *   State = profile of which cells in current column are already
 *   filled by horizontal dominoes from the previous column.
 *   This generalizes to any number of rows with O(2^rows * n) time.
 *
 * ============================================================
 * TC: O(n)
 * SC: O(1)
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

int main()
{
    long long n;
    cin >> n;

    if (n == 0)
    {
        cout << 1 << "\n";
        return 0;
    }
    if (n == 1)
    {
        cout << 1 << "\n";
        return 0;
    }

    long long prev2 = 1; // dp[i-2]
    long long prev1 = 1; // dp[i-1]

    for (long long i = 2; i <= n; i++)
    {
        long long curr = (prev1 + prev2) % MOD;
        prev2 = prev1;
        prev1 = curr;
    }

    cout << prev1 << "\n";
    return 0;
}

/*
 * BONUS: Profile DP for m x n tiling (generalized)
 * -------------------------------------------------------
 * For a board with m rows and n columns:
 * - State: dp[col][mask] where mask = which cells in 'col' are
 *   pre-filled by horizontal dominoes extending from col-1.
 * - Transition: try to fill column 'col' using vertical and
 *   horizontal dominoes given the mask of pre-filled cells.
 * - Use recursive column-filling with bitmask to enumerate
 *   all valid ways to fill the column.
 * - TC: O(n * 2^m * 2^m), practical for small m.
 */
