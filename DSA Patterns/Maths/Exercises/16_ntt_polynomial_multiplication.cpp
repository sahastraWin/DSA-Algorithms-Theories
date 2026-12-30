/*
=============================================================================
  FFT / NTT — POLYNOMIAL MULTIPLICATION
=============================================================================
  INTUITION:
  Multiply two degree-n polynomials naively: O(n^2).
  NTT makes it O(n log n).

  Key insight — Convolution Theorem:
    Multiplying polynomials in COEFFICIENT form is equivalent to
    pointwise multiplication in EVALUATION form (at n+m points).

  NTT (Number Theoretic Transform) = FFT over a finite field (mod p).
  Avoids floating point precision issues. Uses primitive roots instead
  of complex roots of unity.
  Common NTT prime: 998244353 (has primitive root 3, 2^23 | p-1).

  Algorithm (Cooley-Tukey):
    1. EVALUATE both polynomials at n = 2^k roots of unity: O(n log n).
       Split into even and odd coefficients (DFT divide & conquer):
       DFT(A) at w^k = DFT(A_even) at w^{2k} + w^k * DFT(A_odd) at w^{2k}
    2. POINTWISE multiply: O(n).
    3. INVERSE NTT to recover coefficients: O(n log n).

  Think: converting between coefficient ↔ point-value representations is
  like converting between time ↔ frequency domain in signal processing.
  Multiplication in frequency domain = convolution in time domain.

  TC: O(n log n)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll NTT_MOD = 998244353; // prime, 2^23 | NTT_MOD-1, primitive root = 3
const ll NTT_G = 3;

ll nttPow(ll base, ll exp, ll mod) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod; exp >>= 1;
    }
    return result;
}

void ntt(vector<ll>& a, bool inverse) {
    int n = a.size();
    // Bit-reversal permutation
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    // Butterfly operations
    for (int len = 2; len <= n; len <<= 1) {
        ll w = inverse
            ? nttPow(NTT_G, NTT_MOD - 1 - (NTT_MOD - 1) / len, NTT_MOD)
            : nttPow(NTT_G, (NTT_MOD - 1) / len, NTT_MOD);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j];
                ll v = a[i + j + len / 2] * wn % NTT_MOD;
                a[i + j]           = (u + v) % NTT_MOD;
                a[i + j + len / 2] = (u - v + NTT_MOD) % NTT_MOD;
                wn = wn * w % NTT_MOD;
            }
        }
    }
    if (inverse) {
        ll n_inv = nttPow(n, NTT_MOD - 2, NTT_MOD);
        for (ll& x : a) x = x * n_inv % NTT_MOD;
    }
}

// Multiply two polynomials mod NTT_MOD
vector<ll> polyMultiply(vector<ll> a, vector<ll> b) {
    int result_size = a.size() + b.size() - 1;
    int n = 1;
    while (n < result_size) n <<= 1;
    a.resize(n); b.resize(n);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % NTT_MOD;
    ntt(a, true);
    a.resize(result_size);
    return a;
}

// Naive polynomial multiplication for verification
vector<ll> naiveMultiply(vector<ll>& a, vector<ll>& b) {
    int n = a.size() + b.size() - 1;
    vector<ll> c(n, 0);
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = 0; j < (int)b.size(); j++)
            c[i+j] = (c[i+j] + a[i] * b[j]) % NTT_MOD;
    return c;
}

// String representation of polynomial
string polyToStr(vector<ll>& p) {
    string s = "";
    for (int i = 0; i < (int)p.size(); i++) {
        if (p[i] == 0) continue;
        if (!s.empty()) s += " + ";
        s += to_string(p[i]);
        if (i > 0) s += "x^" + to_string(i);
    }
    return s.empty() ? "0" : s;
}

int main() {
    cout << "===== Basic Polynomial Multiplication =====\n";
    // (1 + 2x + 3x^2) * (1 + x) = 1 + 3x + 5x^2 + 3x^3
    vector<ll> p1 = {1, 2, 3};
    vector<ll> p2 = {1, 1};
    auto prod = polyMultiply(p1, p2);
    cout << "(" << polyToStr(p1) << ") * (" << polyToStr(p2) << ")\n";
    cout << "= "; for (ll v : prod) cout << v << " "; cout << "\n";
    // Expected: 1 3 5 3

    cout << "\n===== Larger Multiplication =====\n";
    // (1 + x + x^2 + x^3) * (1 + x + x^2 + x^3) = 1 + 2x + 3x^2 + 4x^3 + 3x^4 + 2x^5 + x^6
    vector<ll> q = {1, 1, 1, 1};
    auto prod2 = polyMultiply(q, q);
    cout << "Coefficients: ";
    for (ll v : prod2) cout << v << " "; cout << "\n";
    // Expected: 1 2 3 4 3 2 1

    cout << "\n===== NTT vs Naive Verification =====\n";
    vector<ll> a = {3, 1, 4, 1, 5, 9, 2, 6};
    vector<ll> b = {1, 0, 2, 7, 1, 8, 2, 8};
    auto nttResult = polyMultiply(a, b);
    auto naiveResult = naiveMultiply(a, b);
    bool match = (nttResult == naiveResult);
    cout << "NTT matches naive: " << (match ? "Yes" : "No") << "\n";

    cout << "\n===== Counting Problem: Coin Change Ways =====\n";
    // How many ways to make exactly k using coins {1, 2, 3}?
    // = coefficient of x^k in (1+x+x^2+...)^3 truncated
    // Or: multiply generating functions
    vector<ll> coin = {1, 1, 1, 1}; // coins 0,1,2,3
    auto ways = polyMultiply(polyMultiply(coin, coin), coin);
    cout << "Ways to make k using coins {0,1,2,3} three times:\n";
    for (int k = 0; k < min((int)ways.size(), 10); k++)
        cout << "  k=" << k << ": " << ways[k] << " ways\n";

    return 0;
}
