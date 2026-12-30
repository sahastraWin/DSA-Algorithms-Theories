/*
 * QUESTION:
 * Double Hashing
 * Use two independent hash functions to drastically reduce collision probability
 * when comparing strings or substrings.
 * Input: String s, query pairs (l1,r1) and (l2,r2) to check equality
 * Output: Whether the two substrings are equal
 *
 * INTUITION:
 * Single hash has collision probability ~1/MOD per comparison.
 * With MOD ~1e9, in O(n^2) comparisons we expect ~n^2/MOD ≈ 1 collision.
 * For competitive programming, this may cause Wrong Answer.
 *
 * Solution: Use two independent hashes (different BASE and MOD).
 * Two strings are considered equal only if BOTH hashes match.
 * Collision probability: 1/MOD1 * 1/MOD2 ≈ 1/(1e18) — virtually zero.
 *
 * Implementation: maintain two RollingHash objects simultaneously.
 * Pair<hash1, hash2> uniquely identifies any substring with overwhelming probability.
 *
 * When to use:
 * - Suffix Array construction verification
 * - String equality checks in hashing-based algorithms
 * - Rabin-Karp with multiple patterns
 * - Anywhere a single hash might collide
 *
 * TC: O(n) preprocessing, O(1) per query (same as single hash)
 * SC: O(n) — two sets of prefix hash and power arrays
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD1 = 1e9 + 7,  BASE1 = 31;
const long long MOD2 = 1e9 + 9,  BASE2 = 37;

struct DoubleHash {
    vector<long long> h1, h2, pw1, pw2;
    DoubleHash(const string &s) {
        int n = s.size();
        h1.resize(n+1,0); h2.resize(n+1,0);
        pw1.resize(n+1,1); pw2.resize(n+1,1);
        for (int i = 0; i < n; i++) {
            int v = s[i] - 'a' + 1;
            h1[i+1] = (h1[i] * BASE1 + v) % MOD1;
            h2[i+1] = (h2[i] * BASE2 + v) % MOD2;
            pw1[i+1] = pw1[i] * BASE1 % MOD1;
            pw2[i+1] = pw2[i] * BASE2 % MOD2;
        }
    }
    pair<long long,long long> get(int l, int r) {
        long long g1 = (h1[r+1] - h1[l] * pw1[r-l+1] % MOD1 + MOD1) % MOD1;
        long long g2 = (h2[r+1] - h2[l] * pw2[r-l+1] % MOD2 + MOD2) % MOD2;
        return {g1, g2};
    }
    bool equal(int l1, int r1, int l2, int r2) {
        return get(l1, r1) == get(l2, r2);
    }
};

int main() {
    string s = "abcxyzabc";
    DoubleHash dh(s);
    // s[0..2]="abc" vs s[6..8]="abc"
    cout << (dh.equal(0, 2, 6, 8) ? "Equal" : "Not Equal") << "\n";   // Equal
    // s[0..2]="abc" vs s[3..5]="xyz"
    cout << (dh.equal(0, 2, 3, 5) ? "Equal" : "Not Equal") << "\n";   // Not Equal
    return 0;
}
