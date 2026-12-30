/*
 * Problem: Given string s, find the longest contiguous substring
 * that is a palindrome. (NOTE: substring = contiguous, NOT subsequence)
 *
 * Input:
 * s = "babad"
 * Output: 3  ("bab" or "aba")
 *
 * Input:
 * s = "cbbd"
 * Output: 2  ("bb")
 *
 * Intuition (Method 1 - Interval DP):
 * - dp[i][j] = true if s[i..j] is a palindrome
 * - s[i..j] is palindrome if:
 *   s[i] == s[j] AND s[i+1..j-1] is also a palindrome
 * - Base cases:
 *   dp[i][i] = true (single char)
 *   dp[i][i+1] = (s[i] == s[i+1]) (two chars)
 * - Track max length and start index
 *
 * Intuition (Method 2 - Expand Around Center): O(N^2) time, O(1) space
 * - Every palindrome has a CENTER (single char or two same chars)
 * - Expand outward from each center while characters match
 * - Try all 2N-1 possible centers (N single chars + N-1 pairs)
 * - Much more space efficient than DP table
 *
 * Intuition (Method 3 - Manacher's Algorithm): O(N) time
 * - Uses symmetry of palindromes to avoid redundant expansion
 * - For CP, Manacher's is optimal but complex to implement
 *
 * TC: O(N^2) for DP and expand-center, O(N) for Manacher's
 * SC: O(N^2) for DP, O(1) for expand-center, O(N) for Manacher's
 */

#include <bits/stdc++.h>
using namespace std;

// Method 1: Interval DP
string longestPalSubstringDP(string& s) {
    int n = s.size();
    vector<vector<bool>> dp(n, vector<bool>(n, false));
    int start = 0, maxLen = 1;

    // All single chars are palindromes
    for (int i = 0; i < n; i++) dp[i][i] = true;

    // Check length 2
    for (int i = 0; i < n-1; i++) {
        if (s[i] == s[i+1]) {
            dp[i][i+1] = true;
            start = i;
            maxLen = 2;
        }
    }

    // Check lengths 3 and above
    for (int len = 3; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            if (s[i] == s[j] && dp[i+1][j-1]) {
                dp[i][j] = true;
                if (len > maxLen) {
                    start = i;
                    maxLen = len;
                }
            }
        }
    }
    return s.substr(start, maxLen);
}

// Method 2: Expand Around Center (O(1) space)
string longestPalSubstringExpand(string& s) {
    int n = s.size();
    int start = 0, maxLen = 1;

    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) {
            if (r - l + 1 > maxLen) {
                maxLen = r - l + 1;
                start = l;
            }
            l--; r++;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);     // odd length palindromes
        expand(i, i+1);   // even length palindromes
    }
    return s.substr(start, maxLen);
}

// Method 3: Manacher's Algorithm O(N)
string manacher(string& s) {
    // Transform: "abc" → "#a#b#c#"
    string t = "#";
    for (char c : s) { t += c; t += '#'; }
    int n = t.size();

    vector<int> p(n, 0);  // p[i] = palindrome radius at center i
    int c = 0, r = 0;     // center and right boundary of rightmost palindrome

    for (int i = 0; i < n; i++) {
        if (i < r) p[i] = min(r - i, p[2*c - i]);  // mirror

        // Expand around center i
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < n &&
               t[i - p[i] - 1] == t[i + p[i] + 1])
            p[i]++;

        // Update rightmost palindrome
        if (i + p[i] > r) { c = i; r = i + p[i]; }
    }

    // Find max palindrome
    int maxLen = 0, center = 0;
    for (int i = 0; i < n; i++)
        if (p[i] > maxLen) { maxLen = p[i]; center = i; }

    int start = (center - maxLen) / 2;
    return s.substr(start, maxLen);
}

int main() {
    string s; cin >> s;
    cout << longestPalSubstringExpand(s) << "\n";
    cout << manacher(s) << "\n";

    /*
     * TC: O(N^2) for DP/expand, O(N) for Manacher's
     * SC: O(N^2) for DP, O(1) for expand, O(N) for Manacher's
     */
}
