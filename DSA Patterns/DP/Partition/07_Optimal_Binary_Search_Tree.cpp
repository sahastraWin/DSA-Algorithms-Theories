/*
 * Problem: Given N keys in sorted order and their search frequencies,
 * build a Binary Search Tree that minimizes the total search cost.
 * Cost of searching key i = depth(i) + 1 (root is depth 0).
 * Total cost = sum of freq[i] * (depth[i] + 1) for all i.
 *
 * Input:
 * N = 4
 * keys = [10, 20, 30, 40]
 * freq = [4,  2,  6,  3]
 *
 * Output: 26
 *
 * Intuition:
 * - dp[i][j] = minimum cost BST for keys[i..j]
 * - Try each key k as the ROOT of BST for [i..j]:
 *   → Left subtree: keys[i..k-1] (all smaller than k)
 *   → Right subtree: keys[k+1..j] (all larger than k)
 * - When subtree becomes part of a larger tree,
 *   ALL keys in it go one level deeper → cost increases by sum(freq[i..j])
 * - dp[i][j] = min over k of:
 *   dp[i][k-1] + dp[k+1][j] + sum(freq[i..j])
 *   (left cost + right cost + extra level cost for all keys in [i..j])
 * - sum(freq[i..j]) is constant for fixed i,j → precompute prefix sums
 * - Base: dp[i][i] = freq[i] (single key: cost = freq[i] at depth 0+1=1)
 *         dp[i][i-1] = 0 (empty tree)
 *
 * TC: O(N^3)
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int dp[105][105];
int prefix[105];
int n;

int optimalBST(vector<int>& freq) {
    /*
     * Intuition:
     * - dp[i][j] = min cost BST for keys i..j
     * - Choose root k: left subtree [i..k-1], right subtree [k+1..j]
     * - Rooting at k adds depth-1 cost = sum(freq[i..j]) to all nodes
     * - dp[i][j] = sum(freq[i..j]) + min over k of (dp[i][k-1] + dp[k+1][j])
     * - Base: dp[i][i] = freq[i], dp[i][i-1] = 0
     */
    n = freq.size();

    // Prefix sums for range frequency queries
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i+1] = prefix[i] + freq[i];

    auto rangeFreq = [&](int i, int j) -> int {
        if (i > j) return 0;
        return prefix[j+1] - prefix[i];
    };

    // Base: empty intervals
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++)
            dp[i][j] = 0;

    // Base: single keys
    for (int i = 0; i < n; i++) dp[i][i] = freq[i];

    // Fill by increasing length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;

            int totalFreq = rangeFreq(i, j);  // added cost when this becomes subtree

            for (int k = i; k <= j; k++) {
                int leftCost  = (k > i) ? dp[i][k-1] : 0;
                int rightCost = (k < j) ? dp[k+1][j] : 0;
                dp[i][j] = min(dp[i][j], leftCost + rightCost + totalFreq);
            }
        }
    }
    return dp[0][n-1];
}

int main() {
    int n; cin >> n;
    vector<int> freq(n);
    for (int i = 0; i < n; i++) cin >> freq[i];
    cout << optimalBST(freq) << "\n";

    /*
     * TC: O(N^3)
     * SC: O(N^2)
     */
}
