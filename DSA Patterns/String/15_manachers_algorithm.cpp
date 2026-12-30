/*
 * QUESTION:
 * Manacher's Algorithm
 * Find all palindromic substrings in O(n) by exploiting palindrome symmetry.
 * Computes p[i] = radius of the palindrome centered at position i in
 * the transformed string.
 * Input: String s
 * Output: Length of longest palindromic substring
 *
 * INTUITION:
 * Transform s into t by inserting '#' between characters and at ends:
 * s = "abba" → t = "#a#b#b#a#"  (length = 2n+1)
 * This unifies odd and even palindromes — all become odd-length in t.
 *
 * p[i] = palindrome radius at t[i] (p[i] = 0 means just the char itself).
 * For original s: palindrome length = p[i] (after transformation).
 *
 * Key speedup: maintain center c and right boundary r of the rightmost palindrome.
 * For position i:
 *   - mirror = 2*c - i (i's mirror about c)
 *   - If i < r: p[i] = min(r - i, p[mirror]) — use mirror's value but cap at r
 *   - Then try to expand beyond r (amortized O(1) total expansions)
 *   - If we expanded past r: update c = i, r = i + p[i]
 *
 * Why O(n)? r only moves right. Total expansions = O(n) amortized.
 *
 * TC: O(n) — linear due to the rightmost boundary trick
 * SC: O(n) — transformed string + p array
 */

#include <bits/stdc++.h>
using namespace std;

int manacher(const string &s) {
    // Transform
    string t = "#";
    for (int i = 0; i < (int)s.size(); i++) { t += s[i]; t += '#'; }
    int n = t.size();
    vector<int> p(n, 0);
    int c = 0, r = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        int mirror = 2 * c - i;
        if (i < r) p[i] = min(r - i, p[mirror]);
        // expand
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < n && t[i - p[i] - 1] == t[i + p[i] + 1])
            p[i]++;
        if (i + p[i] > r) { c = i; r = i + p[i]; }
        ans = max(ans, p[i]);
    }
    return ans; // = length of longest palindromic substring
}

int main() {
    cout << manacher("babad")   << "\n"; // 3
    cout << manacher("cbbd")    << "\n"; // 2
    cout << manacher("racecar") << "\n"; // 7
    return 0;
}
