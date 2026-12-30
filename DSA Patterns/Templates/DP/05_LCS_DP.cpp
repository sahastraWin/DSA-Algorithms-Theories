/*
 * ============================================================
 * QUESTION: Longest Common Subsequence (LCS)
 * ============================================================
 * Given two strings s and t, find the length of their
 * LONGEST COMMON SUBSEQUENCE.
 * A subsequence is a sequence derived by deleting some (or no)
 * characters without changing the relative order of the remaining.
 *
 * Example:
 *   s = "abcde", t = "ace"
 *   Output: 3  (LCS = "ace")
 *
 *   s = "AGGTAB", t = "GXTXAYB"
 *   Output: 4  (LCS = "GTAB")
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - Think of aligning the two strings character by character.
 * - dp[i][j] = LCS length of s[0..i-1] and t[0..j-1].
 *
 * - CASE 1: s[i-1] == t[j-1]
 *     Both last characters MATCH → include both.
 *     dp[i][j] = dp[i-1][j-1] + 1
 *
 * - CASE 2: s[i-1] != t[j-1]
 *     Skip one character from either string → take the better option.
 *     dp[i][j] = max(dp[i-1][j],   // skip s[i-1]
 *                    dp[i][j-1])    // skip t[j-1]
 *
 * - Base case: dp[0][j] = 0 and dp[i][0] = 0 (empty string LCS = 0).
 *
 * SPACE OPTIMIZATION:
 * - We only need the PREVIOUS ROW (prev) to compute current row (curr).
 * - Use two 1D arrays and swap after each row.
 * - This reduces space from O(n*m) to O(m).
 *
 * ============================================================
 * TC: O(n * m)    — n = len(s), m = len(t)
 * SC: O(min(n,m)) — only two rows stored
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();

    // Ensure m <= n for space optimization (use shorter as columns)
    if (n < m)
    {
        swap(s, t);
        swap(n, m);
    }

    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        fill(curr.begin(), curr.end(), 0);
        for (int j = 1; j <= m; j++)
        {
            if (s[i - 1] == t[j - 1])
                curr[j] = prev[j - 1] + 1; // characters match
            else
                curr[j] = max(prev[j], curr[j - 1]); // skip one char
        }
        swap(prev, curr);
    }

    cout << prev[m] << "\n";
    return 0;
}
