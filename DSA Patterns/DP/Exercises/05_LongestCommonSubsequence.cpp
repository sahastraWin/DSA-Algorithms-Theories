/*
=============================================================================
    DP PATTERN 5: LONGEST COMMON SUBSEQUENCE (LCS)
    Category: Strings & Sequences
    State: dp[i][j] for s1[0..i-1] and s2[0..j-1]
=============================================================================
INTUITION:
  Find the length of the longest subsequence present in both strings.
  (Subsequence = not necessarily contiguous, but maintains order.)

  RECURRENCE:
    If s1[i-1] == s2[j-1]:  dp[i][j] = dp[i-1][j-1] + 1
    Else:                    dp[i][j] = max(dp[i-1][j], dp[i][j-1])

  RECONSTRUCTION: trace back through the dp table.
    - If chars match -> diagonal
    - Else -> go to the direction of the larger value

  RELATED PROBLEMS:
    Minimum Insertions/Deletions to convert S1 to S2:
      deletions = len(S1) - LCS
      insertions = len(S2) - LCS
    Longest Common Substring (must be contiguous): different DP.
    Shortest Common Supersequence: len(S1) + len(S2) - LCS

  TC: O(m*n)   SC: O(m*n) or O(n) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

// Returns length of LCS
int lcsLength(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s1[i-1] == s2[j-1]) ? dp[i-1][j-1] + 1
                                              : max(dp[i-1][j], dp[i][j-1]);
    return dp[m][n];
}

// Reconstruct one LCS string
string lcsString(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s1[i-1] == s2[j-1]) ? dp[i-1][j-1] + 1
                                              : max(dp[i-1][j], dp[i][j-1]);
    // Traceback
    string lcs;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) { lcs += s1[i-1]; i--; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    reverse(lcs.begin(), lcs.end());
    return lcs;
}

// Shortest Common Supersequence length
int shortestSupersequence(const string& s1, const string& s2) {
    return s1.size() + s2.size() - lcsLength(s1, s2);
}

int main() {
    string s1 = "AGGTAB", s2 = "GXTXAYB";
    cout << "s1 = " << s1 << ", s2 = " << s2 << "\n";
    cout << "LCS Length:                 " << lcsLength(s1, s2) << "\n"; // Expected: 4
    cout << "LCS String:                 " << lcsString(s1, s2) << "\n"; // Expected: GTAB
    cout << "Shortest Common Superseq:   " << shortestSupersequence(s1, s2) << "\n"; // Expected: 9

    string a = "abcde", b = "ace";
    cout << "\ns1 = " << a << ", s2 = " << b << "\n";
    cout << "LCS Length: " << lcsLength(a, b) << "\n"; // Expected: 3

    return 0;
}
