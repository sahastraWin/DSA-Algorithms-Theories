/*
 * Palindrome Partitioning - Minimum Cuts
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int minCuts(string& s) {
    int n = s.size();
    // Precompute palindrome check
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {
            if (s[i] == s[j] && (j - i <= 2 || isPalin[i + 1][j - 1]))
                isPalin[i][j] = true;
        }
    }

    vector<int> dp(n, INT_MAX);
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) { dp[i] = 0; continue; }
        for (int j = 1; j <= i; j++) {
            if (isPalin[j][i] && dp[j - 1] != INT_MAX)
                dp[i] = min(dp[i], dp[j - 1] + 1);
        }
    }
    return dp[n - 1];
}

int main() {
    string s = "aab", t = "racecar";
    assert(minCuts(s) == 1 && minCuts(t) == 0);
    cout << "Palindrome Partitioning: all checks passed\n";
    return 0;
}
