/*
 * Problem:
 * Given N items each with weight w[i] and value v[i],
 * knapsack capacity W, and integer K.
 * Find maximum value by selecting EXACTLY K items
 * with total weight <= W.
 *
 * Input:
 * N=4, W=5, K=2
 * weights = [1, 2, 3, 2]
 * values  = [2, 4, 5, 3]
 *
 * Output: 9
 * Select items 1 and 2 (0-indexed): w=2+3=5<=5, v=4+5=9, count=2 ✓
 *
 * Intuition:
 * - Standard 0/1 knapsack: dp[w] = max value with weight w
 * - Add dimension for count: dp[w][k] = max value using exactly k items, weight w
 * - Transition:
 *   Don't take item i: dp[w][k] stays
 *   Take item i: dp[w][k] = max(dp[w][k], dp[w-w[i]][k-1] + v[i])
 * - Process items one by one, iterate w and k backwards (0/1 property)
 * - Base: dp[0][0] = 0, all others = -INF (impossible)
 * - Answer: max(dp[w][K]) for w in [0..W]
 *
 * TC: O(N * W * K)
 * SC: O(W * K)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[j][k] = max value using exactly k items with total weight j
 * - Initialize dp[0][0] = 0, everything else = -INF (unreachable)
 * - For each item i: iterate j from W downto w[i], k from K downto 1
 *   dp[j][k] = max(dp[j][k], dp[j-w[i]][k-1] + v[i])
 * - Backward iteration: ensures each item used at most once
 * - -INF represents states that are impossible to reach with exactly k items
 * - Answer: max(dp[j][K]) for j in [0..W], skip -INF values
 */

int knapsackExactlyK(vector<int>& w, vector<int>& v, int W, int K) {
    int n = w.size();
    const int NEG_INF = INT_MIN / 2;

    // dp[j][k] = max value with exactly k items and weight exactly j
    vector<vector<int>> dp(W + 1, vector<int>(K + 1, NEG_INF));
    dp[0][0] = 0;  // 0 items, 0 weight: value = 0

    for (int i = 0; i < n; i++) {
        // Iterate backward: 0/1 knapsack (each item used at most once)
        for (int j = W; j >= w[i]; j--) {
            for (int k = K; k >= 1; k--) {
                if (dp[j - w[i]][k - 1] != NEG_INF) {
                    dp[j][k] = max(dp[j][k], dp[j - w[i]][k - 1] + v[i]);
                }
            }
        }
    }

    int ans = NEG_INF;
    for (int j = 0; j <= W; j++)
        ans = max(ans, dp[j][K]);

    return (ans == NEG_INF) ? -1 : ans;  // -1 if impossible
}

int main() {
    int n, W, K;
    cin >> n >> W >> K;
    vector<int> w(n), v(n);
    for (int i = 0; i < n; i++) cin >> w[i] >> v[i];
    cout << knapsackExactlyK(w, v, W, K) << "\n";

    /*
     * TC: O(N * W * K)
     * SC: O(W * K)
     */
}
