#include <bits/stdc++.h>
using namespace std;

int knapsack01(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();

    // dp[i][w] = max value using the first i items with capacity w
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];                       // skip
            if (weight[i - 1] <= w) {                      // take
                dp[i][w] = max(dp[i][w],
                               dp[i - 1][w - weight[i - 1]] + value[i - 1]);
            }
        }
    }
    return dp[n][W];
}

// 1D optimized — IMPORTANT: iterate capacity in REVERSE
int knapsack01Optimized(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<int> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        for (int w = W; w >= weight[i]; w--) {
            dp[w] = max(dp[w], dp[w - weight[i]] + value[i]);
        }
    }
    return dp[W];
}

int main() {
    vector<int> weight = {1, 3, 4, 5};
    vector<int> value = {1, 4, 5, 7};
    int W = 7;
    cout << knapsack01(weight, value, W) << "\n";          // 9
    cout << knapsack01Optimized(weight, value, W) << "\n"; // 9
    return 0;
}

/*
🧠 INTUITION:
For every item choose "take" or "skip". Reverse traversal is what makes the
1D version correct: dp[w - weight[i]] must still hold the PREVIOUS item's
state. Going forward would let dp[w - weight[i]] already include item i,
which means using it twice (that is unbounded behaviour).

⏱️ TC / SC:
2D : Time O(n * W), Space O(n * W)
1D : Time O(n * W), Space O(W)
*/
