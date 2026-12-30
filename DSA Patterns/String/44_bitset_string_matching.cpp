/*
 * QUESTION:
 * Bitset String Matching
 * Use bitset operations to accelerate multi-pattern matching in O(n*m/64).
 * Specifically: find all positions in text t where pattern p occurs,
 * using bitwise parallelism to process 64 characters simultaneously.
 * Input: Text t, Pattern p
 * Output: All 0-based starting indices where p occurs in t
 *
 * INTUITION:
 * Shift-Or (Bitap / Baeza-Yates-Gonnet) Algorithm:
 * For each character c in the alphabet, precompute a bitmask D[c]:
 *   D[c][j] = 0 if p[j] == c, else 1.
 *   (Bit j is 0 iff pattern position j matches character c.)
 *
 * Maintain a state bitmask R (size m):
 *   R[j] = 0 if there's an active match ending at pattern position j.
 * Initially R = all 1s (no match active).
 *
 * For each text character t[i]:
 *   R = (R << 1) | D[t[i]]
 *   (Shift state left by 1 to advance all active matches by one position,
 *    then OR with D[t[i]] to kill matches where t[i] ≠ p[current_pos].)
 *   If R[m-1] == 0: match found at i-m+1.
 *
 * With C++ bitset<M>: the bitwise operations are done in hardware 64-bit words.
 * For pattern length m: uses m/64 words → 64× speedup over character-by-character.
 * Excellent for short patterns and multiple searches.
 *
 * TC: O(n * m/64) — n text chars, each update is O(m/64) bitset ops
 * SC: O(ALPHA * m/64) — one bitset per alphabet character
 */

#include <bits/stdc++.h>
using namespace std;

// Using dynamic bitset via uint64_t words for general m
vector<int> bitsetSearch(const string &t, const string &p) {
    int n = t.size(), m = p.size();
    vector<int> result;
    if (m == 0 || m > 64) return result; // simplified: handle m<=64 here

    uint64_t D[256];
    fill(D, D+256, ~0ULL); // all 1s by default
    for (int j = 0; j < m; j++) D[(unsigned char)p[j]] &= ~(1ULL << j); // set bit j to 0 for p[j]

    uint64_t R = ~0ULL; // all 1s: no active match
    uint64_t accept = 1ULL << (m-1);
    for (int i = 0; i < n; i++) {
        R = (R << 1) | D[(unsigned char)t[i]];
        if (!(R & accept)) result.push_back(i - m + 1);
    }
    return result;
}

int main() {
    string t = "aabcaabxaab", p = "aab";
    vector<int> idx = bitsetSearch(t, p);
    cout << "Pattern \"" << p << "\" found at: ";
    for (int i = 0; i < (int)idx.size(); i++) cout << idx[i] << " ";
    cout << "\n"; // 0 4 8

    // Demonstrate with a longer pattern
    t = "this is a test string for bitset matching";
    p = "bitset";
    idx = bitsetSearch(t, p);
    cout << "Pattern \"" << p << "\" found at: ";
    for (int i = 0; i < (int)idx.size(); i++) cout << idx[i] << " ";
    cout << "\n";
    return 0;
}
