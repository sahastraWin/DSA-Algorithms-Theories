/*
=============================================================================
    DP PATTERN 20: PALINDROME PARTITIONING II
    Category: Interval DP
    State: dp[i] = min cuts for s[0..i], isPalin[i][j] precomputed
=============================================================================
INTUITION:
  Find the minimum number of cuts to partition a string into all palindromes.

  TWO-PHASE DP:
  Phase 1 — Precompute isPalin[i][j] (interval DP):
    isPalin[i][j] = true if s[i..j] is a palindrome.
    Base: isPalin[i][i] = true, isPalin[i][i+1] = (s[i]==s[i+1]).
    Expansion: isPalin[i][j] = isPalin[i+1][j-1] && (s[i]==s[j]).

  Phase 2 — DP for min cuts:
    dp[i] = min cuts for s[0..i].
    If s[0..i] is a palindrome: dp[i] = 0.
    Else: dp[i] = min over all j < i where s[j+1..i] is palindrome:
                    dp[j] + 1

  TC: O(n^2)   SC: O(n^2)
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int minCutPalindrome(const string& s) {
    int n = s.size();

    // Phase 1: Precompute isPalin[i][j]
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) isPalin[i][i] = true;
    for (int i = 0; i < n - 1; i++) isPalin[i][i+1] = (s[i] == s[i+1]);
    for (int len = 3; len <= n; len++)
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            isPalin[i][j] = isPalin[i+1][j-1] && (s[i] == s[j]);
        }

    // Phase 2: Min cuts DP
    vector<int> dp(n, INF);
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) { dp[i] = 0; continue; }
        for (int j = 1; j <= i; j++)
            if (isPalin[j][i] && dp[j-1] != INF)
                dp[i] = min(dp[i], dp[j-1] + 1);
    }
    return dp[n-1];
}

// Also returns one valid partition
vector<string> palindromePartition(const string& s) {
    int n = s.size();
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) isPalin[i][i] = true;
    for (int i = 0; i < n - 1; i++) isPalin[i][i+1] = (s[i] == s[i+1]);
    for (int len = 3; len <= n; len++)
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            isPalin[i][j] = isPalin[i+1][j-1] && (s[i] == s[j]);
        }

    vector<int> dp(n, INF), cut(n, -1);
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) { dp[i] = 0; continue; }
        for (int j = 1; j <= i; j++)
            if (isPalin[j][i] && dp[j-1] != INF && dp[j-1] + 1 < dp[i]) {
                dp[i] = dp[j-1] + 1;
                cut[i] = j - 1;
            }
    }
    // Reconstruct
    vector<string> parts;
    int i = n - 1;
    while (i >= 0) {
        int start = (cut[i] == -1) ? 0 : cut[i] + 1;
        parts.push_back(s.substr(start, i - start + 1));
        i = cut[i];
    }
    reverse(parts.begin(), parts.end());
    return parts;
}

int main() {
    cout << "Palindrome Partitioning II:\n";
    cout << "  aab: min cuts = " << minCutPalindrome("aab") << "\n"; // Expected: 1

    string s = "aab";
    auto parts = palindromePartition(s);
    cout << "  aab partition: ";
    for (auto& p : parts) cout << "[" << p << "] ";
    cout << "\n"; // [a][ab] or [aa][b]

    cout << "  ababbbabbaba: min cuts = " << minCutPalindrome("ababbbabbaba") << "\n"; // Expected: 3

    return 0;
}
