#include <bits/stdc++.h>
using namespace std;

int knapsackGrouped(vector<vector<pair<int, int>>>& groups, int W) {
    // groups[g] = list of (weight, value) pairs
    vector<int> dp(W + 1, 0);

    for (auto& group : groups) {
        // Capacity in REVERSE: at most one item per group
        for (int w = W; w >= 0; w--) {
            for (auto& [itemWeight, itemValue] : group) {
                if (itemWeight <= w) {
                    dp[w] = max(dp[w], dp[w - itemWeight] + itemValue);
                }
            }
        }
    }
    return dp[W];
}

int main() {
    vector<vector<pair<int, int>>> groups = {
        {{1, 15}, {3, 20}},
        {{2, 30}, {4, 45}}
    };
    cout << knapsackGrouped(groups, 5) << "\n"; // 60 (weight 1 + weight 4)
    return 0;
}

/*
🧠 INTUITION:
Within a group, every candidate reads dp[w - itemWeight] from a LOWER index,
which has not been updated yet in this group (because w goes downward). So at
most one item per group can contribute.

⏱️ TC / SC:
Time O(W * totalItems), Space O(W)
*/
