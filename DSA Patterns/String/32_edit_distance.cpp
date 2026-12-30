/*
 * QUESTION:
 * Edit Distance (Levenshtein Distance)
 * Find the minimum number of insert, delete, or replace operations to
 * transform string s into string t.
 * Input: Strings s and t
 * Output: Minimum edit distance
 *
 * INTUITION:
 * Define dp[i][j] = min edits to convert s[0..i-1] into t[0..j-1].
 *
 * Base cases:
 *   dp[i][0] = i  (delete i chars from s to get empty)
 *   dp[0][j] = j  (insert j chars to get t[0..j-1])
 *
 * Transition:
 *   If s[i-1] == t[j-1]: dp[i][j] = dp[i-1][j-1]  (no operation needed)
 *   Else: dp[i][j] = 1 + min(
 *       dp[i-1][j],    // delete s[i-1]
 *       dp[i][j-1],    // insert t[j-1] into s
 *       dp[i-1][j-1]   // replace s[i-1] with t[j-1]
 *   )
 *
 * Intuition behind each operation:
 * - DELETE s[i-1]: problem reduces to dp[i-1][j]
 *   (s[0..i-2] still needs to become t[0..j-1])
 * - INSERT t[j-1]: problem reduces to dp[i][j-1]
 *   (s[0..i-1] still needs to become t[0..j-2], then insert t[j-1])
 * - REPLACE: problem reduces to dp[i-1][j-1]
 *   (replace last char, solve for remaining)
 *
 * TC: O(n * m) — fill the DP table
 * SC: O(n * m) — DP table; optimizable to O(min(n,m)) with two rows
 */

#include <bits/stdc++.h>
using namespace std;

int editDistance(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i-1] == t[j-1])
                dp[i][j] = dp[i-1][j-1];
            else
                dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
        }
    }
    return dp[n][m];
}

int main() {
    cout << editDistance("horse", "ros")     << "\n"; // 3
    cout << editDistance("intention", "execution") << "\n"; // 5
    cout << editDistance("abc", "abc")       << "\n"; // 0
    cout << editDistance("", "abc")          << "\n"; // 3
    return 0;
}
