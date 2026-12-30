/*
 * QUESTION:
 * Boyer-Moore Algorithm
 * Find all occurrences of pattern p in text t using bad-character and
 * good-suffix heuristics to skip large sections of text.
 * Input: Text t, Pattern p
 * Output: All 0-based starting indices of p in t
 *
 * INTUITION:
 * Unlike KMP/Z (left-to-right matching), Boyer-Moore matches RIGHT to LEFT.
 * When a mismatch occurs, two heuristics tell us how far to shift the pattern:
 *
 * Bad Character Heuristic:
 *   When mismatch at text position i with pattern position j,
 *   the bad character is t[i]. Find the rightmost occurrence of t[i] in p[0..j-1].
 *   Shift so that occurrence aligns with t[i].
 *   If t[i] not in p → shift the entire pattern past i.
 *   Shift = max(1, j - last_occurrence_of_t[i]_in_pattern)
 *
 * Good Suffix Heuristic (simplified here): take max of 1 shift.
 *
 * The bad character table: badChar[c] = last index of c in pattern
 * (or -1 if not present).
 *
 * In practice, Boyer-Moore is faster than KMP on natural language due to
 * large skips, especially with large alphabets.
 *
 * TC: O(n/m) best case (sub-linear!), O(n*m) worst case (bad input)
 * SC: O(256) for bad character table (constant, for 8-bit ASCII)
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> boyerMoore(const string &t, const string &p) {
    int n = t.size(), m = p.size();
    vector<int> result;
    if (m > n) return result;

    // Build bad character table
    int bad[256];
    fill(bad, bad + 256, -1);
    for (int i = 0; i < m; i++) bad[(unsigned char)p[i]] = i;

    int i = 0;
    while (i <= n - m) {
        int j = m - 1;
        while (j >= 0 && p[j] == t[i + j]) j--;
        if (j < 0) {
            result.push_back(i);
            i += (i + m < n) ? m - bad[(unsigned char)t[i + m]] : 1;
        } else {
            int shift = j - bad[(unsigned char)t[i + j]];
            i += max(1, shift);
        }
    }
    return result;
}

int main() {
    string t = "aabcaabxaab", p = "aab";
    vector<int> idx = boyerMoore(t, p);
    for (int i = 0; i < (int)idx.size(); i++) cout << idx[i] << " ";
    cout << "\n"; // 0 4 8
    return 0;
}
