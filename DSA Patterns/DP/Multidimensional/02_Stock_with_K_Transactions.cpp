/*
 * Problem:
 * Given prices[] of a stock on N days and integer K,
 * find maximum profit with AT MOST K buy-sell transactions.
 * You must sell before buying again (no overlapping transactions).
 * Each transaction = one buy + one sell.
 *
 * Input:
 * N=6, K=2
 * prices = [3, 2, 6, 5, 0, 3]
 *
 * Output: 7
 * Transaction 1: Buy at day 1 (price=2), sell at day 2 (price=6) → profit=4
 * Transaction 2: Buy at day 4 (price=0), sell at day 5 (price=3) → profit=3
 * Total = 7 ✓
 *
 * Intuition:
 * - State: dp[i][j][held]
 *   i    = day index (0 to N-1)
 *   j    = number of transactions COMPLETED so far (0 to K)
 *   held = 0: don't currently hold a stock
 *          1: currently holding a stock
 * - Transition:
 *   If held == 0 (not holding):
 *     → REST:  dp[i+1][j][0] = dp[i][j][0]  (do nothing)
 *     → BUY:   dp[i+1][j][1] = dp[i][j][0] - prices[i]  (buy today)
 *   If held == 1 (holding stock):
 *     → REST:  dp[i+1][j][1] = dp[i][j][1]  (hold)
 *     → SELL:  dp[i+1][j+1][0] = dp[i][j][1] + prices[i]  (sell today, complete transaction)
 * - Base: dp[0][0][0] = 0, dp[0][0][1] = -prices[0] (buy on day 0)
 *         all others = -INF (invalid)
 * - Answer: max over j in [0..K] of dp[N][j][0]
 *
 * OPTIMIZED: Use 2D array dp[j][held], iterate over days
 * Count transaction when SELLING (j increments on sell)
 *
 * TC: O(N * K)
 * SC: O(K) with space optimization
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[j][0] = max profit having completed j transactions, NOT holding stock
 * - dp[j][1] = max profit having completed j transactions, HOLDING stock
 * - Count a "transaction" when we SELL (buy+sell = 1 transaction)
 * - For each day, update in reverse order of j (or use separate arrays)
 * - Key transitions:
 *   buy:  dp[j][1] = max(dp[j][1], dp[j][0] - price)
 *         (use a transaction-in-progress: we bought, haven't sold yet)
 *   sell: dp[j+1][0] = max(dp[j+1][0], dp[j][1] + price)
 *         (complete the j-th transaction by selling)
 * - Special case: K >= N/2 → unlimited transactions
 *   (at most N/2 profitable transactions possible)
 */

int maxProfitKTransactions(vector<int>& prices, int K) {
    int n = prices.size();
    if (n == 0 || K == 0) return 0;

    // If K >= n/2: unlimited transactions (greedy)
    if (K >= n / 2) {
        int profit = 0;
        for (int i = 1; i < n; i++)
            if (prices[i] > prices[i-1])
                profit += prices[i] - prices[i-1];
        return profit;
    }

    const int NEG_INF = INT_MIN / 2;
    // dp[j][0] = max profit with j completed transactions, not holding
    // dp[j][1] = max profit with j completed transactions, holding
    vector<vector<int>> dp(K + 1, vector<int>(2, NEG_INF));
    dp[0][0] = 0;  // 0 transactions done, not holding: profit = 0

    for (int i = 0; i < n; i++) {
        // Iterate j in REVERSE to avoid using updated values in same day
        for (int j = K; j >= 0; j--) {
            // Sell: complete transaction j → move to j+1 completed
            if (j < K && dp[j][1] != NEG_INF) {
                dp[j+1][0] = max(dp[j+1][0], dp[j][1] + prices[i]);
            }
            // Buy: start a new transaction (still j completed)
            if (dp[j][0] != NEG_INF) {
                dp[j][1] = max(dp[j][1], dp[j][0] - prices[i]);
            }
        }
    }

    int ans = 0;
    for (int j = 0; j <= K; j++)
        if (dp[j][0] != NEG_INF)
            ans = max(ans, dp[j][0]);
    return ans;
}

int main() {
    int n, K;
    cin >> n >> K;
    vector<int> prices(n);
    for (int i = 0; i < n; i++) cin >> prices[i];
    cout << maxProfitKTransactions(prices, K) << "\n";

    /*
     * TC: O(N * K)
     * SC: O(K)
     */
}
