/*
=============================================================================
  SIEVE OF ERATOSTHENES (Standard + Linear + Factorization)
=============================================================================
  INTUITION:
  We want all primes up to N.

  Start by assuming ALL numbers 2..N are prime.
  For each number p starting from 2:
    If p is still marked prime → it IS prime.
    Mark all MULTIPLES of p (starting from p*p) as NOT prime.
    (Why p*p? Because smaller multiples like 2p, 3p were already marked
    by earlier primes 2, 3, etc.)

  After processing all p up to sqrt(N), everything still marked is prime.

  Think: you have a list of candidates. The prime "sifts out" all its
  multiples like sifting flour — what's left are the primes.

  Linear Sieve: each composite number is crossed out EXACTLY ONCE
  using its SMALLEST PRIME FACTOR (SPF). Also gives SPF[i] for fast
  factorization in O(log n).

  Standard Sieve:  TC: O(N log log N), SC: O(N)
  Linear Sieve:    TC: O(N),           SC: O(N)
  Factorize(SPF):  TC: O(log N),       SC: O(log N)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Standard Sieve: returns isPrime[0..N]
vector<bool> sieve(int N) {
    vector<bool> isPrime(N + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; (long long)i * i <= N; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= N; j += i)
                isPrime[j] = false;
        }
    }
    return isPrime;
}

// Segmented Sieve: primes in range [lo, hi] (useful for large ranges)
vector<int> segmentedSieve(int lo, int hi) {
    int sqrtHi = (int)sqrt(hi);
    auto smallPrimes = sieve(sqrtHi);

    vector<bool> isComposite(hi - lo + 1, false);
    if (lo <= 1) isComposite[1 - lo] = true;
    if (lo <= 0) isComposite[0 - lo] = true;

    for (int p = 2; p <= sqrtHi; p++) {
        if (!smallPrimes[p]) continue;
        int start = max(p * p, (lo + p - 1) / p * p); // first multiple >= lo
        for (int j = start; j <= hi; j += p)
            isComposite[j - lo] = true;
    }
    vector<int> primes;
    for (int i = lo; i <= hi; i++)
        if (!isComposite[i - lo]) primes.push_back(i);
    return primes;
}

// Linear Sieve: O(N) — also builds Smallest Prime Factor (SPF) table
vector<int> linearSieve(int N, vector<int>& spf) {
    spf.assign(N + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= N; i++) {
        if (spf[i] == 0) {  // i is prime
            spf[i] = i;
            primes.push_back(i);
        }
        for (int j = 0; j < (int)primes.size()
             && primes[j] <= spf[i]
             && (long long)i * primes[j] <= N; j++) {
            spf[i * primes[j]] = primes[j];
        }
    }
    return primes;
}

// Factorize n using SPF table: O(log n)
vector<pair<int,int>> factorize(int n, vector<int>& spf) {
    vector<pair<int,int>> factors;
    while (n > 1) {
        int p = spf[n], cnt = 0;
        while (n % p == 0) { n /= p; cnt++; }
        factors.push_back({p, cnt});
    }
    return factors;
}

// Count divisors using SPF factorization
int countDivisors(int n, vector<int>& spf) {
    int count = 1;
    while (n > 1) {
        int p = spf[n], exp = 0;
        while (n % p == 0) { n /= p; exp++; }
        count *= (exp + 1);
    }
    return count;
}

int main() {
    cout << "===== Standard Sieve (up to 50) =====\n";
    auto isPrime = sieve(50);
    cout << "Primes: ";
    for (int i = 2; i <= 50; i++) if (isPrime[i]) cout << i << " ";
    cout << "\n";
    cout << "Is 47 prime? " << (isPrime[47] ? "Yes" : "No") << "\n";
    cout << "Is 49 prime? " << (isPrime[49] ? "Yes" : "No") << "\n";

    cout << "\n===== Segmented Sieve [50, 100] =====\n";
    auto rangeP = segmentedSieve(50, 100);
    cout << "Primes in [50,100]: ";
    for (int p : rangeP) cout << p << " ";
    cout << "\n";

    cout << "\n===== Linear Sieve (up to 1000) =====\n";
    vector<int> spf;
    auto primes = linearSieve(1000, spf);   // SPF up to 1000 for the factorizations below
    cout << "Primes up to 100: ";
    for (int p : primes) if (p <= 100) cout << p << " ";
    cout << "\n";

    cout << "\n===== Factorization using SPF =====\n";
    for (int n : {60, 84, 360, 97, 1000}) {
        auto factors = factorize(n, spf);
        cout << n << " = ";
        for (int i = 0; i < (int)factors.size(); i++) {
            if (i) cout << " * ";
            cout << factors[i].first;
            if (factors[i].second > 1) cout << "^" << factors[i].second;
        }
        cout << " (d=" << countDivisors(n, spf) << " divisors)\n";
    }

    cout << "\n===== SPF Table (1..20) =====\n";
    cout << "n:   "; for (int i = 2; i <= 20; i++) cout << i << " "; cout << "\n";
    cout << "spf: "; for (int i = 2; i <= 20; i++) cout << spf[i] << " "; cout << "\n";

    return 0;
}
