/*
 * Problem: Given N piles of stones in a row.
 * At each step, merge exactly 2 adjacent piles into one.
 * Cost = sum of stones in the two piles merged.
 * Find minimum total cost to merge all piles into one.
 *
 * Input:
 * N = 4
 * piles = [3, 5, 4, 2]  (prefix sums: [0,3,8,12,14])
 *
 * Output: 28
 * Merge 3,5 → 8  (cost 8),  piles=[8,4,2]
 * Merge 4,2 → 6  (cost 6),  piles=[8,6]
 * Merge 8,6 → 14 (cost 14), piles=[14]
 * Total = 8+6+14 = 28
 * Other orders are worse: 31 (4+2 first, then 5), 34 (left to right), 35 (5+4 first)
 *
 * Intuition:
 * - dp[i][j] = minimum cost to merge piles[i..j] into one pile
 * - Key insight: when we merge [i..j] into one pile,
 *   the LAST merge always costs sum(piles[i..j]) regardless of order
 *   (because the last merge combines two groups that together = all piles[i..j])
 * - So: dp[i][j] = min over k in [i, j-1] of:
 *   dp[i][k] + dp[k+1][j] + sum(piles[i..j])
 *   = sum(piles[i..j]) + min(dp[i][k] + dp[k+1][j])
 * - Precompute prefix sums for O(1) range sum queries
 * - Base: dp[i][i] = 0 (single pile, no merging)
 *
 * TC: O(N^3)
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int dp[505][505];
int prefix[505];
int n;

int stoneMerging(vector<int>& piles) {
    /*
     * Intuition:
     * - dp[i][j] = min cost to merge piles i..j into one
     * - Last merge of [i..j] at split k costs prefix[j+1]-prefix[i]
     *   (the total sum of all stones in range = cost of final merge)
     * - All sub-merges cost dp[i][k] + dp[k+1][j]
     * - dp[i][j] = sum(i..j) + min over k of dp[i][k]+dp[k+1][j]
     * - Base: dp[i][i] = 0
     */
    n = piles.size();

    // Build prefix sums
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i+1] = prefix[i] + piles[i];

    auto rangeSum = [&](int i, int j) {
        return prefix[j+1] - prefix[i];
    };

    // Base case
    for (int i = 0; i < n; i++) dp[i][i] = 0;

    // Fill by increasing length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;

            int totalCost = rangeSum(i, j);  // cost of final merge

            for (int k = i; k < j; k++) {
                dp[i][j] = min(dp[i][j],
                               dp[i][k] + dp[k+1][j] + totalCost);
            }
        }
    }
    return dp[0][n-1];
}

int main() {
    int n; cin >> n;
    vector<int> piles(n);
    for (int i = 0; i < n; i++) cin >> piles[i];
    cout << stoneMerging(piles) << "\n";

    /*
     * TC: O(N^3)
     * SC: O(N^2)
     */
}
