/*
=============================================================================
    DP PATTERN 7: LONGEST PALINDROMIC SUBSEQUENCE
    Category: Strings & Sequences
    State: dp[i][j] = LPS length in s[i..j]
=============================================================================
INTUITION:
  Find the maximum length of a subsequence that reads the same forward
  and backward (palindrome).

  KEY INSIGHT: LPS(s) = LCS(s, reverse(s))
  Alternatively, use interval DP directly on the string.

  INTERVAL DP RECURRENCE:
    If s[i] == s[j]:  dp[i][j] = dp[i+1][j-1] + 2
    Else:             dp[i][j] = max(dp[i+1][j], dp[i][j-1])
    Base: dp[i][i] = 1 (single char is palindrome of length 1)

  RELATED:
    Minimum insertions to make string palindrome:
      = n - LPS(s) (insert the "missing" mirror chars)

  TC: O(n^2)   SC: O(n^2)
*/

#include <bits/stdc++.h>
using namespace std;

int longestPalindromicSubseq(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++) dp[i][i] = 1;

    // Fill by increasing substring length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            if (s[i] == s[j])
                dp[i][j] = (len == 2) ? 2 : dp[i+1][j-1] + 2;
            else
                dp[i][j] = max(dp[i+1][j], dp[i][j-1]);
        }
    }
    return dp[0][n-1];
}

// Equivalent: LCS with reversed string
int lpsByLCS(const string& s) {
    string r(s.rbegin(), s.rend());
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s[i-1] == r[j-1]) ? dp[i-1][j-1] + 1
                                           : max(dp[i-1][j], dp[i][j-1]);
    return dp[n][n];
}

// Minimum insertions to make palindrome
int minInsertionsPalindrome(const string& s) {
    return s.size() - longestPalindromicSubseq(s);
}

int main() {
    string s1 = "bbbab";
    cout << "String: " << s1 << "\n";
    cout << "  LPS Length (interval DP): " << longestPalindromicSubseq(s1) << "\n"; // Expected: 4
    cout << "  LPS Length (LCS method):  " << lpsByLCS(s1) << "\n";                 // Expected: 4
    cout << "  Min insertions to make palindrome: " << minInsertionsPalindrome(s1) << "\n"; // Expected: 1

    string s2 = "cbbd";
    cout << "\nString: " << s2 << "\n";
    cout << "  LPS Length: " << longestPalindromicSubseq(s2) << "\n"; // Expected: 2

    return 0;
}
