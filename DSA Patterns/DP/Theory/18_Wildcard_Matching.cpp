/*
 * Wildcard Matching
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool wildcardMatch(string& s, string& p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
    dp[0][0] = true;
    for (int j = 1; j <= n; j++)
        dp[0][j] = dp[0][j - 1] && p[j - 1] == '*';

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*')
                dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            else if (p[j - 1] == '?' || p[j - 1] == s[i - 1])
                dp[i][j] = dp[i - 1][j - 1];
        }
    }
    return dp[m][n];
}

int main() {
    string s = "adceb", p = "*a*b", q = "a*c?b", t = "acdcb";
    assert(wildcardMatch(s, p) && !wildcardMatch(t, q));
    cout << "Wildcard Matching: all checks passed\n";
    return 0;
}
