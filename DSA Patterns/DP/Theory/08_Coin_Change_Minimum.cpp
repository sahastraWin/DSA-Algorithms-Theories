/*
 * Coin Change - Minimum Coins
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;
    for (int w = 1; w <= amount; w++) {
        for (int c : coins) {
            if (c <= w && dp[w - c] != INT_MAX)
                dp[w] = min(dp[w], dp[w - c] + 1);
        }
    }
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main() {
    vector<int> c = {1, 3, 4}, d = {2};
    assert(coinChange(c, 6) == 2 && coinChange(d, 3) == -1);
    cout << "Coin Change: all checks passed\n";
    return 0;
}
