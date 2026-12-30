/*
 * 0/1 Knapsack
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int knapsack01(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];  // skip item i
            if (w >= wt[i - 1])
                dp[i][w] = max(dp[i][w], dp[i - 1][w - wt[i - 1]] + val[i - 1]);
        }
    }
    return dp[n][W];
}

int knapsack01Opt(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<int> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        // Reverse iteration prevents using item i twice
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    }
    return dp[W];
}

int main() {
    vector<int> w = {1, 3, 4, 5}, v = {1, 4, 5, 7};
    assert(knapsack01(w, v, 7) == 9 && knapsack01Opt(w, v, 7) == 9);
    cout << "0/1 Knapsack: all checks passed\n";
    return 0;
}
