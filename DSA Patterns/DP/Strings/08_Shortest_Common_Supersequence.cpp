/*
 * Problem: Given two strings s and t, find the length of the
 * Shortest Common Supersequence (SCS) — shortest string that
 * has both s and t as subsequences.
 *
 * Input:
 * s = "abac", t = "cab"
 * Output: 5  (SCS = "cabac" or "caabac"... min is 5)
 * Verify "cabac": c-a-b-a-c
 *   s="abac": a(pos1),b(pos2),a(pos3),c(pos4) ✓
 *   t="cab":  c(pos0),a(pos1),b(pos2) ✓
 *
 * Intuition:
 * - KEY INSIGHT: SCS length = N + M - LCS(s, t)
 * - Why? Characters in LCS appear in BOTH strings → counted once in SCS
 *   Characters NOT in LCS → must appear separately → counted twice
 *   SCS = (chars of s not in LCS) + LCS + (chars of t not in LCS)
 *       = (N - LCS) + LCS + (M - LCS) = N + M - LCS
 *
 * - To RECONSTRUCT the actual SCS string:
 *   Build LCS table, then trace back:
 *   If s[i] == t[j]: include once (it's in LCS)
 *   If dp[i-1][j] > dp[i][j-1]: include s[i] (came from top)
 *   Else: include t[j] (came from left)
 *   After tracing, append remaining chars of s or t
 *
 * TC: O(N * M)
 * SC: O(N * M)
 */

#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005];

int scsByLCS(string& s, string& t) {
    int n = s.size(), m = t.size();

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (s[i-1] == t[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);

    int lcsLen = dp[n][m];
    return n + m - lcsLen;
}

// Reconstruct actual SCS string
string reconstructSCS(string& s, string& t) {
    int n = s.size(), m = t.size();

    // First build LCS dp table
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (s[i-1] == t[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);

    // Trace back to build SCS
    string result = "";
    int i = n, j = m;

    while (i > 0 && j > 0) {
        if (s[i-1] == t[j-1]) {
            result += s[i-1];  // in LCS: include once
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            result += s[i-1];  // s contributes this char
            i--;
        } else {
            result += t[j-1];  // t contributes this char
            j--;
        }
    }
    // Append remaining characters
    while (i > 0) { result += s[i-1]; i--; }
    while (j > 0) { result += t[j-1]; j--; }

    reverse(result.begin(), result.end());
    return result;
}

int main() {
    string s, t;
    cin >> s >> t;
    memset(dp, 0, sizeof(dp));
    cout << scsByLCS(s, t) << "\n";
    memset(dp, 0, sizeof(dp));
    cout << reconstructSCS(s, t) << "\n";

    /*
     * TC: O(N * M)
     * SC: O(N * M)
     */
}
