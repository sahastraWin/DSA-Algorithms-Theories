/*
 * Coin Change - Count Ways
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long coinChangeWays(vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;
    // Iterate coins in outer loop → counts combinations (not permutations)
    for (int c : coins)
        for (int w = c; w <= amount; w++)
            dp[w] += dp[w - c];
    return dp[amount];
}

int main() {
    vector<int> c = {1, 2, 5};
    assert(coinChangeWays(c, 5) == 4);
    cout << "Coin Change: all checks passed\n";
    return 0;
}
