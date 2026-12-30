/*
 * Burst Balloons
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int maxCoins(vector<int>& arr) {
    int n = arr.size();
    // Add boundary 1s
    vector<int> nums = {1};
    for (int x : arr) nums.push_back(x);
    nums.push_back(1);

    int m = nums.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));

    // l = gap between i and j (at least 2 for a balloon to exist between)
    for (int l = 2; l < m; l++) {
        for (int i = 0; i < m - l; i++) {
            int j = i + l;
            for (int k = i + 1; k < j; k++) {
                dp[i][j] = max(dp[i][j],
                    dp[i][k] + nums[i] * nums[k] * nums[j] + dp[k][j]);
            }
        }
    }
    return dp[0][m - 1];
}

int main() {
    vector<int> a = {3, 1, 5, 8};
    assert(maxCoins(a) == 167);
    cout << "Burst Balloons: all checks passed\n";
    return 0;
}
