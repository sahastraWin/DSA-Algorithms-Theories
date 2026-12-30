/*
 * QUESTION:
 * Interleaving Strings
 * Check if string c is formed by interleaving characters of strings a and b,
 * preserving the relative order of characters from a and b.
 * Input: Strings a, b, c
 * Output: true if c is an interleaving of a and b
 *
 * INTUITION:
 * Define dp[i][j] = can c[0..i+j-1] be formed by interleaving a[0..i-1] and b[0..j-1]?
 * (Here i chars used from a, j chars used from b, total i+j chars used from c)
 *
 * Base case: dp[0][0] = true (all empty, trivially valid).
 *
 * Transition:
 *   dp[i][j] = true if:
 *     (a[i-1] == c[i+j-1] && dp[i-1][j])  → last char from a
 *   OR
 *     (b[j-1] == c[i+j-1] && dp[i][j-1])  → last char from b
 *
 * Intuition: c[i+j-1] must come from either a[i-1] or b[j-1].
 * If from a: the previous state was dp[i-1][j] (we used i-1 from a, j from b).
 * If from b: the previous state was dp[i][j-1] (we used i from a, j-1 from b).
 *
 * First check: if len(a) + len(b) != len(c) → immediately false.
 *
 * TC: O(n * m) — fill the DP table where n=|a|, m=|b|
 * SC: O(n * m) — DP table; reducible to O(min(n,m)) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

bool isInterleave(const string &a, const string &b, const string &c) {
    int n = a.size(), m = b.size();
    if (n + m != (int)c.size()) return false;
    vector<vector<bool>> dp(n+1, vector<bool>(m+1, false));
    dp[0][0] = true;
    for (int i = 1; i <= n; i++) dp[i][0] = dp[i-1][0] && a[i-1] == c[i-1];
    for (int j = 1; j <= m; j++) dp[0][j] = dp[0][j-1] && b[j-1] == c[j-1];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            dp[i][j] = (a[i-1] == c[i+j-1] && dp[i-1][j])
                     || (b[j-1] == c[i+j-1] && dp[i][j-1]);
        }
    }
    return dp[n][m];
}

int main() {
    cout << isInterleave("aabcc", "dbbca", "aadbbcbcac") << "\n"; // 1
    cout << isInterleave("aabcc", "dbbca", "aadbbbaccc") << "\n"; // 0
    cout << isInterleave("", "", "")                     << "\n"; // 1
    return 0;
}
