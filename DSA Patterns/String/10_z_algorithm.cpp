/*
 * QUESTION:
 * Z-Algorithm
 * Build Z-array where Z[i] = length of the longest substring starting at
 * index i in string s that matches a prefix of s.
 * Use it for pattern matching: find all occurrences of pattern p in text t.
 * Input: Text t, Pattern p
 * Output: All 0-based starting indices of p in t
 *
 * INTUITION:
 * Concatenate: combined = p + "$" + t  ($ is a separator not in alphabet)
 * Build Z-array for combined.
 * Z[i] = length of match of combined[i..] with prefix of combined.
 * If Z[i] == m (length of p) at any position i in the t-part,
 * then p occurs at position i - m - 1 in t.
 *
 * Building Z-array efficiently:
 * Maintain a window [L, R] = rightmost Z-box seen so far.
 * For position i:
 *   - If i > R: naively extend from i. Update L=i, R=i+Z[i]-1.
 *   - If i <= R: Z[i] = min(R-i+1, Z[i-L]).
 *     If Z[i-L] < R-i+1 → we already know Z[i], stop.
 *     Else try extending beyond R.
 * This avoids recomputing already-matched characters.
 *
 * TC: O(n + m) — each character extended at most once (amortized)
 * SC: O(n + m) — for the combined string and Z-array
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildZ(const string &s) {
    int n = s.size();
    vector<int> z(n, 0);
    int L = 0, R = 0;
    for (int i = 1; i < n; i++) {
        if (i < R) z[i] = min(R - i, z[i - L]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > R) { L = i; R = i + z[i]; }
    }
    return z;
}

vector<int> zSearch(const string &t, const string &p) {
    string combined = p + "$" + t;
    vector<int> z = buildZ(combined);
    int m = p.size();
    vector<int> result;
    for (int i = m + 1; i < (int)combined.size(); i++) {
        if (z[i] == m) result.push_back(i - m - 1);
    }
    return result;
}

int main() {
    string t = "aabcaabxaab", p = "aab";
    vector<int> idx = zSearch(t, p);
    for (int i = 0; i < (int)idx.size(); i++) cout << idx[i] << " ";
    cout << "\n"; // 0 4 8
    return 0;
}
