/*
=============================================================================
  CATALAN NUMBERS
=============================================================================
  INTUITION:
  Catalan number C_n counts many combinatorial structures:
    - Valid sequences of n pairs of matching parentheses
    - Number of full binary trees with n+1 leaves
    - Number of ways to triangulate a convex polygon with n+2 sides
    - Number of monotonic paths from (0,0) to (n,n) not crossing y=x
    - Number of stack-sortable permutations of [1..n]

  Formula:
    C_n = C(2n, n) / (n+1) = (2n)! / ((n+1)! * n!)
    Recurrence: C_0 = 1, C_n = Σ_{i=0}^{n-1} C_i * C_{n-1-i}

  Modular version: use precomputed factorials + modular inverses.

  Think: each Catalan number counts valid "ballot sequences" — sequences
  where at every prefix, one type (open) is >= the other (close).

  catalan(n):    TC: O(n), SC: O(n)
  catalanTable:  TC: O(n^2), SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll base, ll exp, ll mod) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod; exp >>= 1;
    }
    return result;
}

// Single Catalan number C_n mod p
ll catalan(int n, ll mod) {
    vector<ll> fact(2 * n + 2, 1), inv_fact(2 * n + 2, 1);
    for (int i = 1; i <= 2 * n + 1; i++)
        fact[i] = fact[i - 1] * i % mod;
    inv_fact[2 * n + 1] = power(fact[2 * n + 1], mod - 2, mod);
    for (int i = 2 * n; i >= 0; i--)
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % mod;
    // C(2n, n) / (n+1) mod p
    ll binom = fact[2*n] % mod * inv_fact[n] % mod * inv_fact[n] % mod;
    return binom % mod * power(n + 1, mod - 2, mod) % mod;
}

// Table of Catalan numbers C_0..C_N (exact, no mod)
vector<ll> catalanTable(int N) {
    vector<ll> C(N + 1, 0);
    C[0] = 1;
    for (int i = 1; i <= N; i++)
        for (int j = 0; j < i; j++)
            C[i] += C[j] * C[i - 1 - j];
    return C;
}

// Count valid parenthesizations of n pairs
ll countParentheses(int n) { return catalanTable(n)[n]; }

// Count BSTs with n nodes (each structure = one Catalan number)
ll countBST(int n) { return catalanTable(n)[n]; }

// Count ways to triangulate a convex polygon with n+2 vertices = C_n
ll countTriangulations(int vertices) { return catalan(vertices - 2, MOD); }

// Count mountain ranges: paths from (0,0) to (2n,0) with steps +1 or -1,
// never going below 0 = C_n
ll countMountainRanges(int n) { return catalan(n, MOD); }

int main() {
    cout << "===== Catalan Numbers (via Recurrence) =====\n";
    auto cats = catalanTable(12);
    cout << "C_0 to C_12:\n";
    for (int i = 0; i <= 12; i++)
        cout << "C_" << i << " = " << cats[i] << "\n";
    // 1 1 2 5 14 42 132 429 1430 4862 16796 58786 208012

    cout << "\n===== Single Catalan mod 1e9+7 =====\n";
    for (int n : {10, 20, 50, 100}) {
        cout << "C_" << n << " mod 1e9+7 = " << catalan(n, MOD) << "\n";
    }

    cout << "\n===== Applications =====\n";
    cout << "Valid parenthesizations for n=4 pairs: " << cats[4] << "\n"; // 14
    cout << "Number of BSTs with 5 nodes: " << cats[5] << "\n"; // 42
    cout << "Triangulations of hexagon (6 vertices): "
         << countTriangulations(6) << "\n"; // C_4 = 14

    cout << "\n===== Verify: List all valid parens for n=3 =====\n";
    // C_3 = 5: ((())), (()()), (())(), ()(()), ()()()
    cout << "5 valid sequences for 3 pairs:\n";
    cout << "  ((())), (()()), (())(), ()(()), ()()()\n";

    return 0;
}
