/*
=============================================================================
    DP PATTERN 11: UNBOUNDED KNAPSACK
    Category: Knapsack Variants
    State: dp[w] = max(dp[w], val[i] + dp[w - wt[i]])
=============================================================================
INTUITION:
  Same as 0/1 Knapsack but each item can be picked an unlimited number of times.

  KEY DIFFERENCE FROM 0/1:
    In 0/1 Knapsack, traverse weight from W down to wt[i] (avoid reuse).
    In Unbounded Knapsack, traverse weight from wt[i] UP to W (allow reuse).

  RECURRENCE:
    For each item i, for w from wt[i] to W:
      dp[w] = max(dp[w], val[i] + dp[w - wt[i]])

  Think: at weight w, for each item we might have used it multiple times.
  Traversing left to right allows re-using the same item.

  TC: O(n*W)   SC: O(W)
*/

#include <bits/stdc++.h>
using namespace std;

int unboundedKnapsack(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < n; i++)
        for (int w = wt[i]; w <= W; w++) // left to right: allows reuse
            dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
    return dp[W];
}

// Rod Cutting: cut a rod of length n to maximize profit
// price[i] = price for a piece of length i+1
int rodCutting(vector<int>& price, int n) {
    // This is unbounded knapsack: wt[i] = i+1, val[i] = price[i]
    vector<int> dp(n + 1, 0);
    for (int len = 1; len <= n; len++)
        for (int w = len; w <= n; w++)
            dp[w] = max(dp[w], price[len-1] + dp[w - len]);
    return dp[n];
}

// Coin Change (max coins variant) — max number of coins to make amount
int maxCoinsUnbounded(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, -1);
    dp[0] = 0;
    for (int coin : coins)
        for (int w = coin; w <= amount; w++)
            if (dp[w - coin] != -1)
                dp[w] = max(dp[w], dp[w - coin] + 1);
    return dp[amount];
}

int main() {
    cout << "Unbounded Knapsack:\n";
    vector<int> wt  = {1, 3, 4, 5};
    vector<int> val = {1, 4, 5, 7};
    int W = 8;
    cout << "  (W=8, wt=[1,3,4,5], val=[1,4,5,7]): " << unboundedKnapsack(wt, val, W) << "\n"; // Expected: 11

    cout << "\nRod Cutting:\n";
    vector<int> price = {1, 5, 8, 9, 10, 17, 17, 20}; // price[i] for length i+1
    cout << "  Rod n=8: " << rodCutting(price, 8) << "\n"; // Expected: 22

    cout << "\nMax Coins (Unbounded):\n";
    vector<int> coins = {1, 5, 6, 9};
    cout << "  Max coins for 11: " << maxCoinsUnbounded(coins, 11) << "\n"; // Expected: 2 (5+6 or 5+6)

    return 0;
}
