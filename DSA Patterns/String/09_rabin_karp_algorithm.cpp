/*
 * QUESTION:
 * Rabin-Karp Algorithm
 * Use rolling hash to find all occurrences of pattern p in text t
 * in expected O(n+m) time.
 * Input: Text t, Pattern p
 * Output: All 0-based starting indices of p in t
 *
 * INTUITION:
 * Instead of comparing characters one-by-one, hash the pattern and
 * compare hashes. If hash matches → verify with actual comparison (to
 * handle hash collisions). If no match → slide window by 1.
 *
 * Rolling Hash:
 * Treat the string as a base-b number mod a large prime.
 * hash(s[i..i+m-1]) = (s[i]*b^(m-1) + s[i+1]*b^(m-2) + ... + s[i+m-1]) % MOD
 *
 * Slide the window:
 * new_hash = (old_hash - s[i]*b^(m-1)) * b + s[i+m]
 * This update is O(1) — "rolling" the hash removes the old leading char
 * and adds the new trailing char.
 *
 * Collisions: Hash match does NOT guarantee string match. Always confirm
 * with O(m) character comparison (spurious hits are rare with good MOD/base).
 *
 * TC: O(n + m) expected, O(n*m) worst case (due to collisions)
 * SC: O(1) — only a few hash variables
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> rabinKarp(const string &t, const string &p) {
    int n = t.size(), m = p.size();
    const long long MOD = 1e9 + 7, BASE = 31;
    vector<int> result;
    if (m > n) return result;

    long long hp = 0, ht = 0, power = 1;
    for (int i = 0; i < m - 1; i++) power = power * BASE % MOD;

    for (int i = 0; i < m; i++) {
        hp = (hp * BASE + (p[i] - 'a' + 1)) % MOD;
        ht = (ht * BASE + (t[i] - 'a' + 1)) % MOD;
    }

    for (int i = 0; i <= n - m; i++) {
        if (hp == ht) {
            // verify to handle collisions
            int j = 0;
            while (j < m && t[i + j] == p[j]) j++;
            if (j == m) result.push_back(i);
        }
        if (i < n - m) {
            ht = (ht - (t[i] - 'a' + 1) * power % MOD + MOD) % MOD;
            ht = (ht * BASE + (t[i + m] - 'a' + 1)) % MOD;
        }
    }
    return result;
}

int main() {
    string t = "aabcaabxaab", p = "aab";
    vector<int> idx = rabinKarp(t, p);
    for (int i = 0; i < (int)idx.size(); i++) cout << idx[i] << " ";
    cout << "\n"; // 0 4 8
    return 0;
}
