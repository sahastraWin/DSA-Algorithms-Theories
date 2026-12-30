/*
 * QUESTION:
 * Polynomial Rolling Hash
 * Map strings to integers for O(1) substring comparison after O(n) preprocessing.
 * Compute prefix hashes so that hash of any substring s[l..r] can be retrieved
 * in O(1) time.
 * Input: String s, and queries (l, r) asking for hash of s[l..r]
 * Output: Hash value of each queried substring
 *
 * INTUITION:
 * Assign each character a value (e.g., a=1, b=2, ..., z=26).
 * Hash of string s[0..n-1] = s[0]*B^(n-1) + s[1]*B^(n-2) + ... + s[n-1]*B^0 (mod MOD)
 * where B is a base (prime, e.g. 31) and MOD is a large prime (e.g. 1e9+7).
 *
 * Precompute prefix hashes:
 *   h[0] = 0
 *   h[i] = h[i-1] * B + val(s[i-1])   (1-indexed)
 *
 * Precompute powers: pw[i] = B^i % MOD
 *
 * Substring hash s[l..r] (0-indexed):
 *   hash(l, r) = (h[r+1] - h[l] * pw[r-l+1]) % MOD
 *
 * This is the "prefix hash" trick — analogous to prefix sums.
 * Two substrings are equal iff their hashes match (with tiny collision probability).
 *
 * Use case: O(1) comparison of any two substrings → enables O(n log n) LCP via binary search.
 *
 * TC: O(n) preprocessing, O(1) per query
 * SC: O(n) for prefix hash and power arrays
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7, BASE = 31;

struct RollingHash {
    vector<long long> h, pw;
    RollingHash(const string &s) {
        int n = s.size();
        h.resize(n + 1, 0);
        pw.resize(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h[i + 1] = (h[i] * BASE + (s[i] - 'a' + 1)) % MOD;
            pw[i + 1] = pw[i] * BASE % MOD;
        }
    }
    // hash of s[l..r] (0-indexed)
    long long get(int l, int r) {
        return (h[r + 1] - h[l] * pw[r - l + 1] % MOD + MOD) % MOD;
    }
};

int main() {
    string s = "abcabc";
    RollingHash rh(s);
    // s[0..2] = "abc", s[3..5] = "abc" — hashes should match
    cout << rh.get(0, 2) << "\n";
    cout << rh.get(3, 5) << "\n";
    cout << (rh.get(0, 2) == rh.get(3, 5) ? "Equal" : "Not Equal") << "\n"; // Equal
    return 0;
}
