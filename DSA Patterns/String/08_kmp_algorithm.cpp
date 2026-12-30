/*
 * QUESTION:
 * KMP (Knuth-Morris-Pratt) Algorithm
 * Find all occurrences of pattern p in text t by skipping redundant comparisons
 * using a precomputed failure/prefix function (LPS array).
 * Input: Text t, Pattern p
 * Output: All 0-based starting indices of p in t
 *
 * INTUITION:
 * Problem with naive: when mismatch at position j in pattern, we restart from j=0
 * and move text pointer by just 1. But we already compared some chars — wasted!
 *
 * KMP Idea:
 * Precompute LPS (Longest Proper Prefix which is also Suffix) for pattern p.
 * lps[i] = length of longest proper prefix of p[0..i] that is also a suffix.
 * When mismatch at j, instead of resetting j to 0, set j = lps[j-1].
 * This means "the first lps[j-1] chars of pattern still match" — skip them!
 *
 * Phase 1 — Build LPS:
 *   Use two pointers len=0 and i=1. If p[i]==p[len] → lps[i]=++len, i++.
 *   Else if len>0 → len=lps[len-1] (don't increment i).
 *   Else lps[i]=0, i++.
 *
 * Phase 2 — Search:
 *   i for text, j for pattern. On match: i++,j++. If j==m → found, j=lps[j-1].
 *   On mismatch: if j>0 → j=lps[j-1], else i++.
 *
 * TC: O(n + m) — linear in total string lengths
 * SC: O(m) — for the LPS array
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildLPS(const string &p) {
    int m = p.size();
    vector<int> lps(m, 0);
    int len = 0, i = 1;
    while (i < m) {
        if (p[i] == p[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    return lps;
}

vector<int> kmpSearch(const string &t, const string &p) {
    int n = t.size(), m = p.size();
    vector<int> lps = buildLPS(p);
    vector<int> result;
    int i = 0, j = 0;
    while (i < n) {
        if (t[i] == p[j]) {
            i++; j++;
        }
        if (j == m) {
            result.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && t[i] != p[j]) {
            if (j > 0) j = lps[j - 1];
            else i++;
        }
    }
    return result;
}

int main() {
    string t = "aabcaabxaaab", p = "aab";
    vector<int> idx = kmpSearch(t, p);
    for (int i = 0; i < (int)idx.size(); i++) cout << idx[i] << " ";
    cout << "\n"; // 0 4
    return 0;
}
