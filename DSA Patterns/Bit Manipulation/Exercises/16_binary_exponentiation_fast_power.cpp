/*
=============================================================================
  BINARY EXPONENTIATION — Fast Power in O(log b)
=============================================================================
  INTUITION:
  Compute a^b mod m in O(log b) instead of O(b).

  KEY INSIGHT: use the binary representation of b.
    If bit i of b is 1, multiply result by a^(2^i).
    Compute a^1, a^2, a^4, a^8, ... by squaring each time.

  Example: a^13 = a^(1101₂) = a^8 * a^4 * a^1  (bits 3,2,0 are set)

  ALGORITHM:
    result = 1
    While b > 0:
      If LSB of b is 1: result = result * a (mod m)
      a = a * a (mod m)   [square: a → a^2 → a^4 → ...]
      b >>= 1             [shift to next bit]

  Each bit of b processed exactly once → O(log b) multiplications.

  APPLICATIONS:
    - Modular inverse: a^(m-2) mod m  when m is prime (Fermat's theorem).
    - Matrix exponentiation: replace * with matrix multiply → O(k^3 log n).
    - Fast Fibonacci, linear recurrences.
    - Counting paths of length n in graphs.

  Think: instead of multiplying a by itself b times, "jump" through powers
  of 2. Each bit of b tells you which power-of-2 factor to include.

  Scalar binPow: TC: O(log b), SC: O(1)
  Matrix binPow: TC: O(k^3 log b) where k = matrix size, SC: O(k^2)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<ll>> Matrix;

// Modular exponentiation: a^b mod m
ll binPow(ll a, ll b, ll mod) {
    ll result = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) result = result * a % mod; // include if bit is set
        a = a * a % mod;                       // square
        b >>= 1;                               // next bit
    }
    return result;
}

// Without modulo (for small values to avoid overflow)
ll binPowNoMod(ll a, ll b) {
    ll result = 1;
    while (b > 0) {
        if (b & 1) result *= a;
        a *= a;
        b >>= 1;
    }
    return result;
}

// Matrix multiplication mod p
Matrix matMul(Matrix& A, Matrix& B, ll mod) {
    int n = A.size();
    Matrix C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) if (A[i][k])
            for (int j = 0; j < n; j++)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % mod;
    return C;
}

// Matrix exponentiation: M^exp mod p
Matrix matPow(Matrix M, ll exp, ll mod) {
    int n = M.size();
    Matrix result(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1; // identity
    while (exp > 0) {
        if (exp & 1) result = matMul(result, M, mod);
        M = matMul(M, M, mod);
        exp >>= 1;
    }
    return result;
}

// Fibonacci via matrix exponentiation
ll fibonacci(ll n, ll mod) {
    if (n <= 1) return n;
    Matrix M = {{1,1},{1,0}};
    return matPow(M, n-1, mod)[0][0];
}

// Modular inverse via Fermat's little theorem (mod must be prime)
ll modInverse(ll a, ll mod) {
    return binPow(a, mod - 2, mod);
}

int main() {
    ll MOD = 1e9 + 7;

    cout << "===== Basic Binary Exponentiation =====\n";
    cout << "2^10 mod 1e9+7 = "  << binPow(2, 10, MOD)  << "\n"; // 1024
    cout << "3^100 mod 1e9+7 = " << binPow(3, 100, MOD) << "\n";
    cout << "2^62  mod 1e9+7 = " << binPow(2, 62, MOD)  << "\n";

    cout << "\n===== Without Mod =====\n";
    cout << "2^10 = " << binPowNoMod(2, 10) << "\n"; // 1024
    cout << "3^5  = " << binPowNoMod(3, 5)  << "\n"; // 243
    cout << "5^0  = " << binPowNoMod(5, 0)  << "\n"; // 1

    cout << "\n===== Modular Inverse =====\n";
    for (ll a : {2, 3, 5, 7, 10}) {
        ll inv = modInverse(a, MOD);
        cout << "inv(" << a << ") = " << inv
             << "  (verify: " << a << " * inv = "
             << a * inv % MOD << ")\n";
    }

    cout << "\n===== Matrix Exponentiation — Fibonacci =====\n";
    // [F(n+1)] = [1 1]^n * [F(1)]
    // [F(n)  ]   [1 0]     [F(0)]
    cout << "Fibonacci numbers:\n";
    for (ll n : {0, 1, 5, 10, 20, 50, 100}) {
        cout << "F(" << n << ") = " << fibonacci(n, MOD) << "\n";
    }

    cout << "\n===== Count Graph Paths of Length n =====\n";
    // Triangle graph: 0→1, 1→2, 2→0
    Matrix adj = {{0,1,0},{0,0,1},{1,0,0}};
    cout << "Paths in 3-cycle (0→...→0):\n";
    for (int n : {1, 2, 3, 6, 9}) {
        Matrix P = matPow(adj, n, MOD);
        cout << "  Length " << n << ": " << P[0][0] << " path(s)\n";
        // Expect 1 path for multiples of 3, 0 otherwise
    }

    return 0;
}
