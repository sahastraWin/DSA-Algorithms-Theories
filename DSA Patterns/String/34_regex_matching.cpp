/*
 * QUESTION:
 * Regex Matching (. and *)
 * Determine if string s matches pattern p where:
 *   '.' matches any single character
 *   '*' matches zero or more of the preceding element
 * Input: String s, Pattern p
 * Output: true if s matches p, false otherwise
 *
 * INTUITION:
 * Unlike wildcard '*' (matches any sequence), regex '*' modifies the PREVIOUS char.
 * So "a*" means: zero or more 'a's. ".*" means: zero or more of any char.
 *
 * Define dp[i][j] = can s[0..i-1] match p[0..j-1]?
 *
 * Base case:
 *   dp[0][0] = true
 *   dp[0][j]: p can match empty string only if p[j-1]='*' (which nullifies p[j-2])
 *     dp[0][j] = (p[j-1]=='*') && dp[0][j-2]
 *
 * Transition:
 *   If p[j-1] == '.' or p[j-1] == s[i-1]:
 *     dp[i][j] = dp[i-1][j-1]
 *
 *   If p[j-1] == '*':
 *     Case 1 (use 0 occurrences of p[j-2]): dp[i][j] = dp[i][j-2]
 *     Case 2 (use 1+ occurrences): if p[j-2]=='.' or p[j-2]==s[i-1]:
 *       dp[i][j] |= dp[i-1][j]  // '*' absorbs s[i-1], pattern p[0..j-1] still applies
 *
 * Think of '*' as: either "delete the previous element from pattern" (0 occurrences)
 * or "keep the pattern at j and move s forward by 1" (1+ occurrences).
 *
 * TC: O(n * m) — fill the DP table
 * SC: O(n * m) — DP table
 */

#include <bits/stdc++.h>
using namespace std;

bool isMatch(const string &s, const string &p) {
    int n = s.size(), m = p.size();
    vector<vector<bool>> dp(n+1, vector<bool>(m+1, false));
    dp[0][0] = true;
    for (int j = 2; j <= m; j++)
        dp[0][j] = p[j-1] == '*' && dp[0][j-2];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j-1] == '*') {
                dp[i][j] = dp[i][j-2]; // 0 occurrences
                if (p[j-2] == '.' || p[j-2] == s[i-1])
                    dp[i][j] = dp[i][j] || dp[i-1][j]; // 1+ occurrences
            } else if (p[j-1] == '.' || p[j-1] == s[i-1]) {
                dp[i][j] = dp[i-1][j-1];
            }
        }
    }
    return dp[n][m];
}

int main() {
    cout << isMatch("aa",     "a")    << "\n"; // 0
    cout << isMatch("aa",     "a*")   << "\n"; // 1
    cout << isMatch("ab",     ".*")   << "\n"; // 1
    cout << isMatch("aab",    "c*a*b")<< "\n"; // 1
    cout << isMatch("mississippi","mis*is*p*.")<< "\n"; // 0
    return 0;
}
