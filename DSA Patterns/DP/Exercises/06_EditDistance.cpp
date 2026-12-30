/*
=============================================================================
    DP PATTERN 6: EDIT DISTANCE (LEVENSHTEIN)
    Category: Strings & Sequences
    State: dp[i][j] = min ops to convert s1[0..i-1] to s2[0..j-1]
=============================================================================
INTUITION:
  Given two strings, find the minimum number of operations (insert, delete,
  replace) to transform one string into the other.

  RECURRENCE:
    If s1[i-1] == s2[j-1]:  dp[i][j] = dp[i-1][j-1]         (no op needed)
    Else:
      dp[i][j] = 1 + min(
        dp[i-1][j],    // delete s1[i-1]
        dp[i][j-1],    // insert s2[j-1]
        dp[i-1][j-1]   // replace s1[i-1] with s2[j-1]
      )

  BASE CASES:
    dp[i][0] = i  (delete all i chars from s1)
    dp[0][j] = j  (insert all j chars of s2)

  TC: O(m*n)   SC: O(m*n) or O(n) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

int editDistance(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s1[i-1] == s2[j-1])
                dp[i][j] = dp[i-1][j-1];
            else
                dp[i][j] = 1 + min({dp[i-1][j],   // delete
                                    dp[i][j-1],    // insert
                                    dp[i-1][j-1]}); // replace
        }
    }
    return dp[m][n];
}

// Space-optimized O(n) version
int editDistanceOptimized(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<int> prev(n + 1), curr(n + 1);
    for (int j = 0; j <= n; j++) prev[j] = j;

    for (int i = 1; i <= m; i++) {
        curr[0] = i;
        for (int j = 1; j <= n; j++) {
            if (s1[i-1] == s2[j-1])
                curr[j] = prev[j-1];
            else
                curr[j] = 1 + min({prev[j], curr[j-1], prev[j-1]});
        }
        swap(prev, curr);
    }
    return prev[n];
}

int main() {
    cout << "Edit Distance:\n";
    cout << "  horse -> ros:  " << editDistance("horse", "ros")   << "\n"; // Expected: 3
    cout << "  intention -> execution: "
         << editDistance("intention", "execution") << "\n"; // Expected: 5
    cout << "  abc -> abc:   " << editDistance("abc", "abc")     << "\n"; // Expected: 0
    cout << "  abc -> :      " << editDistance("abc", "")        << "\n"; // Expected: 3

    cout << "\nSpace-Optimized:\n";
    cout << "  horse -> ros:  " << editDistanceOptimized("horse", "ros") << "\n"; // Expected: 3

    return 0;
}
