/*
 * QUESTION:
 * Booth's Algorithm
 * Find the lexicographically smallest rotation of a string s in O(n).
 * Input: String s
 * Output: Starting index of the lexicographically smallest rotation
 *
 * INTUITION:
 * Brute force: generate all n rotations and compare → O(n^2).
 * Booth's: use the failure function (like KMP's LPS) on the doubled string s+s
 * to find the canonical rotation in O(n).
 *
 * Key insight: the smallest rotation of s corresponds to a Lyndon word
 * at the beginning of s+s. We can find it using a modified KMP-style scan
 * on the concatenated string.
 *
 * Algorithm on doubled string t = s + s:
 * Maintain f[i] = failure function index (like KMP).
 * Use two pointers i and j where j is our candidate answer (start of best rotation).
 * At each step compare t[i % n] with t[(j + f[i-j-1] + 1) % n]:
 *   - If t[i] < t[j + f[i-j-1] + 1]: update j = i, reset comparison.
 *   - If t[i] > t[j + f[i-j-1] + 1]: reset candidate.
 *   - If equal: extend the match.
 *
 * The implementation below uses Booth's standard formulation with
 * a failure array f of size 2n and direct character comparisons on s+s.
 *
 * TC: O(n) — each character processed at most twice
 * SC: O(n) — failure function array of size 2n
 */

#include <bits/stdc++.h>
using namespace std;

int boothSmallestRotation(const string &s) {
    string t = s + s;
    int n = t.size();
    vector<int> f(n, -1);
    int k = 0; // current best start
    for (int j = 1; j < n; j++) {
        int i = f[j - 1 - k];
        while (i != -1 && t[j] != t[k + i + 1]) {
            if (t[j] < t[k + i + 1]) k = j - i - 1;
            i = f[i];
        }
        if (t[j] != t[k + i + 1]) {
            if (t[j] < t[k]) k = j;
            f[j - k] = -1;
        } else {
            f[j - k] = i + 1;
        }
    }
    return k; // 0-based index in s of the smallest rotation
}

int main() {
    string s = "bbaaccaadd";
    int idx = boothSmallestRotation(s);
    cout << "Start index: " << idx << "\n";
    // Smallest rotation: s[idx..] + s[..idx-1]
    cout << "Smallest rotation: " << (s.substr(idx) + s.substr(0, idx)) << "\n";

    s = "cba";
    idx = boothSmallestRotation(s);
    cout << "Start index: " << idx << "\n";
    cout << "Smallest rotation: " << (s.substr(idx) + s.substr(0, idx)) << "\n"; // "acb"
    return 0;
}
