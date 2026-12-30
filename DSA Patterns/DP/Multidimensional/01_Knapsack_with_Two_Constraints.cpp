/*
 * Problem:
 * Given N items, each with weight w[i], volume v[i], and profit p[i].
 * A knapsack has maximum weight capacity W and maximum volume capacity V.
 * Find the maximum profit by selecting items such that:
 * total weight <= W AND total volume <= V.
 * Each item can be taken at most once (0/1 knapsack).
 *
 * Input:
 * N=3, W=4, V=3
 * weights  = [2, 3, 1]
 * volumes  = [1, 2, 3]
 * profits  = [4, 5, 3]
 *
 * Output: 5
 * Items (w,v,p): 0=(2,1,4), 1=(3,2,5), 2=(1,3,3)
 * 0+1: weight 5 > 4 → invalid
 * 0+2: volume 4 > 3 → invalid
 * 1+2: volume 5 > 3 → invalid
 * Best single item: item 1 with profit 5
 *
 * Intuition:
 * - Standard 0/1 knapsack has dp[i][w] = max profit using first i items, weight w
 * - With TWO constraints (weight AND volume), add another dimension:
 *   dp[i][j][k] = max profit using first i items,
 *                 with exactly j weight used and k volume used
 * - Transition: for item i (0-indexed):
 *   Don't take: dp[i+1][j][k] = dp[i][j][k]
 *   Take:       dp[i+1][j+w[i]][k+v[i]] = dp[i][j][k] + p[i]
 *              (only if j+w[i]<=W and k+v[i]<=V)
 * - Answer: max over all j<=W, k<=V of dp[N][j][k]
 * - OPTIMIZE: use 2D dp[j][k] and iterate items in outer loop
 *   process j from W downto 0 and k from V downto 0 (0/1 property)
 *
 * TC: O(N * W * V)
 * SC: O(W * V) with space optimization
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[j][k] = max profit with weight capacity j and volume capacity k
 * - For each item i, iterate j from W downto w[i], k from V downto v[i]
 *   (backward iteration ensures each item used at most once — 0/1 property)
 * - dp[j][k] = max(dp[j][k], dp[j-w[i]][k-v[i]] + p[i])
 * - This is the standard 2D knapsack (two resource constraints)
 * - Backward iteration: critical for 0/1 knapsack
 *   Forward iteration would be unbounded knapsack (items reusable)
 */

int knapsack2D(vector<int>& w, vector<int>& v, vector<int>& p, int W, int V) {
    int n = w.size();
    // dp[j][k] = max profit with weight capacity j, volume capacity k
    vector<vector<int>> dp(W + 1, vector<int>(V + 1, 0));

    for (int i = 0; i < n; i++) {
        // Iterate BACKWARD to ensure each item used at most once
        for (int j = W; j >= w[i]; j--) {
            for (int k = V; k >= v[i]; k--) {
                dp[j][k] = max(dp[j][k], dp[j - w[i]][k - v[i]] + p[i]);
            }
        }
    }

    int ans = 0;
    for (int j = 0; j <= W; j++)
        for (int k = 0; k <= V; k++)
            ans = max(ans, dp[j][k]);
    return ans;
}

int main() {
    int n, W, V;
    cin >> n >> W >> V;
    vector<int> w(n), v(n), p(n);
    for (int i = 0; i < n; i++) cin >> w[i] >> v[i] >> p[i];
    cout << knapsack2D(w, v, p, W, V) << "\n";

    /*
     * TC: O(N * W * V)
     * SC: O(W * V)
     */
}
