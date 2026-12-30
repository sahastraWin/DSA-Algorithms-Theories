/*
 * Problem: Given strings s and t, count the number of distinct
 * subsequences of s that equal t.
 *
 * Input:
 * s = "rabbbit", t = "rabbit"
 * Output: 3
 * (3 ways to choose which 'b' to skip)
 *
 * Input:
 * s = "babgbag", t = "bag"
 * Output: 5
 *
 * Intuition:
 * - dp[i][j] = number of ways to form t[0..j-1] using s[0..i-1]
 * - Base cases:
 *   dp[i][0] = 1 for all i (empty t can always be formed: 1 way)
 *   dp[0][j] = 0 for j > 0 (can't form non-empty t from empty s)
 * - If s[i-1] == t[j-1]: two choices:
 *   (a) USE s[i-1] to match t[j-1]: dp[i-1][j-1] ways
 *   (b) SKIP s[i-1], form t[0..j-1] from s[0..i-2]: dp[i-1][j] ways
 *   → dp[i][j] = dp[i-1][j-1] + dp[i-1][j]
 * - If s[i-1] != t[j-1]: must skip s[i-1]
 *   → dp[i][j] = dp[i-1][j]
 *
 * HOW TO THINK:
 * At each position, we decide: "do I use s[i] to match t[j], or skip it?"
 * If chars match, both options available.
 * If chars don't match, must skip.
 *
 * TC: O(N * M)
 * SC: O(N * M) → O(M) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

long long dp[1005][1005];

long long distinctSubsequences(string& s, string& t) {
    int n = s.size(), m = t.size();

    // Base: dp[i][0] = 1 (empty t, 1 way)
    for (int i = 0; i <= n; i++) dp[i][0] = 1;
    // dp[0][j] = 0 for j > 0 (already 0 from global init)

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i-1][j];  // always: skip s[i-1]
            if (s[i-1] == t[j-1])
                dp[i][j] += dp[i-1][j-1];  // also: use s[i-1] to match t[j-1]
        }
    }
    return dp[n][m];
}

int main() {
    string s, t;
    cin >> s >> t;
    cout << distinctSubsequences(s, t) << "\n";

    /*
     * TC: O(N * M)
     * SC: O(N * M)
     */
}
