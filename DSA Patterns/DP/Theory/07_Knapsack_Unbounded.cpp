/*
 * Unbounded Knapsack
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int knapsackUnbounded(vector<int>& wt, vector<int>& val, int W) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); i++)
        for (int w = wt[i]; w <= W; w++)   // forward ← key difference
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    return dp[W];
}

int main() {
    vector<int> w = {2, 3}, v = {3, 5};
    assert(knapsackUnbounded(w, v, 7) == 11);
    cout << "Unbounded Knapsack: all checks passed\n";
    return 0;
}
