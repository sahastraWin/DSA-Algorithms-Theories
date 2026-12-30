/*
=============================================================================
  FWHT — Fast Walsh-Hadamard Transform (XOR/AND/OR Convolution)
=============================================================================
  INTUITION:
  FWHT computes BITWISE CONVOLUTIONS efficiently.

  XOR convolution: C[k] = Σ A[i] * B[j]  where i XOR j = k
  AND convolution: C[k] = Σ A[i] * B[j]  where i AND j = k
  OR  convolution: C[k] = Σ A[i] * B[j]  where i OR  j = k

  Naively: O(n^2). FWHT: O(n log n) where n = 2^m.

  WALSH-HADAMARD TRANSFORM (XOR variant):
    Transform: Â[k] = Σ (-1)^(popcount(i & k)) * A[i]
    KEY: Â * B̂ pointwise = Ĉ (then inverse gives C).

  The butterfly (for XOR):
    [a, b] → [a+b, a-b]    (forward)
    [a+b, a-b] → [a, b]    then divide by n  (inverse)

  AND transform butterfly: [a, b] → [a+b, b]
  OR  transform butterfly: [a, b] → [a, a+b]

  Think: FWHT is to XOR/AND/OR convolutions what FFT is to polynomial
  multiplication. Transform → pointwise multiply → inverse = O(n log n).

  TC: O(n log n) where n = 2^m
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// XOR convolution (Walsh-Hadamard Transform)
void fwht_xor(vector<ll>& a, bool inverse) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; j++) {
                ll u = a[i + j], v = a[i + j + len];
                a[i + j]       = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
    if (inverse)
        for (ll& x : a) x /= n;
}

// AND convolution (subset sum zeta transform)
void fwht_and(vector<ll>& a, bool inverse) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; j++) {
                if (!inverse) a[i + j] += a[i + j + len];
                else          a[i + j] -= a[i + j + len];
            }
        }
    }
}

// OR convolution (superset sum zeta transform)
void fwht_or(vector<ll>& a, bool inverse) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; j++) {
                if (!inverse) a[i + j + len] += a[i + j];
                else          a[i + j + len] -= a[i + j];
            }
        }
    }
}

// XOR convolution: C[k] = Σ A[i]*B[j] where i^j == k
vector<ll> xorConvolution(vector<ll> a, vector<ll> b) {
    int n = a.size();
    fwht_xor(a, false); fwht_xor(b, false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    fwht_xor(a, true);
    return a;
}

// AND convolution: C[k] = Σ A[i]*B[j] where i&j == k
vector<ll> andConvolution(vector<ll> a, vector<ll> b) {
    int n = a.size();
    fwht_and(a, false); fwht_and(b, false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    fwht_and(a, true);
    return a;
}

// OR convolution: C[k] = Σ A[i]*B[j] where i|j == k
vector<ll> orConvolution(vector<ll> a, vector<ll> b) {
    int n = a.size();
    fwht_or(a, false); fwht_or(b, false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    fwht_or(a, true);
    return a;
}

// Brute-force verification
vector<ll> xorConvBrute(vector<ll>& a, vector<ll>& b) {
    int n = a.size();
    vector<ll> c(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            c[i ^ j] += a[i] * b[j];
    return c;
}

int main() {
    cout << "===== XOR Convolution =====\n";
    // A[0]=1, A[2]=1; B[1]=1, B[3]=1
    // XOR conv: C[1]=A[0]*B[1]+A[2]*B[3]=2, C[3]=A[0]*B[3]+A[2]*B[1]=2
    vector<ll> A = {1,0,1,0,0,0,0,0};
    vector<ll> B = {0,1,0,1,0,0,0,0};
    auto C = xorConvolution(A, B);
    auto Cbf = xorConvBrute(A, B);
    cout << "A: "; for (ll x : A) cout << x << " "; cout << "\n";
    cout << "B: "; for (ll x : B) cout << x << " "; cout << "\n";
    cout << "C: "; for (ll x : C) cout << x << " "; cout << "\n";
    cout << "Brute: "; for (ll x : Cbf) cout << x << " "; cout << "\n";
    cout << "Match: " << (C == Cbf ? "YES" : "NO") << "\n";

    cout << "\n===== AND Convolution =====\n";
    vector<ll> A2 = {1,1,1,1};
    vector<ll> B2 = {1,1,1,1};
    auto C2 = andConvolution(A2, B2);
    cout << "AND conv of {1,1,1,1} x {1,1,1,1}: ";
    for (ll x : C2) cout << x << " "; cout << "\n";
    // C[k] = number of pairs i,j where i&j = k, all A[i]=B[j]=1

    cout << "\n===== OR Convolution =====\n";
    auto C3 = orConvolution(A2, B2);
    cout << "OR conv of {1,1,1,1} x {1,1,1,1}: ";
    for (ll x : C3) cout << x << " "; cout << "\n";

    cout << "\n===== Application: Count Pairs (i,j) where i XOR j = k =====\n";
    vector<ll> freq = {3,1,4,1,5,9,2,6}; // frequency array of 3-bit values
    auto selfConv = xorConvolution(freq, freq);
    cout << "Number of pairs with XOR = 0: " << selfConv[0] << "\n"; // same elements
    cout << "Number of pairs with XOR = 7: " << selfConv[7] << "\n";

    return 0;
}
