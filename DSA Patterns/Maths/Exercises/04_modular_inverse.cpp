/*
=============================================================================
  MODULAR INVERSE
=============================================================================
  INTUITION:
  In modular arithmetic, we can't directly divide.
  Instead, a^(-1) mod m is the number x such that: a * x ≡ 1 (mod m)

  Method 1 — Fermat's Little Theorem (m must be prime):
    If m is prime and gcd(a, m) = 1:
      a^(m-1) ≡ 1 (mod m)   [Fermat's Little Theorem]
      So a^(-1) ≡ a^(m-2) (mod m)
    Use fast modular exponentiation.

  Method 2 — Extended Euclidean (works for any m with gcd(a,m)=1):
    Solve a*x + m*y = 1, then x mod m is the inverse.

  Method 3 — Linear precomputation of inverses 1..N in O(N):
    inv[1] = 1
    inv[i] = -(m / i) * inv[m % i] mod m
    (derived from m = (m/i)*i + (m%i) → take mod m both sides)

  Think: modular inverse is the "reciprocal" in modular arithmetic.
  Needed for: dividing in modular expressions like C(n,r) mod p.

  Fermat:            TC: O(log m), SC: O(1)
  Extended GCD:      TC: O(log m), SC: O(log m)
  Linear precompute: TC: O(N),     SC: O(N)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

ll extGcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

// Method 1: Fermat's Little Theorem (mod must be prime)
ll modInverseFermat(ll a, ll mod) {
    return power(a, mod - 2, mod);
}

// Method 2: Extended GCD (works for any coprime mod)
ll modInverseExtGcd(ll a, ll mod) {
    ll x, y;
    ll g = extGcd(a, mod, x, y);
    if (g != 1) return -1; // inverse doesn't exist
    return (x % mod + mod) % mod;
}

// Method 3: Linear precomputation of inverses for 1..N
vector<ll> precomputeInverses(int N, ll mod) {
    vector<ll> inv(N + 1);
    inv[1] = 1;
    for (int i = 2; i <= N; i++)
        inv[i] = (mod - (mod / i) * inv[mod % i] % mod) % mod;
    return inv;
}

// Application: Compute n choose r mod p using precomputed factorials + inverses
struct Combinatorics {
    vector<ll> fact, inv_fact;
    ll mod;
    Combinatorics(int N, ll mod) : mod(mod), fact(N+1), inv_fact(N+1) {
        fact[0] = 1;
        for (int i = 1; i <= N; i++) fact[i] = fact[i-1] * i % mod;
        inv_fact[N] = power(fact[N], mod - 2, mod);
        for (int i = N-1; i >= 0; i--) inv_fact[i] = inv_fact[i+1] * (i+1) % mod;
    }
    ll C(int n, int r) {
        if (r < 0 || r > n) return 0;
        return fact[n] % mod * inv_fact[r] % mod * inv_fact[n-r] % mod;
    }
    ll P(int n, int r) { // permutations
        if (r < 0 || r > n) return 0;
        return fact[n] % mod * inv_fact[n-r] % mod;
    }
};

int main() {
    cout << "===== Method 1: Fermat's Little Theorem =====\n";
    cout << "inv(3) mod 1e9+7 = " << modInverseFermat(3, MOD) << "\n";
    cout << "Verify: 3 * inv(3) mod 1e9+7 = "
         << 3LL * modInverseFermat(3, MOD) % MOD << "\n"; // 1

    cout << "\n===== Method 2: Extended GCD =====\n";
    cout << "inv(3) mod 1e9+7 = " << modInverseExtGcd(3, MOD) << "\n";
    cout << "inv(7) mod 13    = " << modInverseExtGcd(7, 13) << "\n";
    cout << "Verify: 7 * " << modInverseExtGcd(7,13) << " mod 13 = "
         << 7 * modInverseExtGcd(7,13) % 13 << "\n"; // 1
    cout << "inv(4) mod 6     = " << modInverseExtGcd(4, 6)
         << " (gcd(4,6)=2, no inverse)\n"; // -1

    cout << "\n===== Method 3: Linear Precomputation =====\n";
    auto invs = precomputeInverses(10, MOD);
    cout << "inv[1..10]:\n";
    for (int i = 1; i <= 10; i++) {
        cout << "inv[" << i << "] = " << invs[i]
             << "  (verify: " << (ll)i * invs[i] % MOD << ")\n";
    }

    cout << "\n===== Application: Binomial Coefficients mod p =====\n";
    Combinatorics comb(20, MOD);
    cout << "C(10, 3) = " << comb.C(10, 3) << "\n";  // 120
    cout << "C(20, 7) = " << comb.C(20, 7) << "\n";  // 77520
    cout << "P(10, 3) = " << comb.P(10, 3) << "\n";  // 720

    return 0;
}
