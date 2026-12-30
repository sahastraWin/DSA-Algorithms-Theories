/*
=============================================================================
    DP PATTERN 9: DISTINCT SUBSEQUENCES
    Category: Strings & Sequences
    State: dp[i][j] = number of ways T[0..j-1] appears in S[0..i-1]
=============================================================================
INTUITION:
  Count how many distinct subsequences of string S equal string T.

  RECURRENCE:
    Always include: dp[i][j] += dp[i-1][j]  (don't use S[i-1] to match T[j-1])
    If S[i-1] == T[j-1]: dp[i][j] += dp[i-1][j-1]  (use S[i-1] to match T[j-1])

  BASE CASES:
    dp[i][0] = 1  (empty T is a subsequence of any S -> 1 way)
    dp[0][j] = 0  (non-empty T can't be subsequence of empty S)

  Think: for each character in S, decide whether to "use" it to match
  the current character in T or "skip" it. Sum all valid choices.

  TC: O(m*n)   SC: O(m*n) or O(n) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

int numDistinct(const string &s, const string &t)
{
    int m = s.size(), n = t.size();
    vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));

    for (int i = 0; i <= m; i++)
        dp[i][0] = 1; // empty t matched in 1 way

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            dp[i][j] = dp[i - 1][j]; // skip s[i-1]
            if (s[i - 1] == t[j - 1])
                dp[i][j] += dp[i - 1][j - 1]; // use s[i-1] to match t[j-1]
        }
    }
    return dp[m][n];
}

// Space-optimized O(n)
int numDistinctOptimized(const string &s, const string &t)
{
    int n = t.size();
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;

    for (char c : s)
    {
        // Traverse right to left to avoid using updated values
        for (int j = n; j >= 1; j--)
            if (c == t[j - 1])
                dp[j] += dp[j - 1];
    }
    return dp[n];
}

int main()
{
    cout << "Distinct Subsequences:\n";
    cout << "  rabbbit in rabbit: " << numDistinct("rabbbit", "rabbit") << "\n"; // Expected: 3
    cout << "  babgbag in bag:    " << numDistinct("babgbag", "bag") << "\n";    // Expected: 5
    cout << "  abc in abc:        " << numDistinct("abc", "abc") << "\n";        // Expected: 1

    cout << "\nSpace-optimized:\n";
    cout << "  rabbbit in rabbit: " << numDistinctOptimized("rabbbit", "rabbit") << "\n"; // Expected: 3

    return 0;
}
