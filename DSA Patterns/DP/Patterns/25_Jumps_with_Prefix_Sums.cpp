#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

long long countJumpWays(int n, int k) {
    // dp[i] = number of ways to reach index i
    vector<long long> dp(n, 0);
    // prefix[i] = dp[0] + ... + dp[i]
    vector<long long> prefix(n, 0);

    dp[0] = 1;
    prefix[0] = 1;

    for (int i = 1; i < n; i++) {
        int low = max(0, i - k);
        long long rangeSum = prefix[i - 1] - (low > 0 ? prefix[low - 1] : 0);
        dp[i] = ((rangeSum % MOD) + MOD) % MOD;
        prefix[i] = (prefix[i - 1] + dp[i]) % MOD;
    }
    return dp[n - 1];
}

int main() {
    cout << countJumpWays(5, 2) << "\n"; // 5
    return 0;
}

/*
🧠 INTUITION:
dp[i] is a window sum of dp[i-k..i-1]. A prefix array turns any window sum into
one subtraction. The extra "+ MOD" keeps the value non-negative after modding.

⏱️ TC / SC:
Time O(n) (vs O(n*k)), Space O(n)
*/
