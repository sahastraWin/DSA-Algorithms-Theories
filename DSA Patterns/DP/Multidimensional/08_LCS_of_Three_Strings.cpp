/*
 * Problem:
 * Given strings S (length N) and T (length M), and integers P and Q.
 * Find length of longest common subsequence of S and T such that:
 * - The subsequence uses AT MOST P characters from S
 * - The subsequence uses AT MOST Q characters from T
 * (In standard LCS, P=N and Q=M)
 *
 * Since P<=N and Q<=M always, this reduces to standard LCS.
 * GENERALIZATION: Given 4 strings A,B,C,D, find longest string
 * that is subsequence of all 4.
 *
 * We implement: LCS of 3 strings (true 3D DP).
 *
 * Problem (Revised): Given 3 strings A, B, C, find the length
 * of their Longest Common Subsequence.
 *
 * Input:
 * A = "geeks"
 * B = "geeksfor"
 * C = "geeksforgeeks"
 *
 * Output: 5  (LCS = "geeks")
 *
 * Intuition:
 * - Extend standard LCS (2 strings) to 3 strings
 * - dp[i][j][k] = LCS length of A[0..i-1], B[0..j-1], C[0..k-1]
 * - If A[i-1] == B[j-1] == C[k-1]: all three match
 *   dp[i][j][k] = dp[i-1][j-1][k-1] + 1
 * - Else: skip one character from one of the three strings:
 *   dp[i][j][k] = max(dp[i-1][j][k], dp[i][j-1][k], dp[i][j][k-1])
 * - Base: dp[0][j][k] = dp[i][0][k] = dp[i][j][0] = 0
 * - Answer: dp[N][M][L]
 *
 * TC: O(N * M * L)
 * SC: O(N * M * L) → O(M * L) with rolling on i
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i][j][k] = LCS length considering A[0..i-1], B[0..j-1], C[0..k-1]
 * - At each (i,j,k), ask: do the last characters of all three match?
 *   YES: extend LCS by 1 (dp[i-1][j-1][k-1] + 1)
 *   NO: try removing last char from each string, take maximum
 * - This is a natural extension of the 2-string LCS pattern
 * - Space optimization: use rolling array on the i dimension
 *   Only need dp[i-1] to compute dp[i]
 */

int lcs3(string& A, string& B, string& C) {
    int n = A.size(), m = B.size(), l = C.size();

    // Rolling array: only keep current and previous layer
    // dp[j][k] for current i, prev_dp[j][k] for i-1
    vector<vector<int>> prev_dp(m + 1, vector<int>(l + 1, 0));
    vector<vector<int>> curr_dp(m + 1, vector<int>(l + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= m; j++)
            fill(curr_dp[j].begin(), curr_dp[j].end(), 0);

        for (int j = 1; j <= m; j++) {
            for (int k = 1; k <= l; k++) {
                if (A[i-1] == B[j-1] && B[j-1] == C[k-1]) {
                    // All three characters match
                    curr_dp[j][k] = prev_dp[j-1][k-1] + 1;
                } else {
                    // Take max of skipping one character from any string
                    curr_dp[j][k] = max({prev_dp[j][k],      // skip A[i-1]
                                         curr_dp[j-1][k],    // skip B[j-1]
                                         curr_dp[j][k-1]});  // skip C[k-1]
                }
            }
        }
        swap(prev_dp, curr_dp);
    }
    return prev_dp[m][l];
}

int main() {
    string A, B, C;
    cin >> A >> B >> C;
    cout << lcs3(A, B, C) << "\n";

    /*
     * TC: O(N * M * L)
     * SC: O(M * L) with rolling array
     */
}
