/*
=============================================================================
  MILLER-RABIN PRIMALITY TEST
=============================================================================
  INTUITION:
  For large numbers (e.g., 10^18), trial division is too slow: O(sqrt(n)).
  Miller-Rabin tests primality PROBABILISTICALLY in O(k log^2 n).

  Foundation — Fermat's Little Theorem: if n is prime, a^(n-1) ≡ 1 (mod n).
  (The converse is false for Carmichael numbers, so we need more.)

  Miller-Rabin strengthening:
    Write n-1 = 2^s * d (factor out all 2s).
    For a witness a: compute x = a^d mod n.
    If x == 1 or x == n-1 → n passes this round (likely prime).
    Else: square x up to s times:
      If at any point x == n-1 → passes.
      If after all squarings x != n-1 → n is COMPOSITE.

  With specific witnesses {2,3,5,7,11,13,17,19,23,29,31,37}, this is
  DETERMINISTIC for all n < 3.3 * 10^24.

  Think: a prime must satisfy certain quadratic conditions. If a "witness"
  catches it violating these, it's definitely composite.

  TC: O(k log^2 n) where k = number of witnesses (12 fixed)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

ll mulmod(ll a, ll b, ll mod) {
    return (__int128)a * b % mod; // avoid overflow for large mod
}

ll power(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = mulmod(result, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

bool millerTest(ll n, ll a) {
    if (n % a == 0) return n == a;
    ll d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    ll x = power(a, d, n);
    if (x == 1 || x == n - 1) return true;
    for (int r = 0; r < s - 1; r++) {
        x = mulmod(x, x, n);
        if (x == n - 1) return true;
    }
    return false;
}

bool millerRabin(ll n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;
    // Deterministic for n < 3.3 * 10^24
    for (ll a : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL, 29LL, 31LL, 37LL}) {
        if (n == a) return true;
        if (!millerTest(n, a)) return false;
    }
    return true;
}

// Count primes in [lo, hi] using Miller-Rabin
int countPrimesInRange(ll lo, ll hi) {
    int cnt = 0;
    for (ll i = lo; i <= hi; i++)
        if (millerRabin(i)) cnt++;
    return cnt;
}

int main() {
    cout << "===== Small Numbers =====\n";
    for (ll n : initializer_list<ll>{0, 1, 2, 3, 4, 17, 100, 97, 561, 1000003LL}) {
        cout << n << " is " << (millerRabin(n) ? "prime" : "composite") << "\n";
    }
    // Note: 561 = 3*11*17 is a Carmichael number (fooled Fermat, not Miller-Rabin)

    cout << "\n===== Large Numbers =====\n";
    for (ll n : {
        1000000007LL,         // 10^9+7 (prime)
        998244353LL,          // NTT prime
        1000000008LL,         // composite
        (ll)9e18 + 7,         // large
        999999999999999877LL  // large prime
    }) {
        cout << n << " is " << (millerRabin(n) ? "prime" : "composite") << "\n";
    }

    cout << "\n===== Performance vs Trial Division =====\n";
    ll bigPrime = 999999999999999877LL;
    cout << "Testing " << bigPrime << ":\n";
    cout << "Miller-Rabin: " << (millerRabin(bigPrime) ? "prime" : "composite") << "\n";
    cout << "(Trial division for this would require ~31M iterations)\n";

    cout << "\n===== Mersenne Primes Check =====\n";
    // 2^p - 1 for small p
    for (int p : {2, 3, 5, 7, 11, 13}) {
        ll mp = (1LL << p) - 1;
        cout << "2^" << p << " - 1 = " << mp << ": "
             << (millerRabin(mp) ? "PRIME (Mersenne!)" : "composite") << "\n";
    }

    return 0;
}
