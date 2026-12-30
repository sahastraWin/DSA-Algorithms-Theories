/*
 * QUESTION:
 * Longest Palindromic Substring
 * Find the longest contiguous palindrome within string s.
 * Input: String s
 * Output: The longest palindromic substring
 *
 * INTUITION:
 * Expand Around Center approach:
 * Every palindrome has a "center". For odd-length: single char center.
 * For even-length: center is between two chars.
 * There are 2n-1 possible centers for a string of length n.
 *
 * For each center, expand outward while s[left] == s[right].
 * Track the maximum length palindrome found.
 *
 * Why this works:
 * A palindrome must look the same from its center outward.
 * So starting from any center and expanding greedily gives the longest
 * palindrome with that center.
 *
 * Compared to DP (O(n^2) time + O(n^2) space), expand-around-center
 * achieves O(n^2) time with O(1) space — a big space win.
 *
 * For O(n) solution → use Manacher's Algorithm (see next problem).
 *
 * TC: O(n^2) — 2n-1 centers, each expand up to O(n) steps
 * SC: O(1) — only index variables, no extra arrays
 */

#include <bits/stdc++.h>
using namespace std;

string longestPalindrome(const string &s) {
    int n = s.size(), start = 0, maxLen = 1;

    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
        // after loop: s[l+1..r-1] is palindrome
        if (r - l - 1 > maxLen) {
            maxLen = r - l - 1;
            start = l + 1;
        }
    };

    for (int i = 0; i < n; i++) {
        expand(i, i);     // odd length
        expand(i, i + 1); // even length
    }
    return s.substr(start, maxLen);
}

int main() {
    cout << longestPalindrome("babad")  << "\n"; // "bab" or "aba"
    cout << longestPalindrome("cbbd")   << "\n"; // "bb"
    cout << longestPalindrome("racecar")<< "\n"; // "racecar"
    return 0;
}
