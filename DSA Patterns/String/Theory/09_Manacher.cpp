/*
 * Manacher's Algorithm - O(n) Longest Palindromic Substring
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Returns array P where P[i] = radius of longest palindrome centered at i
// Works on transformed string: "abc" -> "#a#b#c#"
// This handles both even and odd length palindromes uniformly

string longestPalinManacher(string s) {
    // Transform: insert # between every char and at boundaries
    string t = "#";
    for (char c : s) { t += c; t += '#'; }
    int n = t.size();
    vector<int> P(n, 0);
    int center = 0, right = 0;  // rightmost palindrome boundary

    for (int i = 1; i < n - 1; i++) {
        int mirror = 2 * center - i;  // mirror of i w.r.t. center

        if (i < right)
            P[i] = min(right - i, P[mirror]);

        // Expand around i
        while (i + P[i] + 1 < n && i - P[i] - 1 >= 0
               && t[i + P[i] + 1] == t[i - P[i] - 1])
            P[i]++;

        // Update center and right boundary
        if (i + P[i] > right) {
            center = i;
            right = i + P[i];
        }
    }

    // Find maximum
    int maxLen = 0, centerIdx = 0;
    for (int i = 0; i < n; i++) {
        if (P[i] > maxLen) {
            maxLen = P[i];
            centerIdx = i;
        }
    }

    // Extract from original string
    int start = (centerIdx - maxLen) / 2;
    return s.substr(start, maxLen);
}

int main() {
    assert(longestPalinManacher("forgeeksskeegfor") == "geeksskeeg");
    assert(longestPalinManacher("abaxyz") == "aba");
    cout << "Manacher's Algorithm: all checks passed\n";
    return 0;
}
