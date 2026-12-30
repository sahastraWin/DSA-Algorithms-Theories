/*
=============================================================================
  MÖBIUS FUNCTION AND MÖBIUS INVERSION
=============================================================================
  INTUITION:
  The Möbius function μ(n):
    μ(1) = 1
    μ(n) = 0              if n has any squared prime factor (p^2 | n)
    μ(n) = (-1)^k         if n = p1 * p2 * ... * pk (k distinct primes)

  Möbius Inversion Formula:
    If f(n) = Σ_{d|n} g(d)     (f is known sum over divisors)
    Then g(n) = Σ_{d|n} μ(n/d) * f(d)   (recover g)

  This is the "inverse" of the divisor sum transform.
  Like how division inverts multiplication — but for divisor sums.

  Applications:
    - Count coprime pairs in [1,n]: Σ_{d=1}^{n} μ(d) * floor(n/d)^2
    - Sum over coprime pairs (competitive programming staple)
    - Invert multiplicative functions

  Think: μ(n) is the "alternating sign" corrector for over-counting
  in divisor sums — exactly what inclusion-exclusion does multiplicatively.
  Every squarefree product of k primes gets weight (-1)^k.

  Sieve μ:          TC: O(N log log N), SC: O(N)
  Möbius Inversion: TC: O(N log N),     SC: O(N)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// Compute μ(n) for all 1..N using linear sieve
vector<int> mobiusSieve(int N) {
    vector<int> mu(N + 1, 0);
    vector<bool> isComposite(N + 1, false);
    vector<int> primes;
    mu[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!isComposite[i]) {
            primes.push_back(i);
            mu[i] = -1; // prime: one distinct prime factor
        }
        for (int j = 0; j < (int)primes.size() && (ll)i * primes[j] <= N; j++) {
            isComposite[i * primes[j]] = true;
            if (i % primes[j] == 0) {
                mu[i * primes[j]] = 0; // p^2 divides → 0
                break;
            } else {
                mu[i * primes[j]] = -mu[i]; // one more prime factor, flip sign
            }
        }
    }
    return mu;
}

// Single μ(n) via trial division: O(sqrt(n))
int mobiusSingle(int n) {
    int factors = 0;
    for (int p = 2; (ll)p * p <= n; p++) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0; // p^2 divides original n
            factors++;
        }
    }
    if (n > 1) factors++;
    return (factors % 2 == 0) ? 1 : -1;
}

// Möbius Inversion: given f[i] = Σ_{d|i} g[d], recover g
// g[n] = Σ_{d|n} μ(n/d) * f[d]
vector<ll> mobiusInversion(vector<ll>& f, int N) {
    auto mu = mobiusSieve(N);
    vector<ll> g(N + 1, 0);
    for (int i = 1; i <= N; i++)
        for (int j = i; j <= N; j += i)
            g[j] += (ll)mu[j / i] * f[i];
    return g;
}

// Mertens function M(n) = Σ_{k=1}^{n} μ(k) (prefix sum of μ)
vector<ll> mertensSieve(int N) {
    auto mu = mobiusSieve(N);
    vector<ll> M(N + 1, 0);
    for (int i = 1; i <= N; i++) M[i] = M[i-1] + mu[i];
    return M;
}

// Count coprime pairs (a,b) with 1 ≤ a,b ≤ n
// = Σ_{d=1}^{n} μ(d) * floor(n/d)^2
ll countCoprimePairs(int n) {
    auto mu = mobiusSieve(n);
    ll result = 0;
    for (int d = 1; d <= n; d++) {
        if (mu[d] == 0) continue;
        ll cnt = n / d;
        result += (ll)mu[d] * cnt * cnt;
    }
    return result;
}

// Sum of gcd(i, j) for 1 ≤ i, j ≤ n
// = Σ_{d=1}^{n} d * Σ_{d|i,d|j} 1 * μ... complex formula
// Simpler: Σ_{d=1}^{n} φ(d) * floor(n/d)^2 - 1  (using Euler's phi)
ll sumGCDPairs(int n, vector<ll>& phi) {
    ll result = 0;
    for (int d = 1; d <= n; d++) {
        ll cnt = n / d;
        result += phi[d] * cnt * cnt;
    }
    return 2 * result - 1; // subtract 1 to not double count (1,1) extra
}

int main() {
    cout << "===== Möbius Function =====\n";
    auto mu = mobiusSieve(30);
    cout << "μ(n) for n=1..30:\n";
    for (int i = 1; i <= 30; i++) {
        cout << "μ(" << i << ")=" << setw(2) << mu[i];
        if (i % 10 == 0) cout << "\n"; else cout << "  ";
    }

    cout << "\n===== Single μ via Trial Division =====\n";
    for (int n : {1, 6, 12, 30, 36, 210}) {
        cout << "μ(" << n << ") = " << mobiusSingle(n) << "\n";
    }

    cout << "\n===== Mertens Function M(n) = Σ μ(k) =====\n";
    auto M = mertensSieve(30);
    cout << "M(n) for n=1..30: ";
    for (int i = 1; i <= 30; i++) cout << M[i] << " ";
    cout << "\n";
    // Notice it fluctuates around 0 — Mertens conjecture (|M(n)| < sqrt(n)) was disproved

    cout << "\n===== Möbius Inversion Demo =====\n";
    // Let g[i] = 1 for all i. Then f[i] = Σ_{d|i} 1 = d(i) (divisor count)
    int N = 12;
    vector<ll> f(N + 1, 0);
    for (int i = 1; i <= N; i++)
        for (int j = i; j <= N; j += i)
            f[j]++;
    cout << "f[i] = d(i) (divisor count) for i=1..12: ";
    for (int i = 1; i <= N; i++) cout << f[i] << " "; cout << "\n";

    auto g = mobiusInversion(f, N);
    cout << "Recovered g[i] (should be all 1s) for i=1..12: ";
    for (int i = 1; i <= N; i++) cout << g[i] << " "; cout << "\n";

    cout << "\n===== Count Coprime Pairs =====\n";
    for (int n : {5, 10, 100}) {
        cout << "Coprime pairs (a,b) in [1," << n << "]^2: "
             << countCoprimePairs(n) << "\n";
    }
    // n=5: 2*(1+3+5+7+9)/2+1... verify with brute force
    cout << "Brute force check n=5: ";
    ll bf = 0;
    for (int a = 1; a <= 5; a++)
        for (int b = 1; b <= 5; b++)
            if (__gcd(a,b) == 1) bf++;
    cout << bf << "\n";

    return 0;
}
