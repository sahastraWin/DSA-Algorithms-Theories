/*
 * Distinct Subsequences
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long distinctSubseq(string& s1, string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= m; i++) dp[i][0] = 1;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            dp[i][j] = dp[i - 1][j];
            if (s1[i - 1] == s2[j - 1])
                dp[i][j] += dp[i - 1][j - 1];
        }
    }
    return dp[m][n];
}

int main() {
    string s = "rabbbit", t = "rabbit";
    assert(distinctSubseq(s, t) == 3);
    cout << "Distinct Subsequences: all checks passed\n";
    return 0;
}
