/*
 * QUESTION:
 * Palindrome Partitioning — Minimum Cuts
 * Find the minimum number of cuts to split string s so every part is a palindrome.
 * Input: String s
 * Output: Minimum number of cuts
 *
 * INTUITION:
 * Precompute isPalin[i][j] = true if s[i..j] is a palindrome.
 * isPalin[i][i] = true (single char).
 * isPalin[i][i+1] = (s[i] == s[i+1]).
 * isPalin[i][j] = (s[i] == s[j]) && isPalin[i+1][j-1].
 *
 * Define cut[i] = min cuts for s[0..i].
 * If s[0..i] is a palindrome → cut[i] = 0 (no cuts needed).
 * Else: try all split points j (0 ≤ j < i):
 *   If s[j+1..i] is a palindrome → cut[i] = min(cut[i], cut[j] + 1)
 *   (make one cut after position j, recursively solve s[0..j])
 *
 * The palindrome precomputation prevents O(n) work per (i,j) pair.
 * Without it: O(n^3). With it: O(n^2).
 *
 * Expand-around-center can also precompute isPalin in O(n^2).
 * Manacher's can reduce palindrome check to O(1) queries → O(n^2) total.
 *
 * TC: O(n^2) — O(n^2) precompute + O(n^2) DP
 * SC: O(n^2) — isPalin table + O(n) cut array
 */

#include <bits/stdc++.h>
using namespace std;

int minCut(const string &s) {
    int n = s.size();
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) isPalin[i][i] = true;
    for (int i = 0; i+1 < n; i++) isPalin[i][i+1] = (s[i] == s[i+1]);
    for (int len = 3; len <= n; len++) {
        for (int i = 0; i+len-1 < n; i++) {
            int j = i + len - 1;
            isPalin[i][j] = (s[i] == s[j]) && isPalin[i+1][j-1];
        }
    }

    vector<int> cut(n, 0);
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) { cut[i] = 0; continue; }
        cut[i] = i; // worst: cut every character
        for (int j = 0; j < i; j++) {
            if (isPalin[j+1][i])
                cut[i] = min(cut[i], cut[j] + 1);
        }
    }
    return cut[n-1];
}

int main() {
    cout << minCut("aab")       << "\n"; // 1 ("aa"|"b")
    cout << minCut("a")         << "\n"; // 0
    cout << minCut("ab")        << "\n"; // 1
    cout << minCut("ababbbabbababa") << "\n"; // 3
    return 0;
}
