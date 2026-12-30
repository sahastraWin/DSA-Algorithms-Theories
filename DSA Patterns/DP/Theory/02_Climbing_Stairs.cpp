/*
 * Climbing Stairs / Coin Change Variations
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int climbStairs(int n) {
    if (n <= 1) return 1;
    vector<int> dp(n + 1);
    dp[0] = 1; dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

int climbStairsK(int n, vector<int>& steps) {
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int s : steps)
            if (i - s >= 0)
                dp[i] += dp[i - s];
    return dp[n];
}

int main() {
    vector<int> s = {1, 2, 5};
    assert(climbStairs(5) == 8 && climbStairsK(5, s) == 9);
    cout << "Climbing Stairs / Coin Change Variations: all checks passed\n";
    return 0;
}
