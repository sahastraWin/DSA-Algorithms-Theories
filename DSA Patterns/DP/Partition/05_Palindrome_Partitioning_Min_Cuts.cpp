/*
 * Problem: Given string s, partition it into minimum number of
 * parts such that each part is a palindrome.
 * Return minimum number of CUTS (parts - 1).
 *
 * Input: s = "aab"
 * Output: 1   ("aa" | "b")
 *
 * Input: s = "abcba"
 * Output: 0   (entire string is a palindrome)
 *
 * Intuition:
 * - Precompute isPalin[i][j] in O(N^2)
 * - dp[i] = minimum cuts for s[0..i]
 * - Base: if s[0..i] is palindrome → dp[i] = 0
 * - Transition: for each j from 1 to i:
 *   if s[j..i] is palindrome:
 *     dp[i] = min(dp[i], dp[j-1] + 1)
 *   (dp[j-1] = min cuts for s[0..j-1], add 1 cut before j)
 * - Answer: dp[n-1]
 *
 * WHY THIS IS PARTITION DP:
 * dp[i] = min over all j where s[j..i] is palindrome of (dp[j-1] + 1)
 * This is the pattern: dp[i] = min(dp[j] + cost(j+1, i))
 * where cost(j, i) = 0 if s[j..i] is palindrome, else INF (skip)
 * and cost is "valid" → one more cut
 *
 * TC: O(N^2) precompute + O(N^2) DP = O(N^2)
 * SC: O(N^2) for isPalin table
 */

#include <bits/stdc++.h>
using namespace std;

bool isPalin[1005][1005];
int dp[1005];

int palindromePartition(string& s) {
    /*
     * Intuition:
     * Step 1: Build palindrome table using interval DP
     *   isPalin[i][j] = true if s[i..j] is palindrome
     * Step 2: dp[i] = min cuts for s[0..i]
     *   If s[0..i] is palindrome → 0 cuts
     *   Else try all splits: dp[i] = min(dp[j-1]+1) where s[j..i] is palindrome
     */
    int n = s.size();

    // Step 1: Build palindrome lookup table
    for (int i = 0; i < n; i++) isPalin[i][i] = true;
    for (int i = 0; i < n-1; i++)
        isPalin[i][i+1] = (s[i] == s[i+1]);

    for (int len = 3; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            isPalin[i][j] = (s[i] == s[j]) && isPalin[i+1][j-1];
        }
    }

    // Step 2: Partition DP
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) {
            dp[i] = 0;  // whole prefix is palindrome: 0 cuts
        } else {
            dp[i] = i;  // worst case: cut every character
            for (int j = 1; j <= i; j++) {
                if (isPalin[j][i]) {
                    dp[i] = min(dp[i], dp[j-1] + 1);
                }
            }
        }
    }
    return dp[n-1];
}

int main() {
    string s; cin >> s;
    cout << palindromePartition(s) << "\n";

    /*
     * TC: O(N^2)
     * SC: O(N^2)
     */
}
