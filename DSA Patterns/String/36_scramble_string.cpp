/*
 * QUESTION:
 * Scramble String
 * Determine if string t is a scrambled version of string s.
 * A scramble: pick any non-leaf node in s's binary tree representation,
 * optionally swap its two children. The resulting string is a scramble.
 * Input: Strings s and t
 * Output: true if t is a scramble of s
 *
 * INTUITION:
 * A string s can be scrambled by splitting it at any index k into
 * s[0..k-1] and s[k..n-1], then optionally swapping the two parts,
 * and recursively scrambling each part.
 *
 * Define dp[i][j][len] = is t[j..j+len-1] a scramble of s[i..i+len-1]?
 *
 * Base case: dp[i][j][1] = (s[i] == t[j]).
 *
 * Transition: try all split lengths k from 1 to len-1:
 *   No swap:   dp[i][j][len] |= dp[i][j][k] && dp[i+k][j+k][len-k]
 *   With swap: dp[i][j][len] |= dp[i][j+len-k][k] && dp[i+k][j][len-k]
 *
 * "No swap" means first k chars of both align as-is.
 * "With swap" means first k chars of s align with LAST k chars of t, and vice versa.
 *
 * Pruning: before DP, check if s and t have same character frequencies.
 * If not → return false immediately (necessary condition for scramble).
 *
 * TC: O(n^5) naive, O(n^4) with length-based DP order
 * SC: O(n^3) — 3D DP table
 */

#include <bits/stdc++.h>
using namespace std;

bool isScramble(const string &s, const string &t) {
    int n = s.size();
    if (s == t) return true;
    if (n != (int)t.size()) return false;

    // dp[i][j][len] = is t[j..j+len-1] a scramble of s[i..i+len-1]
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(n+1, -1)));

    function<bool(int,int,int)> solve = [&](int i, int j, int len) -> bool {
        if (dp[i][j][len] != -1) return dp[i][j][len];
        if (s.substr(i,len) == t.substr(j,len)) return dp[i][j][len] = 1;
        // char freq check
        int freq[26] = {};
        for (int x = 0; x < len; x++) { freq[s[i+x]-'a']++; freq[t[j+x]-'a']--; }
        for (int x = 0; x < 26; x++) if (freq[x]) return dp[i][j][len] = 0;

        for (int k = 1; k < len; k++) {
            // no swap
            if (solve(i, j, k) && solve(i+k, j+k, len-k)) return dp[i][j][len] = 1;
            // with swap
            if (solve(i, j+len-k, k) && solve(i+k, j, len-k)) return dp[i][j][len] = 1;
        }
        return dp[i][j][len] = 0;
    };

    return solve(0, 0, n);
}

int main() {
    cout << isScramble("great", "rgeat") << "\n"; // 1
    cout << isScramble("abcde", "caebd") << "\n"; // 0
    cout << isScramble("a", "a")         << "\n"; // 1
    return 0;
}
