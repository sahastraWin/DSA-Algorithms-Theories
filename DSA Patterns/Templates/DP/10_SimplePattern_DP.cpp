/*
 * ============================================================
 * QUESTION: Generalized Climbing Stairs (Simple 1D DP Pattern)
 * ============================================================
 * You are climbing a staircase of n steps. From any step, you
 * can jump 1, 2, ..., or k steps forward. Count the DISTINCT
 * NUMBER OF WAYS to reach the top (step n) starting from step 0.
 *
 * Example (k=2, classic):
 *   n=4, k=2 → Output: 5
 *   Ways: (1111), (112), (121), (211), (22)
 *
 * Example (k=3):
 *   n=4, k=3 → Output: 7
 *   Ways: (1111),(112),(121),(211),(13),(31),(22)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - dp[i] = number of ways to reach step i.
 * - To reach step i, the last jump was from step i-1, i-2, ..., i-k.
 *   dp[i] = dp[i-1] + dp[i-2] + ... + dp[i-k]
 *
 * - NAIVE: O(n*k) — sum k previous values each time.
 * - OPTIMIZED: Use a SLIDING WINDOW SUM (prefix sum over a window of size k).
 *   Keep windowSum = dp[i-1] + dp[i-2] + ... + dp[max(0,i-k)]
 *   When computing dp[i]: dp[i] = windowSum
 *   Then: windowSum += dp[i]; if (i-k >= 0) windowSum -= dp[i-k];
 *   This makes each step O(1) → total O(n).
 *
 * - Base case: dp[0] = 1 (one way to be at start: do nothing).
 * - k=2 gives Fibonacci sequence: 1, 1, 2, 3, 5, 8, ...
 *
 * SPACE OPTIMIZATION:
 * - Full dp array is kept here for clarity.
 * - Can be reduced to O(k) by only keeping last k values.
 *
 * ============================================================
 * TC: O(n)   — sliding window sum, one pass
 * SC: O(n)   — dp array (reducible to O(k))
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main()
{
    long long n, k;
    cin >> n >> k;

    vector<long long> dp(n + 1, 0);
    dp[0] = 1; // base: 1 way to be at step 0

    long long windowSum = dp[0]; // sum of dp[i-k .. i-1]

    for (int i = 1; i <= n; i++)
    {
        dp[i] = windowSum % MOD;

        // Expand window: add current dp[i]
        windowSum = (windowSum + dp[i]) % MOD;

        // Shrink window: remove dp[i-k] if it falls out of window
        if (i - k >= 0)
        {
            windowSum = (windowSum - dp[i - k] + MOD) % MOD;
        }
    }

    cout << dp[n] << "\n";
    return 0;
}
