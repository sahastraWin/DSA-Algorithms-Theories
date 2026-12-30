/*
 * Problem: Given N balloons, each with a number on it.
 * Bursting balloon i gives coins = nums[i-1] * nums[i] * nums[i+1]
 * (product of itself and its neighbors at the time of bursting).
 * After bursting, neighbors become adjacent.
 * Find maximum coins you can collect by bursting all balloons.
 * Add virtual balloons with value 1 at both ends.
 *
 * Input:
 * N = 3
 * nums = [3, 1, 5, 8]  (after padding: [1, 3, 1, 5, 8, 1])
 *
 * Output: 167
 * Burst 1: coins = 3*1*5 = 15, array = [3,5,8]
 * Burst 5: coins = 3*5*8 = 120, array = [3,8]
 * Burst 3: coins = 1*3*8 = 24, array = [8]
 * Burst 8: coins = 1*8*1 = 8
 * Total = 15+120+24+8 = 167 ✓
 *
 * Intuition:
 * - KEY TRICK: Think about which balloon is burst LAST in [i..j],
 *   not which is burst FIRST
 * - Why last? When balloon k is the last one burst in [i..j]:
 *   → All other balloons in [i..j] are already gone
 *   → The neighbors of k at the time of its bursting are:
 *     the virtual balloon at i-1 and virtual balloon at j+1
 *   → Coins from bursting k = nums[i-1] * nums[k] * nums[j+1]
 *   → This is FIXED and doesn't depend on order within [i..j]!
 * - dp[i][j] = max coins from bursting all balloons in (i..j) exclusive
 *   (i and j are the "boundary" balloons that still exist when we process this)
 * - Try each k in (i,j) as the LAST balloon burst in this range:
 *   dp[i][j] = max(dp[i][k] + dp[k][j] + nums[i]*nums[k]*nums[j])
 *
 * WHY THIS WORKS:
 * By fixing the LAST balloon, we avoid the problem of
 * "changing neighbors" — since k is last, its neighbors
 * at burst time are exactly i and j (the boundaries).
 *
 * TC: O(N^3)
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

int dp[305][305];
int nums[305];
int n;

int burstBalloons(vector<int>& balloons) {
    /*
     * Intuition:
     * - Add 1 at both ends: nums = [1, ...original..., 1]
     * - dp[i][j] = max coins bursting all balloons strictly between i and j
     * - k = last balloon burst in range (i, j) exclusively
     * - When k is last: its neighbors are nums[i] and nums[j]
     *   (all others between i and j are already gone)
     * - coins from k = nums[i] * nums[k] * nums[j]
     * - dp[i][j] = max over k of: dp[i][k] + dp[k][j] + nums[i]*nums[k]*nums[j]
     * - Base: dp[i][j] = 0 when j - i <= 1 (no balloons between i and j)
     */
    n = balloons.size();

    // Add boundary balloons of value 1
    nums[0] = 1;
    for (int i = 0; i < n; i++) nums[i+1] = balloons[i];
    nums[n+1] = 1;
    n += 2;  // total including boundaries

    // dp[i][j] over open interval (i, j)
    // Base: dp[i][j] = 0 when no balloon between i and j

    // Fill by increasing gap (j - i)
    for (int gap = 2; gap < n; gap++) {
        for (int i = 0; i < n - gap; i++) {
            int j = i + gap;
            dp[i][j] = 0;

            // Try each k as the LAST balloon burst in (i, j)
            for (int k = i + 1; k < j; k++) {
                int coins = nums[i] * nums[k] * nums[j];
                dp[i][j] = max(dp[i][j],
                               dp[i][k] + dp[k][j] + coins);
            }
        }
    }

    return dp[0][n-1];  // burst all balloons between boundary 0 and n-1
}

int main() {
    int m; cin >> m;
    vector<int> balloons(m);
    for (int i = 0; i < m; i++) cin >> balloons[i];
    cout << burstBalloons(balloons) << "\n";

    /*
     * TC: O(N^3)
     * SC: O(N^2)
     */
}
