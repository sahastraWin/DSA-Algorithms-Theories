/*
 * Problem: Given string s, find the length of the longest subsequence
 * of s that is a palindrome.
 *
 * Input:
 * s = "bbbab"
 *
 * Output: 4  (LPS = "bbbb")
 *
 * Intuition (Method 1 - LCS approach):
 * - A palindrome reads same forwards and backwards
 * - LPS of s = LCS(s, reverse(s))
 * - Because: any common subsequence of s and its reverse
 *   must be a palindrome (it appears in same order forwards and backwards)
 * - Simple reduction to LCS!
 *
 * Intuition (Method 2 - Interval DP):
 * - dp[i][j] = LPS length in s[i..j]
 * - If s[i] == s[j]: both ends match → dp[i][j] = dp[i+1][j-1] + 2
 * - If s[i] != s[j]: skip one end → dp[i][j] = max(dp[i+1][j], dp[i][j-1])
 * - Base cases:
 *   dp[i][i] = 1 (single char is palindrome of length 1)
 *   dp[i][i-1] = 0 (empty substring)
 * - Fill by increasing LENGTH of substring (len = j - i + 1)
 *
 * HOW TO THINK for interval DP:
 * Always process SMALLER intervals before LARGER ones
 * Because dp[i][j] depends on dp[i+1][j-1], dp[i+1][j], dp[i][j-1]
 * (all strictly smaller intervals)
 *
 * TC: O(N^2)
 * SC: O(N^2) → O(N) with rolling (tricky for interval DP)
 */

#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005];

// Method 1: Reduce to LCS
int lpsByLCS(string& s) {
    string r = s;
    reverse(r.begin(), r.end());
    int n = s.size();

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (s[i-1] == r[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);

    return dp[n][n];
}

// Method 2: Interval DP (direct)
int lpsByInterval(string& s) {
    int n = s.size();
    // dp[i][j] = LPS length in s[i..j]
    // Base: all dp[i][i] = 1
    for (int i = 0; i < n; i++) dp[i][i] = 1;

    // Fill by increasing length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;  // right boundary

            if (s[i] == s[j]) {
                dp[i][j] = (len == 2) ? 2 : dp[i+1][j-1] + 2;
            } else {
                dp[i][j] = max(dp[i+1][j], dp[i][j-1]);
            }
        }
    }
    return dp[0][n-1];
}

int main() {
    string s;
    cin >> s;
    memset(dp, 0, sizeof(dp));
    cout << lpsByInterval(s) << "\n";

    /*
     * TC: O(N^2)
     * SC: O(N^2)
     */
}
