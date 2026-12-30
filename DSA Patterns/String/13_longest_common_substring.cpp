/*
 * QUESTION:
 * Longest Common Substring
 * Find the longest substring present in both strings s and t.
 * (Substring = contiguous; different from subsequence)
 * Input: Strings s and t
 * Output: Length of the longest common substring
 *
 * INTUITION:
 * Define dp[i][j] = length of longest common substring ending at s[i-1] and t[j-1].
 * (Using 1-indexed DP table over 0-indexed strings)
 *
 * Transition:
 *   If s[i-1] == t[j-1]:  dp[i][j] = dp[i-1][j-1] + 1
 *   Else:                  dp[i][j] = 0  (substring must be contiguous — reset!)
 *
 * This is the key difference from LCS (subsequence): we reset to 0 on mismatch
 * because a substring cannot have gaps.
 *
 * Track the global maximum across all dp[i][j].
 *
 * Visualization:
 *   s = "abcde", t = "abfce"
 *   dp[1][1]=1 (a=a), dp[2][2]=2 (ab=ab), dp[3][3]=0 (c≠f), ...
 *
 * TC: O(n * m) — fill the entire DP table
 * SC: O(n * m) — DP table; can be optimized to O(min(n,m)) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

int longestCommonSubstring(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                ans = max(ans, dp[i][j]);
            }
            // else dp[i][j] stays 0
        }
    }
    return ans;
}

int main() {
    cout << longestCommonSubstring("abcde", "abfce") << "\n"; // 2 ("ab")
    cout << longestCommonSubstring("zxabcdezy", "yzabcdezx") << "\n"; // 6 ("abcdez")
    return 0;
}
