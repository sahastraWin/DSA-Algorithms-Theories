/*
 * Problem: Given two strings s and t, find the length of their
 * Longest Common Subsequence (LCS).
 * A subsequence = characters in order but NOT necessarily contiguous.
 *
 * Input:
 * s = "abcde"
 * t = "ace"
 *
 * Output: 3  (LCS = "ace")
 *
 * Intuition:
 * - dp[i][j] = LCS length of s[0..i-1] and t[0..j-1]
 *   (using first i chars of s and first j chars of t)
 * - If s[i-1] == t[j-1]: both strings share this char
 *   → dp[i][j] = dp[i-1][j-1] + 1
 *   (extend LCS of prefixes by 1)
 * - If s[i-1] != t[j-1]: skip one char from either string
 *   → dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 *   dp[i-1][j] = skip s[i-1], keep full t prefix
 *   dp[i][j-1] = keep full s prefix, skip t[j-1]
 * - Base case: dp[0][j] = dp[i][0] = 0
 *   (LCS of empty string with anything = 0)
 * - Answer: dp[n][m]
 *
 * HOW TO THINK:
 * Always ask: "what happens at the LAST character of each string?"
 * Either they match (great, include both) or they don't (skip one)
 *
 * TC: O(N * M)
 * SC: O(N * M) → can optimize to O(M) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005];

int lcs(string& s, string& t) {
    int n = s.size(), m = t.size();

    // Base case: dp[0][j] = dp[i][0] = 0 (global array initialized to 0)

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i-1] == t[j-1]) {
                // Characters match: extend LCS
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                // Characters don't match: skip one from either
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    return dp[n][m];
}

// Reconstruct the actual LCS string
string reconstructLCS(string& s, string& t) {
    int i = s.size(), j = t.size();
    string result = "";

    while (i > 0 && j > 0) {
        if (s[i-1] == t[j-1]) {
            result += s[i-1];   // this char is in LCS
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            i--;                 // came from top
        } else {
            j--;                 // came from left
        }
    }
    reverse(result.begin(), result.end());
    return result;
}

// Space optimized: O(M) space
int lcsSpaceOptimized(string& s, string& t) {
    int n = s.size(), m = t.size();
    vector<int> prev(m+1, 0), curr(m+1, 0);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i-1] == t[j-1])
                curr[j] = prev[j-1] + 1;
            else
                curr[j] = max(prev[j], curr[j-1]);
        }
        swap(prev, curr);
        fill(curr.begin(), curr.end(), 0);
    }
    return prev[m];
}

int main() {
    string s, t;
    cin >> s >> t;
    lcs(s, t);
    cout << dp[s.size()][t.size()] << "\n";
    cout << reconstructLCS(s, t) << "\n";

    /*
     * TC: O(N * M)
     * SC: O(N * M) full table, O(M) with rolling array
     */
}
