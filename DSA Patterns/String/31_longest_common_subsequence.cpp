/*
 * QUESTION:
 * Longest Common Subsequence (LCS)
 * Find the longest subsequence (not necessarily contiguous) shared by
 * strings s and t.
 * Input: Strings s and t
 * Output: Length of the longest common subsequence
 *
 * INTUITION:
 * Define dp[i][j] = LCS length of s[0..i-1] and t[0..j-1].
 * (1-indexed DP, 0-indexed strings)
 *
 * Base case: dp[0][j] = dp[i][0] = 0 (empty string has LCS 0).
 *
 * Transition:
 *   If s[i-1] == t[j-1]:
 *     dp[i][j] = dp[i-1][j-1] + 1   (both chars match → include in LCS)
 *   Else:
 *     dp[i][j] = max(dp[i-1][j], dp[i][j-1])  (skip one char from either string)
 *
 * Why does this work?
 * At each cell (i,j), we decide: do the last characters participate in the LCS?
 * If they match → they must be included in the optimal LCS (greedy argument).
 * If not → the LCS either skips s[i-1] or skips t[j-1], whichever is better.
 *
 * Key difference from Longest Common Substring:
 * LCS allows gaps (subsequence), LCS never resets to 0.
 * LCS(substring) resets dp[i][j]=0 on mismatch; LCS(subsequence) takes max.
 *
 * TC: O(n * m) — fill the DP table
 * SC: O(n * m) — DP table; reducible to O(min(n,m)) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

int LCS(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i-1] == t[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }
    return dp[n][m];
}

int main() {
    cout << LCS("abcde", "ace")    << "\n"; // 3 ("ace")
    cout << LCS("abc", "abc")      << "\n"; // 3
    cout << LCS("abc", "def")      << "\n"; // 0
    cout << LCS("AGGTAB", "GXTXAYB") << "\n"; // 4 ("GTAB")
    return 0;
}
