/*
 * Problem: Given string s, find the minimum number of characters
 * to insert (anywhere) to make it a palindrome.
 *
 * Input:
 * s = "abcd"
 * Output: 3  (insert d,c,b → "dcbabcd" or similar)
 *
 * Input:
 * s = "mbadm"
 * Output: 2  (LPS is 3, for example "mbm", so 5 - 3 = 2: "mbdadbm" or "mdbabdm")
 *
 * Intuition:
 * - KEY INSIGHT: min insertions = N - LPS(s)
 * - Why? The LPS characters are ALREADY in palindrome order
 *   The remaining (N - LPS) characters each need one insertion
 *   to "mirror" them on the other side
 * - Alternatively, direct interval DP:
 *   dp[i][j] = min insertions to make s[i..j] a palindrome
 *   If s[i] == s[j]: dp[i][j] = dp[i+1][j-1]  (ends already match)
 *   If s[i] != s[j]: insert to match either end:
 *     dp[i][j] = 1 + min(dp[i+1][j], dp[i][j-1])
 *     dp[i+1][j]: insert s[i] at right end (costs 1), now fix s[i+1..j]
 *     dp[i][j-1]: insert s[j] at left end (costs 1), now fix s[i..j-1]
 * - Base: dp[i][i] = 0 (single char already palindrome)
 *         dp[i][i-1] = 0 (empty string)
 *
 * TC: O(N^2)
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005];

int minInsertions(string& s) {
    int n = s.size();
    // dp[i][i] = 0 by default (global array)

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;

            if (s[i] == s[j]) {
                dp[i][j] = dp[i+1][j-1];  // ends match, no insertion needed
            } else {
                // insert to match either end + fix inner
                dp[i][j] = 1 + min(dp[i+1][j], dp[i][j-1]);
            }
        }
    }
    return dp[0][n-1];
}

// Alternative: N - LPS
int minInsertionsByLPS(string& s) {
    int n = s.size();
    string r = s;
    reverse(r.begin(), r.end());

    // LCS(s, reverse(s)) = LPS(s)
    vector<vector<int>> lcs(n+1, vector<int>(n+1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (s[i-1] == r[j-1])
                lcs[i][j] = lcs[i-1][j-1] + 1;
            else
                lcs[i][j] = max(lcs[i-1][j], lcs[i][j-1]);

    return n - lcs[n][n];  // insertions = chars not in LPS
}

int main() {
    string s;
    cin >> s;
    cout << minInsertions(s) << "\n";

    /*
     * TC: O(N^2)
     * SC: O(N^2)
     */
}
