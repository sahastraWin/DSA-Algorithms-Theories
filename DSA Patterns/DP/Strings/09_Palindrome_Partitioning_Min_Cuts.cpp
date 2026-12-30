/*
 * Problem: Given string s, find the minimum number of cuts needed
 * to partition s such that every partition is a palindrome.
 *
 * Input:
 * s = "aab"
 * Output: 1  (cut: "aa" | "b", both palindromes)
 *
 * Input:
 * s = "ababbbabbababa"
 * Output: 3
 *
 * Intuition:
 * - Precompute isPalin[i][j] = true if s[i..j] is palindrome: O(N^2)
 * - dp[i] = minimum cuts for s[0..i]
 * - Base: if s[0..i] is itself a palindrome → dp[i] = 0 (no cut needed)
 * - Transition: try every cut position j from 0 to i:
 *   if s[j..i] is palindrome:
 *     dp[i] = min(dp[i], dp[j-1] + 1)
 *   meaning: left part s[0..j-1] costs dp[j-1] cuts,
 *            right part s[j..i] is palindrome (0 more cuts),
 *            the CUT itself adds 1
 * - Answer: dp[n-1]
 *
 * WHY TWO SEPARATE DPs?
 * isPalin is needed first to answer "is s[i..j] a palindrome?" in O(1)
 * Then dp[i] uses isPalin to find min cuts
 *
 * TC: O(N^2) precompute + O(N^2) for dp = O(N^2)
 * SC: O(N^2) for isPalin table
 */

#include <bits/stdc++.h>
using namespace std;

bool isPalin[1005][1005];
int dp[1005];

int minCuts(string& s) {
    int n = s.size();

    // Step 1: Precompute palindrome table (interval DP)
    for (int i = 0; i < n; i++) isPalin[i][i] = true;
    for (int i = 0; i < n-1; i++) isPalin[i][i+1] = (s[i] == s[i+1]);

    for (int len = 3; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            isPalin[i][j] = (s[i] == s[j]) && isPalin[i+1][j-1];
        }
    }

    // Step 2: dp[i] = min cuts for s[0..i]
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) {
            dp[i] = 0;  // whole prefix is palindrome, no cuts needed
        } else {
            dp[i] = i;  // max cuts = i (cut every single char)
            for (int j = 1; j <= i; j++) {
                if (isPalin[j][i]) {
                    // s[j..i] is palindrome → cut before j
                    dp[i] = min(dp[i], dp[j-1] + 1);
                }
            }
        }
    }
    return dp[n-1];
}

int main() {
    string s; cin >> s;
    cout << minCuts(s) << "\n";

    /*
     * TC: O(N^2)
     * SC: O(N^2)
     */
}
