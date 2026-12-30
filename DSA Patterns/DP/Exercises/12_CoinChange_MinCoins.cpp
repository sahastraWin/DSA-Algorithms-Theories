/*
=============================================================================
    DP PATTERN 12: COIN CHANGE (MIN COINS)
    Category: Knapsack Variants
    State: dp[amount] = min(dp[amount], 1 + dp[amount - coin])
=============================================================================
INTUITION:
  Given coin denominations and a target amount, find the minimum number
  of coins needed to make that amount (infinite supply of each coin).

  RECURRENCE:
    dp[0] = 0  (base: 0 coins needed for amount 0)
    dp[a] = min over all coins c: 1 + dp[a - c]  (if a >= c and dp[a-c] != INF)

  Think: to make amount a, try each coin c: use coin c once + solve for a-c.
  Take the minimum across all valid coins.

  RELATED: Coin Change 2 (count distinct ways) uses same structure but
  accumulates sums instead of minimums.

  TC: O(amount * n)   SC: O(amount)
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// Min coins to make amount
int coinChangeMin(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INF);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++)
        for (int c : coins)
            if (c <= a && dp[a - c] != INF)
                dp[a] = min(dp[a], 1 + dp[a - c]);
    return dp[amount] == INF ? -1 : dp[amount];
}

// Count ways to make amount (Coin Change 2)
int coinChangeWays(vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;
    for (int c : coins)
        for (int a = c; a <= amount; a++)
            dp[a] += dp[a - c];
    return dp[amount];
}

// Reconstruct which coins were used (min coins)
vector<int> coinChangeCoins(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INF), from(amount + 1, -1);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++)
        for (int c : coins)
            if (c <= a && dp[a - c] != INF && dp[a - c] + 1 < dp[a]) {
                dp[a] = dp[a - c] + 1;
                from[a] = c;
            }
    if (dp[amount] == INF) return {};
    vector<int> result;
    for (int a = amount; a > 0; a -= from[a])
        result.push_back(from[a]);
    return result;
}

int main() {
    vector<int> coins1 = {1, 5, 6, 9};
    cout << "Min coins for 11 (coins=[1,5,6,9]): " << coinChangeMin(coins1, 11) << "\n"; // Expected: 2 (5+6)

    vector<int> coins2 = {2};
    cout << "Min coins for 3 (coins=[2]):         " << coinChangeMin(coins2, 3) << "\n";  // Expected: -1

    vector<int> coins3 = {1, 2, 5};
    cout << "Min coins for 11 (coins=[1,2,5]):    " << coinChangeMin(coins3, 11) << "\n"; // Expected: 3

    cout << "\nCoin Change Ways:\n";
    vector<int> coins4 = {1, 2, 5};
    cout << "Ways to make 5 (coins=[1,2,5]): " << coinChangeWays(coins4, 5) << "\n"; // Expected: 4

    cout << "\nCoins used for amount=11 (coins=[1,5,6,9]): ";
    auto used = coinChangeCoins(coins1, 11);
    for (int c : used) cout << c << " ";
    cout << "\n";

    return 0;
}
