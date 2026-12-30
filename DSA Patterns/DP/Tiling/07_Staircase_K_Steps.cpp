/*
 * Problem: A staircase has N steps. You can climb 1, 2, or 3 steps at a time.
 * Count the number of distinct ways to reach the top.
 * This is equivalent to tiling 1×N with tiles of size 1, 2, or 3.
 *
 * Input: N = 4
 * Output: 7
 * Ways: 1+1+1+1, 1+1+2, 1+2+1, 2+1+1, 2+2, 1+3, 3+1
 *
 * Input: N = 5
 * Output: 13
 *
 * Intuition:
 * - dp[i] = ways to tile 1×i board with tiles {1,2,3}
 * - Last tile placed has size 1, 2, or 3:
 *   dp[i] = dp[i-1] + dp[i-2] + dp[i-3]
 * - Base: dp[0]=1, dp[1]=1, dp[2]=2, dp[3]=4
 * - This is "Tribonacci" sequence
 *
 * GENERALIZATION to K steps:
 * dp[i] = dp[i-1] + dp[i-2] + ... + dp[i-k]
 * Can compute with sliding window sum: O(N) time
 *
 * TC: O(N)
 * SC: O(K) with sliding window
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

long long staircaseTiling(int n, int k) {
    /*
     * Intuition:
     * - dp[i] = ways to reach step i using jumps of size 1..k
     * - dp[i] = sum of dp[i-1] + dp[i-2] + ... + dp[i-k]
     * - Use sliding window sum for O(N) computation
     * - windowSum = sum of last k dp values
     * - dp[i] = windowSum (when i >= k)
     */
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;  // base: 1 way to be at ground (step 0)

    long long windowSum = 1;  // sum of dp[0..k-1] initially just dp[0]

    for (int i = 1; i <= n; i++) {
        dp[i] = windowSum % MOD;
        windowSum += dp[i];
        if (i >= k) windowSum -= dp[i - k];  // remove element leaving window
        windowSum = (windowSum % MOD + MOD) % MOD;
    }
    return dp[n];
}

int main() {
    int n, k;
    cin >> n >> k;
    cout << staircaseTiling(n, k) << "\n";

    /*
     * TC: O(N)
     * SC: O(N) dp array, O(1) extra with rolling
     */
}
