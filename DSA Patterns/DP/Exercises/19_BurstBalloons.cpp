/*
=============================================================================
    DP PATTERN 19: BURST BALLOONS
    Category: Interval DP
    State: dp[i][j] = max coins from bursting balloons in range (i,j) exclusive
=============================================================================
INTUITION:
  Given n balloons with values, burst all to maximize coins.
  Bursting balloon k (with left neighbor l, right neighbor r) gives:
    nums[l] * nums[k] * nums[r] coins.
  After bursting k, l and r become adjacent.

  KEY INSIGHT: Instead of "which to burst first" (hard — changes neighbors),
  think "which to burst LAST" in interval [i..j].
  If k is the LAST balloon burst in (i,j):
    - When k is burst, its neighbors are the boundaries i and j (already gone).
    - Coins = nums[i] * nums[k] * nums[j]
    - Plus: dp[i][k] + dp[k][j] (optimal for subproblems on left and right)

  TRICK: Pad nums with 1s on both ends (nums[-1] = nums[n] = 1).
  Use open interval (i,j) — i and j are NOT burst, only balloons strictly inside.

  TC: O(n^3)   SC: O(n^2)
*/

#include <bits/stdc++.h>
using namespace std;

int maxCoins(vector<int>& nums) {
    int n = nums.size();
    // Pad with 1s on both ends
    vector<int> a;
    a.push_back(1);
    for (int x : nums) if (x > 0) a.push_back(x); // optional: remove 0s
    a.push_back(1);

    // Recalculate n after potential filtering
    int m = a.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));

    // len = number of balloons strictly inside interval (i, j)
    for (int len = 1; len <= m - 2; len++) {
        for (int i = 0; i <= m - 2 - len; i++) {
            int j = i + len + 1;
            for (int k = i + 1; k < j; k++) {
                // k is the LAST balloon burst in (i, j)
                int coins = a[i] * a[k] * a[j];
                dp[i][j] = max(dp[i][j], dp[i][k] + coins + dp[k][j]);
            }
        }
    }
    return dp[0][m-1];
}

int main() {
    cout << "Burst Balloons:\n";

    vector<int> b1 = {3, 1, 5, 8};
    cout << "  [3,1,5,8]: " << maxCoins(b1) << "\n"; // Expected: 167

    vector<int> b2 = {1, 5};
    cout << "  [1,5]:     " << maxCoins(b2) << "\n"; // Expected: 10

    vector<int> b3 = {1, 2, 3, 4, 5};
    cout << "  [1,2,3,4,5]: " << maxCoins(b3) << "\n"; // Expected: 110

    return 0;
}
