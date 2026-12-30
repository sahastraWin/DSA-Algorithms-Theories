/*
=============================================================================
  MATRIX EXPONENTIATION
=============================================================================
  INTUITION:
  Linear recurrences like Fibonacci: F(n) = F(n-1) + F(n-2)
  can be computed in O(log n) using matrix exponentiation.

  Express recurrence as matrix multiplication:
    [F(n+1)]   [1 1]^n   [F(1)]
    [F(n)  ] = [1 0]   * [F(0)]

  Then use fast matrix power: M^n in O(k^3 log n) where k = matrix size.

  Key idea: a^n = (a^(n/2))^2 if n is even → binary exponentiation on matrices.

  Works for ANY linear recurrence with constant coefficients.
  Also used for:
    - Counting paths in graphs of length exactly n: O(k^3 log n)
    - Computing polynomial sequences at large n

  Think: just like integer fast exponentiation (squaring), but the "number"
  is a matrix. Matrix multiplication represents one "step" of the recurrence.

  TC: O(k^3 log n) where k = matrix size
  SC: O(k^2)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<vector<ll>> Matrix;
const ll MOD = 1e9 + 7;

Matrix matMul(Matrix& A, Matrix& B, ll mod) {
    int n = A.size();
    Matrix C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) if (A[i][k])
            for (int j = 0; j < n; j++)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % mod;
    return C;
}

Matrix matPow(Matrix M, ll exp, ll mod) {
    int n = M.size();
    Matrix result(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1; // identity matrix
    while (exp > 0) {
        if (exp & 1) result = matMul(result, M, mod);
        M = matMul(M, M, mod);
        exp >>= 1;
    }
    return result;
}

// F(n) mod p — Fibonacci via matrix exponentiation
ll fibonacci(ll n, ll mod) {
    if (n <= 1) return n;
    Matrix M = {{1, 1}, {1, 0}};
    Matrix R = matPow(M, n - 1, mod);
    return R[0][0];
}

// Tribonacci: T(n) = T(n-1) + T(n-2) + T(n-3), T(0)=0, T(1)=0, T(2)=1
ll tribonacci(ll n, ll mod) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    // [T(n+1)] [1 1 1]   [T(n)  ]
    // [T(n)  ] [1 0 0] * [T(n-1)]
    // [T(n-1)] [0 1 0]   [T(n-2)]
    Matrix M = {{1,1,1},{1,0,0},{0,1,0}};
    Matrix R = matPow(M, n - 2, mod);
    return R[0][0]; // T(2) = 1 is the base
}

// Count paths of length exactly n in a graph (adjacency matrix)
Matrix countPaths(Matrix& adj, ll n, ll mod) {
    return matPow(adj, n, mod);
}

// Linear recurrence: a[n] = c[0]*a[n-1] + c[1]*a[n-2] + ... + c[k-1]*a[n-k]
// given initial values a[0..k-1]
ll linearRecurrence(vector<ll>& c, vector<ll>& a, ll n, ll mod) {
    int k = c.size();
    if (n < k) return a[n];
    // Build companion matrix
    Matrix M(k, vector<ll>(k, 0));
    for (int j = 0; j < k; j++) M[0][j] = c[j]; // first row = coefficients
    for (int i = 1; i < k; i++) M[i][i-1] = 1;  // shift rows
    Matrix R = matPow(M, n - k + 1, mod);
    // Multiply result with initial state vector [a[k-1], a[k-2], ..., a[0]]
    ll ans = 0;
    for (int j = 0; j < k; j++)
        ans = (ans + R[0][j] * a[k-1-j]) % mod;
    return ans;
}

int main() {
    cout << "===== Fibonacci via Matrix Exponentiation =====\n";
    for (int n : {0,1,2,5,10,20,50}) {
        cout << "F(" << n << ") = " << fibonacci(n, MOD) << "\n";
    }
    // 0 1 1 5 55 6765 12586269025%MOD

    cout << "\n===== Tribonacci =====\n";
    // 0 0 1 1 2 4 7 13 24 44
    cout << "Tribonacci 0..9: ";
    for (int n = 0; n <= 9; n++) cout << tribonacci(n, MOD) << " ";
    cout << "\n";

    cout << "\n===== Count Paths in Graph =====\n";
    // Graph: 3 nodes, edges: 0→1, 1→2, 2→0
    Matrix adj = {{0,1,0},{0,0,1},{1,0,0}};
    cout << "Adjacency matrix (3-cycle): 0→1→2→0\n";
    for (int n : {1, 2, 3, 6}) {
        Matrix paths = countPaths(adj, n, MOD);
        cout << "Paths of length " << n << " from 0 to 0: " << paths[0][0] << "\n";
        // Every 3 steps returns to 0 → 1 path for n=3, n=6; 0 for n=1,2
    }

    cout << "\n===== General Linear Recurrence =====\n";
    // a(n) = 2*a(n-1) + 3*a(n-2), a(0)=1, a(1)=2
    // Sequence: 1 2 7 20 61 ...
    vector<ll> c = {2, 3};
    vector<ll> a = {1, 2};
    cout << "a(n) = 2*a(n-1) + 3*a(n-2), a(0)=1, a(1)=2\n";
    cout << "First 6 terms: ";
    for (int n = 0; n <= 5; n++) cout << linearRecurrence(c, a, n, MOD) << " ";
    cout << "\n";
    cout << "a(100) mod 1e9+7 = " << linearRecurrence(c, a, 100, MOD) << "\n";

    return 0;
}
