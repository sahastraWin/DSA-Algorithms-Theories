/*
=============================================================================
    DP PATTERN 10: 0/1 KNAPSACK
    Category: Knapsack Variants
    State: dp[i][w] = max(dp[i-1][w], val[i] + dp[i-1][w-wt[i]])
=============================================================================
INTUITION:
  Given items with weight and value, and a knapsack of capacity W,
  maximize total value. Each item can be taken at most once (0 or 1).

  CHOICES AT EACH ITEM i:
    Skip item i:  dp[i][w] = dp[i-1][w]
    Take item i:  dp[i][w] = val[i] + dp[i-1][w - wt[i]]  (if w >= wt[i])
  Take the max of both.

  SPACE OPTIMIZATION:
    Use 1D array and iterate w from W down to wt[i].
    Traversing backwards ensures we only use each item once.

  RECONSTRUCTION: trace back through the 2D table to find which items taken.

  TC: O(n*W)   SC: O(n*W) or O(W) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

// 2D DP (allows reconstruction)
int knapsack01(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w]; // skip item i
            if (w >= wt[i-1])
                dp[i][w] = max(dp[i][w], val[i-1] + dp[i-1][w - wt[i-1]]);
        }
    }
    return dp[n][W];
}

// Space-optimized 1D DP
int knapsack01Optimized(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < n; i++)
        for (int w = W; w >= wt[i]; w--) // right to left!
            dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
    return dp[W];
}

// Reconstruct which items are chosen
vector<int> knapsackItems(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];
            if (w >= wt[i-1])
                dp[i][w] = max(dp[i][w], val[i-1] + dp[i-1][w - wt[i-1]]);
        }
    // Traceback
    vector<int> chosen;
    int w = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            chosen.push_back(i - 1); // 0-indexed item
            w -= wt[i-1];
        }
    }
    return chosen;
}

int main() {
    vector<int> wt  = {1, 3, 4, 5};
    vector<int> val = {1, 4, 5, 7};
    int W = 7;

    cout << "0/1 Knapsack (W=7, items: wt=[1,3,4,5], val=[1,4,5,7]):\n";
    cout << "  Max value (2D):        " << knapsack01(wt, val, W) << "\n"; // Expected: 9
    cout << "  Max value (optimized): " << knapsack01Optimized(wt, val, W) << "\n"; // Expected: 9

    auto items = knapsackItems(wt, val, W);
    cout << "  Items chosen (0-indexed): ";
    for (int i : items) cout << i << " (wt=" << wt[i] << ", val=" << val[i] << ") ";
    cout << "\n";

    return 0;
}
