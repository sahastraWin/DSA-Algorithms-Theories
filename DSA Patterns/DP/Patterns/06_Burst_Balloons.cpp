#include <bits/stdc++.h>
using namespace std;

int maxCoins(vector<int>& nums) {
    int n = nums.size();

    // Pad with 1 at both ends
    vector<int> balloons(n + 2, 1);
    for (int i = 0; i < n; i++) balloons[i + 1] = nums[i];

    int paddedSize = n + 2;

    // dp[i][j] = max coins bursting all balloons strictly between i and j
    vector<vector<int>> dp(paddedSize, vector<int>(paddedSize, 0));

    for (int len = 2; len < paddedSize; len++) {
        for (int i = 0; i + len < paddedSize; i++) {
            int j = i + len;

            // k = the LAST balloon burst inside (i, j)
            for (int k = i + 1; k < j; k++) {
                int coins = balloons[i] * balloons[k] * balloons[j]
                          + dp[i][k] + dp[k][j];
                dp[i][j] = max(dp[i][j], coins);
            }
        }
    }
    return dp[0][paddedSize - 1];
}

int main() {
    vector<int> nums = {3, 1, 5, 8};
    cout << maxCoins(nums) << "\n"; // 167
    return 0;
}

/*
🧠 INTUITION:
If k is burst last in (i, j), its neighbours at that moment are exactly i and j
(everything else is already gone). The left (i,k) and right (k,j) sub-problems
become independent, which is the property forward thinking lacks.

⏱️ TC / SC:
Time O(n^3), Space O(n^2)
*/
