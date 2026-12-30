/*
 * Problem: Given string s and pattern p containing:
 * '?' = matches any single character
 * '*' = matches any sequence of characters (including empty)
 * Return true if pattern p matches string s entirely.
 *
 * Input: s = "adceb", p = "*a*b"
 * Output: true  ("" matches *, "a" matches a, "dce" matches *, "b" matches b)
 *
 * Input: s = "acdcb", p = "a*c?b"
 * Output: false
 *
 * Intuition:
 * - dp[i][j] = true if p[0..j-1] matches s[0..i-1]
 * - Base cases:
 *   dp[0][0] = true (empty pattern matches empty string)
 *   dp[0][j] = true only if p[0..j-1] is all '*'s
 *   dp[i][0] = false for i > 0 (non-empty string, empty pattern)
 * - Transitions:
 *   If p[j-1] == s[i-1] OR p[j-1] == '?':
 *     dp[i][j] = dp[i-1][j-1]  (match one char)
 *   If p[j-1] == '*':
 *     dp[i][j] = dp[i-1][j]    (* matches one more char of s
 *              OR dp[i][j-1]    (* matches zero chars (skip *)
 *     dp[i-1][j]: * has matched i-1 chars so far, try matching one more
 *     dp[i][j-1]: * matches empty string, move past * in pattern
 *
 * TC: O(N * M)
 * SC: O(N * M) → O(M) with rolling
 */

#include <bits/stdc++.h>
using namespace std;

bool dp[1005][1005];

bool wildcardMatch(string& s, string& p) {
    int n = s.size(), m = p.size();

    dp[0][0] = true;

    // dp[0][j]: empty string matched by pattern p[0..j-1]
    for (int j = 1; j <= m; j++)
        dp[0][j] = dp[0][j-1] && (p[j-1] == '*');

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j-1] == '*') {
                // * matches empty (dp[i][j-1]) or one more char (dp[i-1][j])
                dp[i][j] = dp[i][j-1] || dp[i-1][j];
            } else if (p[j-1] == '?' || p[j-1] == s[i-1]) {
                // single char match
                dp[i][j] = dp[i-1][j-1];
            }
            // else dp[i][j] = false (default)
        }
    }
    return dp[n][m];
}

int main() {
    string s, p;
    cin >> s >> p;
    cout << (wildcardMatch(s, p) ? "true" : "false") << "\n";

    /*
     * TC: O(N * M)
     * SC: O(N * M)
     */
}
