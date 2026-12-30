/*
 * String Hashing - Polynomial Rolling Hash
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;
const long long BASE = 31;

// Precompute prefix hashes and powers
vector<long long> buildHash(string s) {
    int n = s.size();
    vector<long long> h(n + 1, 0), pw(n + 1, 1);

    for (int i = 0; i < n; i++) {
        h[i + 1] = (h[i] * BASE + (s[i] - 'a' + 1)) % MOD;
        pw[i + 1] = pw[i] * BASE % MOD;
    }

    return h;  // return both h and pw in practice
}

// Hash of substring s[l..r] (0-indexed, inclusive)
long long getHash(vector<long long>& h, vector<long long>& pw, int l, int r) {
    return (h[r + 1] - h[l] * pw[r - l + 1] % MOD + MOD) % MOD;
}

vector<int> rabinKarp(string s, string p) {
    int n = s.size(), m = p.size();
    vector<int> result;

    vector<long long> hs(n + 1, 0), hp(m + 1, 0), pw(max(n, m) + 1, 1);

    for (int i = 0; i < n; i++)
        hs[i + 1] = (hs[i] * BASE + (s[i] - 'a' + 1)) % MOD;
    for (int i = 0; i < m; i++)
        hp[i + 1] = (hp[i] * BASE + (p[i] - 'a' + 1)) % MOD;
    for (int i = 1; i <= max(n, m); i++)
        pw[i] = pw[i - 1] * BASE % MOD;

    long long patHash = hp[m];

    for (int i = 0; i <= n - m; i++) {
        long long subHash = (hs[i + m] - hs[i] * pw[m] % MOD + MOD) % MOD;
        if (subHash == patHash)
            result.push_back(i);  // potential match (verify if hash collisions possible)
    }

    return result;
}

int main() {
    string s = "abcabc";
    auto h = buildHash(s);
    vector<long long> pw(s.size() + 1, 1);
    for (size_t i = 1; i < pw.size(); i++) pw[i] = pw[i - 1] * BASE % MOD;
    assert(getHash(h, pw, 0, 2) == getHash(h, pw, 3, 5));
    assert(getHash(h, pw, 0, 2) != getHash(h, pw, 1, 3));
    assert((rabinKarp("abcabc", "abc") == vector<int>{0, 3}));
    cout << "String Hashing: all checks passed\n";
    return 0;
}
