#include <bits/stdc++.h>
using namespace std;

long long maxSumNonOverlapping(vector<int>& nums, int m, int k) {
    int n = nums.size();
    const long long NEG = LLONG_MIN / 4;

    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];

    // dp[i][j] = best sum with exactly j subarrays inside the first i elements
    vector<vector<long long>> dp(n + 1, vector<long long>(m + 1, NEG));
    for (int i = 0; i <= n; i++) dp[i][0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i - 1][j]; // skip

            if (i >= k && dp[i - k][j - 1] != NEG) {
                long long windowSum = prefix[i] - prefix[i - k];
                dp[i][j] = max(dp[i][j], dp[i - k][j - 1] + windowSum);
            }
        }
    }
    return dp[n][m];
}

int main() {
    vector<int> nums = {1, 2, 1, 2, 6, 7, 5, 1};
    cout << maxSumNonOverlapping(nums, 3, 2) << "\n"; // 23
    return 0;
}

/*
🧠 INTUITION:
Either no chosen subarray ends at position i (carry dp[i-1][j]), or one does:
it covers [i-k, i-1], so the earlier j-1 subarrays must fit in the first i-k
elements. Prefix sums give the window sum in O(1).

⏱️ TC / SC:
Time O(n * m), Space O(n * m)
*/
