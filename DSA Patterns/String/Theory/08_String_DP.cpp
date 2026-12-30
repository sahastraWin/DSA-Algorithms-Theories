/*
 * String DP - Classic Problems
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int lcs(string s, string t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    return dp[n][m];
}

int editDistance(string s, string t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // Base cases
    for (int i = 0; i <= n; i++) dp[i][0] = i;  // delete all of s
    for (int j = 0; j <= m; j++) dp[0][j] = j;  // insert all of t

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1])
                dp[i][j] = dp[i - 1][j - 1];        // no operation needed
            else
                dp[i][j] = 1 + min({dp[i - 1][j],   // delete from s
                                    dp[i][j - 1],    // insert into s
                                    dp[i - 1][j - 1] // substitute
                                   });
        }
    }

    return dp[n][m];
}

int longestPalinSubseq(string s) {
    string t = s;
    reverse(t.begin(), t.end());
    return lcs(s, t);  // LPS = LCS of s and its reverse
}

int minInsertions(string s) {
    int n = s.size();
    // Answer = n - length of longest palindromic subsequence
    return n - longestPalinSubseq(s);
}

string longestPalinSubstr(string s) {
    int n = s.size();
    int start = 0, maxLen = 1;

    auto expand = [&](int lo, int hi) {
        while (lo >= 0 && hi < n && s[lo] == s[hi]) {
            if (hi - lo + 1 > maxLen) {
                maxLen = hi - lo + 1;
                start = lo;
            }
            lo--; hi++;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);      // odd length palindromes
        expand(i, i + 1);  // even length palindromes
    }

    return s.substr(start, maxLen);
}

int main() {
    assert(lcs("abcde", "ace") == 3 && editDistance("horse", "ros") == 3);
    assert(longestPalinSubseq("bbbab") == 4 && minInsertions("abcd") == 3);
    assert(longestPalinSubstr("cbbd") == "bb");
    cout << "String DP: all checks passed\n";
    return 0;
}
