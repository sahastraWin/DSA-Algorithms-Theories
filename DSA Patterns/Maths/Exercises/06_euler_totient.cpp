/*
=============================================================================
  EULER'S TOTIENT FUNCTION φ(n)
=============================================================================
  INTUITION:
  φ(n) = count of integers in [1, n] that are coprime to n (gcd = 1).

  Formula using prime factorization:
    φ(n) = n * ∏(1 - 1/p) for each distinct prime p dividing n
         = n * (p1-1)/p1 * (p2-1)/p2 * ...

  Properties:
    φ(p) = p - 1          (all 1..p-1 are coprime to prime p)
    φ(p^k) = p^k - p^(k-1)
    φ(mn) = φ(m)*φ(n)     if gcd(m,n) = 1  (multiplicative)

  Algorithm: trial division by prime factors up to sqrt(n).

  Euler's Theorem: if gcd(a, n) = 1 → a^φ(n) ≡ 1 (mod n)
    This generalizes Fermat's Little Theorem.

  Sieve version: compute φ(i) for ALL i ≤ N simultaneously.

  Think: "how many numbers below n share no common factor with n?"
  Start with n candidates, remove fraction 1/p for each prime p dividing n.

  Single φ(n): TC: O(sqrt(n)), SC: O(1)
  Sieve φ:     TC: O(N log log N), SC: O(N)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;

// Single totient: O(sqrt(n))
ll eulerTotient(ll n) {
    ll result = n;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            result -= result / i; // result *= (1 - 1/i)
        }
    }
    if (n > 1) result -= result / n; // n is a remaining prime factor
    return result;
}

// Sieve of totients for all 1..N: O(N log log N)
vector<ll> totientSieve(int N) {
    vector<ll> phi(N + 1);
    iota(phi.begin(), phi.end(), 0LL); // phi[i] = i initially
    for (int i = 2; i <= N; i++) {
        if (phi[i] == i) { // i is prime
            for (int j = i; j <= N; j += i)
                phi[j] -= phi[j] / i; // phi[j] *= (1 - 1/i)
        }
    }
    return phi;
}

ll power(ll base, ll exp, ll mod) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod; exp >>= 1;
    }
    return result;
}

int main() {
    cout << "===== Single Totient =====\n";
    for (int n : {1, 2, 6, 10, 12, 36, 100}) {
        cout << "φ(" << n << ") = " << eulerTotient(n) << "\n";
    }
    // φ(1)=1, φ(2)=1, φ(6)=2, φ(10)=4, φ(12)=4, φ(36)=12, φ(100)=40

    cout << "\n===== Totient Sieve [1..20] =====\n";
    auto phi = totientSieve(20);
    for (int i = 1; i <= 20; i++)
        cout << "φ(" << i << ") = " << phi[i] << "\n";

    cout << "\n===== Properties =====\n";
    // Sum of phi(d) for d|n equals n
    int n = 12;
    ll sum = 0;
    cout << "Sum of φ(d) for d | 12: ";
    for (int d = 1; d <= n; d++) {
        if (n % d == 0) {
            cout << "φ(" << d << ")=" << eulerTotient(d) << " ";
            sum += eulerTotient(d);
        }
    }
    cout << " = " << sum << " (should be " << n << ")\n";

    cout << "\n===== Euler's Theorem: a^φ(n) ≡ 1 (mod n) if gcd(a,n)=1 =====\n";
    ll a = 5, nn = 12;
    ll phi_n = eulerTotient(nn);
    cout << "a=" << a << ", n=" << nn << ", φ(n)=" << phi_n << "\n";
    cout << "5^" << phi_n << " mod 12 = " << power(a, phi_n, nn) << " (should be 1)\n";

    cout << "\n===== Application: Generalized Modular Inverse =====\n";
    // If gcd(a, n) = 1, then a^(-1) ≡ a^(φ(n)-1) (mod n) [not just for prime n]
    a = 7; nn = 15;
    ll inv = power(a, eulerTotient(nn) - 1, nn);
    cout << "inv(7) mod 15 = " << inv << "\n";
    cout << "Verify: 7 * " << inv << " mod 15 = " << 7*inv%15 << "\n";

    return 0;
}
