/*
 * ============================================================
 * QUESTION: Matrix Chain Multiplication (Partition / Interval DP)
 * ============================================================
 * Given n matrices A0, A1, ..., A(n-1) where matrix Ai has
 * dimensions p[i] x p[i+1], find the MINIMUM NUMBER of scalar
 * multiplications needed to compute the product A0*A1*...*A(n-1).
 * (You can parenthesize in any order you like.)
 *
 * Example:
 *   n = 3 matrices with dimensions array p = [40, 20, 30, 10]
 *   Matrix A0: 40x20, A1: 20x30, A2: 30x10
 *   Output: 26000  (optimal: (A0*(A1*A2)) costs 20*30*10 + 40*20*10 = 6000+8000... 
 *                   actually (A0*A1)*A2 = 40*20*30 + 40*30*10 = 24000+12000=36000;
 *                   A0*(A1*A2) = 20*30*10 + 40*20*10 = 6000+8000 = 14000+12000=26000)
 *
 * ============================================================
 * INTUITION (How to Think - Interval DP):
 * ============================================================
 * - dp[i][j] = min cost to multiply matrices i through j (0-indexed).
 * - For a chain of matrices from i to j, we try EVERY split point k
 *   where we split into left-half (i..k) and right-half (k+1..j):
 *     cost of split at k = dp[i][k] + dp[k+1][j] + p[i]*p[k+1]*p[j+1]
 *     (multiply two results: left has dim p[i]xp[k+1], right has p[k+1]xp[j+1])
 *   dp[i][j] = min over all k in [i, j-1]
 *
 * - Base case: dp[i][i] = 0 (single matrix, no multiplication needed).
 * - Fill by INCREASING CHAIN LENGTH (len = 2, 3, ..., n).
 *   This ensures dp[i][k] and dp[k+1][j] are already computed.
 * - Key insight: Interval DP pattern → solve smaller intervals first,
 *   build up to the full interval [0, n-1].
 *
 * ============================================================
 * TC: O(n^3)   — n^2 states, n choices per state
 * SC: O(n^2)   — dp table
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; // number of matrices
    cin >> n;

    // p[i] = row count of matrix i; p[i+1] = col count of matrix i
    // So p has n+1 elements
    vector<long long> p(n + 1);
    for (int i = 0; i <= n; i++) cin >> p[i];

    // dp[i][j] = min multiplications for matrices i..j (0-indexed)
    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    // Fill by increasing chain length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;

            // Try every split point k
            for (int k = i; k < j; k++) {
                long long cost = dp[i][k]
                               + dp[k+1][j]
                               + p[i] * p[k+1] * p[j+1];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }

    cout << dp[0][n-1] << "\n";
    return 0;
}
