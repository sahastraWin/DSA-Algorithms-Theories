/*
 * QUESTION:
 * Wildcard Matching (* and ?)
 * Match string s against pattern p where:
 *   '?' matches any single character
 *   '*' matches any sequence of characters (including empty)
 * Input: String s, Pattern p
 * Output: true if s matches p, false otherwise
 *
 * INTUITION:
 * Define dp[i][j] = can s[0..i-1] match p[0..j-1]?
 *
 * Base case:
 *   dp[0][0] = true (empty matches empty)
 *   dp[0][j] = true only if p[0..j-1] are all '*' (star can match empty)
 *   dp[i][0] = false for i > 0 (non-empty s cannot match empty p)
 *
 * Transition:
 *   If p[j-1] == '*':
 *     dp[i][j] = dp[i-1][j]   // '*' matches s[i-1] (use star for one char)
 *              | dp[i][j-1]   // '*' matches empty (don't use star)
 *     Combined: dp[i][j] = dp[i-1][j] || dp[i][j-1]
 *
 *   If p[j-1] == '?' or p[j-1] == s[i-1]:
 *     dp[i][j] = dp[i-1][j-1]  (both chars matched, move both pointers)
 *
 *   Else: dp[i][j] = false
 *
 * The key for '*': it can match 0 chars (dp[i][j-1]) or 1+ chars (dp[i-1][j]).
 * dp[i-1][j] means: if "s[0..i-2] matches p[0..j-1]", then '*' absorbs s[i-1] too.
 *
 * TC: O(n * m) — fill the DP table
 * SC: O(n * m) — DP table
 */

#include <bits/stdc++.h>
using namespace std;

bool wildcardMatch(const string &s, const string &p) {
    int n = s.size(), m = p.size();
    vector<vector<bool>> dp(n+1, vector<bool>(m+1, false));
    dp[0][0] = true;
    for (int j = 1; j <= m; j++) dp[0][j] = dp[0][j-1] && p[j-1] == '*';
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j-1] == '*')
                dp[i][j] = dp[i-1][j] || dp[i][j-1];
            else if (p[j-1] == '?' || p[j-1] == s[i-1])
                dp[i][j] = dp[i-1][j-1];
        }
    }
    return dp[n][m];
}

int main() {
    cout << wildcardMatch("aa",     "a")    << "\n"; // 0
    cout << wildcardMatch("aa",     "*")    << "\n"; // 1
    cout << wildcardMatch("cb",     "?a")   << "\n"; // 0
    cout << wildcardMatch("adceb",  "*a*b") << "\n"; // 1
    cout << wildcardMatch("acdcb",  "a*c?b")<< "\n"; // 0
    return 0;
}
