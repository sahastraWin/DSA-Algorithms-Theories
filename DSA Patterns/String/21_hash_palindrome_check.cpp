/*
 * QUESTION:
 * Hash-based Palindrome Check
 * Use forward and reverse prefix hashes to check whether any substring
 * s[l..r] is a palindrome in O(1) per query after O(n) preprocessing.
 * Input: String s, queries (l, r)
 * Output: Whether s[l..r] is a palindrome
 *
 * INTUITION:
 * A substring s[l..r] is a palindrome iff it equals its own reverse.
 * Compute two prefix hash arrays:
 *   1. Forward hash of s           (left to right)
 *   2. Forward hash of rev(s)      (= reverse hash of s, right to left)
 *
 * For query (l, r):
 *   Forward hash of s[l..r] must equal Reverse hash of s[l..r].
 *   Reverse hash of s[l..r] = forward hash of rev(s)[n-1-r .. n-1-l]
 *
 * Let rev = reversed string. Then:
 *   palindrome iff fwd.get(l, r) == rev_hash.get(n-1-r, n-1-l)
 *
 * This allows O(1) palindrome queries after O(n) setup.
 * Useful when you need to answer many palindrome queries online.
 *
 * TC: O(n) preprocessing, O(1) per query
 * SC: O(n) — two rolling hash arrays (forward + reverse)
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7, BASE = 31;

struct RollingHash {
    vector<long long> h, pw;
    RollingHash(const string &s) {
        int n = s.size();
        h.resize(n+1, 0); pw.resize(n+1, 1);
        for (int i = 0; i < n; i++) {
            h[i+1] = (h[i] * BASE + (s[i] - 'a' + 1)) % MOD;
            pw[i+1] = pw[i] * BASE % MOD;
        }
    }
    long long get(int l, int r) {
        return (h[r+1] - h[l] * pw[r-l+1] % MOD + MOD) % MOD;
    }
};

struct PalindromeHash {
    int n;
    RollingHash fwd, rev;
    PalindromeHash(const string &s) : n(s.size()), fwd(s), rev(string(s.rbegin(), s.rend())) {}
    bool isPalindrome(int l, int r) {
        return fwd.get(l, r) == rev.get(n - 1 - r, n - 1 - l);
    }
};

int main() {
    string s = "abacaba";
    PalindromeHash ph(s);
    cout << ph.isPalindrome(0, 6) << "\n"; // 1 (whole string "abacaba")
    cout << ph.isPalindrome(0, 2) << "\n"; // 1 ("aba")
    cout << ph.isPalindrome(0, 1) << "\n"; // 0 ("ab")
    cout << ph.isPalindrome(2, 4) << "\n"; // 1 ("aca")
    return 0;
}
