/*
 * QUESTION:
 * Naive / Brute Force String Search
 * Find all occurrences of pattern p in text t by sliding and comparing
 * character by character.
 * Input: Text string t, pattern string p
 * Output: All 0-based starting indices where p occurs in t
 *
 * INTUITION:
 * Try every possible starting position i in t (from 0 to n-m).
 * At each position i, check if t[i..i+m-1] matches p[0..m-1].
 * Use inner loop variable j from 0 to m-1.
 * If all m characters match → record index i.
 * If any character mismatches → break inner loop and try next i.
 * Simple but O(n*m) in worst case (e.g., "aaa...a" with pattern "aaa...ab").
 * This is the foundation before learning KMP/Rabin-Karp.
 *
 * TC: O(n * m) — for each of n positions, up to m comparisons
 * SC: O(1) — no extra data structures
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> naiveSearch(const string &t, const string &p) {
    int n = t.size(), m = p.size();
    vector<int> result;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && t[i + j] == p[j]) {
            j++;
        }
        if (j == m) result.push_back(i);
    }
    return result;
}

int main() {
    string t = "aabcaabxaaaz", p = "aab";
    vector<int> idx = naiveSearch(t, p);
    for (int i = 0; i < (int)idx.size(); i++) {
        cout << idx[i] << " ";
    }
    cout << "\n"; // 0 4
    return 0;
}
