#include <bits/stdc++.h>
using namespace std;

int knapsackBounded(vector<int>& weight, vector<int>& value, vector<int>& cnt, int W) {
    int n = weight.size();
    vector<int> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        int remaining = cnt[i];
        int multiplier = 1;

        while (remaining > 0) {
            int take = min(multiplier, remaining);
            int bundledWeight = take * weight[i];
            int bundledValue = take * value[i];
            remaining -= take;
            multiplier *= 2;

            // Treat the bundle as a single 0/1 item (reverse traversal)
            for (int w = W; w >= bundledWeight; w--) {
                dp[w] = max(dp[w], dp[w - bundledWeight] + bundledValue);
            }
        }
    }
    return dp[W];
}

int main() {
    vector<int> weight = {2, 3};
    vector<int> value = {3, 5};
    vector<int> cnt = {2, 1};
    int W = 7;
    cout << knapsackBounded(weight, value, cnt, W) << "\n"; // 11 (2 + 2 + 3)
    return 0;
}

/*
🧠 INTUITION:
Any number from 0..cnt can be written as a subset-sum of {1, 2, 4, ..., rest}.
So an item with cnt copies becomes about log(cnt) independent 0/1 items.

⏱️ TC / SC:
Time O(n * W * log(max_cnt)), Space O(W)
*/
