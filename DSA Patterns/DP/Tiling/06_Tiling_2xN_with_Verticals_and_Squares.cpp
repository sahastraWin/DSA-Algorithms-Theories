/*
 * Problem: Count ways to tile a 2×N board using:
 * - 1×2 vertical dominoes (covers 2×1 area, i.e., 2 rows, 1 col)
 * - 2×2 squares (covers 2×2 area)
 *
 * Input: N = 4
 * Output: 5
 * dp[0]=1, dp[1]=1 (one vertical)
 * dp[2] = 2 (two verticals, or one 2x2 square)
 * dp[3] = dp[2]+dp[1] = 3
 * dp[4] = dp[3]+dp[2] = 5
 * NOTE: only VERTICAL dominoes are allowed here. If horizontal dominoes are allowed
 * too (LeetCode-style "2xN with dominoes and squares"), two columns can also be
 * filled by two horizontals, so dp[i] = dp[i-1] + 2*dp[i-2] and dp[4] = 11.
 *
 * Intuition:
 * - dp[i] = ways to tile 2×i board
 * - At column i, what's the rightmost tile placed?
 *   Option 1: One 2×1 vertical domino at column i
 *             → fills 2 rows of column i → dp[i-1] ways remaining
 *   Option 2: One 2×2 square covering columns i-1 and i
 *             → fills 2 rows of both columns → dp[i-2] ways remaining
 * - dp[i] = dp[i-1] + dp[i-2]
 * - Again Fibonacci! (Same recurrence as 2×N with 1×2 dominoes)
 * - The 2×2 square plays the role that "two horizontal 1×2 dominoes" played before
 *
 * GENERAL PATTERN:
 * Any tile that fills exactly k columns of a 2×N board
 * contributes dp[i-k] to dp[i].
 *
 * TC: O(N)
 * SC: O(1)
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

long long tiling2xNwithSquares(int n) {
    /*
     * Intuition:
     * - dp[i] = ways to tile 2 x i board with vertical dominoes and 2x2 squares
     * - Place at column i:
     *   → 1 vertical domino (fills col i): dp[i-1]
     *   → 1 2x2 square (fills cols i-1 and i): dp[i-2]
     * - dp[i] = dp[i-1] + dp[i-2]
     */
    if (n == 0) return 1;
    if (n == 1) return 1;

    long long prev2 = 1, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        long long curr = (prev1 + prev2) % MOD;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int main() {
    int n; cin >> n;
    cout << tiling2xNwithSquares(n) << "\n";

    /*
     * TC: O(N)
     * SC: O(1)
     */
}
