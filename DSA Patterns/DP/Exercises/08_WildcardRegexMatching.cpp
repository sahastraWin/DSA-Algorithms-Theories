/*
=============================================================================
    DP PATTERN 8: WILDCARD / REGEX MATCHING
    Category: Strings & Sequences
    State: dp[i][j] = can s[0..i-1] match p[0..j-1]
=============================================================================
INTUITION:
  Match a string s against a pattern p containing wildcards:
    '?' matches any single character.
    '*' matches any sequence (including empty).

  RECURRENCE:
    If p[j-1] == s[i-1] or p[j-1] == '?':
      dp[i][j] = dp[i-1][j-1]
    If p[j-1] == '*':
      dp[i][j] = dp[i][j-1]   (star matches empty -> skip star)
               | dp[i-1][j]   (star matches one more char -> consume s[i-1])
    Else:
      dp[i][j] = false

  BASE CASES:
    dp[0][0] = true  (empty s matches empty p)
    dp[0][j] = dp[0][j-1] && p[j-1] == '*'  (only stars can match empty string)

  REGEX (with '.' and '*' meaning "zero or more of preceding"):
    Different recurrence — '*' always paired with the char before it.

  TC: O(m*n)   SC: O(m*n)
*/

#include <bits/stdc++.h>
using namespace std;

// Wildcard matching: '?' and '*'
bool isMatchWildcard(const string& s, const string& p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
    dp[0][0] = true;

    // Only '*' can match empty string
    for (int j = 1; j <= n; j++)
        dp[0][j] = dp[0][j-1] && (p[j-1] == '*');

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (p[j-1] == '*')
                dp[i][j] = dp[i][j-1] || dp[i-1][j]; // skip star or consume one char
            else if (p[j-1] == '?' || p[j-1] == s[i-1])
                dp[i][j] = dp[i-1][j-1];
        }
    }
    return dp[m][n];
}

// Regex matching: '.' matches any single char, '*' means zero or more of preceding
bool isMatchRegex(const string& s, const string& p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
    dp[0][0] = true;

    // Pattern "a*b*c*..." can match empty string
    for (int j = 2; j <= n; j += 2)
        dp[0][j] = dp[0][j-2] && p[j-1] == '*';

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (p[j-1] == '*') {
                // '*' appears at j-1, paired with p[j-2]
                dp[i][j] = dp[i][j-2]; // zero occurrences
                if (p[j-2] == '.' || p[j-2] == s[i-1])
                    dp[i][j] = dp[i][j] || dp[i-1][j]; // one or more occurrences
            } else if (p[j-1] == '.' || p[j-1] == s[i-1]) {
                dp[i][j] = dp[i-1][j-1];
            }
        }
    }
    return dp[m][n];
}

int main() {
    cout << "Wildcard Matching ('?' and '*'):\n";
    cout << "  adceb vs *a*b:    " << boolalpha << isMatchWildcard("adceb", "*a*b") << "\n"; // false
    cout << "  adceb vs *a*b*:   " << isMatchWildcard("adceb", "*a*b*") << "\n"; // true
    cout << "  aa vs *:          " << isMatchWildcard("aa", "*") << "\n";         // true
    cout << "  cb vs ?a:         " << isMatchWildcard("cb", "?a") << "\n";        // false

    cout << "\nRegex Matching ('.' and '*'):\n";
    cout << "  aa vs a*:         " << isMatchRegex("aa", "a*") << "\n";    // true
    cout << "  aa vs .*:         " << isMatchRegex("aa", ".*") << "\n";    // true
    cout << "  ab vs .*c:        " << isMatchRegex("ab", ".*c") << "\n";   // false
    cout << "  aab vs c*a*b:     " << isMatchRegex("aab", "c*a*b") << "\n"; // true

    return 0;
}
