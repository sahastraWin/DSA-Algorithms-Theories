#include <bits/stdc++.h>
using namespace std;

int knapsackUnbounded(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<int> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        // FORWARD traversal lets item i be reused
        for (int w = weight[i]; w <= W; w++) {
            dp[w] = max(dp[w], dp[w - weight[i]] + value[i]);
        }
    }
    return dp[W];
}

int main() {
    vector<int> weight = {1, 3, 4};
    vector<int> value = {15, 20, 30};
    int W = 4;
    cout << knapsackUnbounded(weight, value, W) << "\n"; // 60 (four items of weight 1)
    return 0;
}

/*
🧠 INTUITION:
Going forward, dp[w - weight[i]] may already include item i, and that is exactly
what we want because reuse is allowed.

⏱️ TC / SC:
Time O(n * W), Space O(W)
*/
