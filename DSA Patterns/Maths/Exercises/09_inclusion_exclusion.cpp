/*
=============================================================================
  INCLUSION-EXCLUSION PRINCIPLE
=============================================================================
  INTUITION:
  |A ∪ B ∪ C| = |A| + |B| + |C| - |A∩B| - |A∩C| - |B∩C| + |A∩B∩C|

  General formula (n sets):
    |A1 ∪ ... ∪ An| = Σ|Ai| - Σ|Ai∩Aj| + Σ|Ai∩Aj∩Ak| - ...
    = alternating sum over all 2^n - 1 non-empty subsets

  Implementation: iterate over all bitmasks 1..(2^n - 1).
    For each mask, count the sign (+1 or -1 based on popcount parity)
    and compute the intersection size.

  Classic application: count numbers in [1, N] divisible by at LEAST one
  of the given primes. For each subset of primes, those divisible by their
  product contribute with alternating signs.

  Think: add individual sets, but we double-counted intersections,
  so subtract them, but now triple-counted triple intersections,
  so add them back...

  TC: O(2^n * n)  where n = number of sets/divisors
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// Count numbers in [1, N] divisible by at least one number in 'divisors'
ll inclusionExclusion(ll N, vector<int>& divisors) {
    int n = divisors.size();
    ll result = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        ll prod = 1;
        int bits = __builtin_popcount(mask);
        bool overflow = false;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                prod *= divisors[i];
                if (prod > N) { overflow = true; break; }
            }
        }
        if (!overflow) {
            if (bits % 2 == 1) result += N / prod;
            else               result -= N / prod;
        }
    }
    return result;
}

// Count numbers in [1, N] NOT divisible by any of the divisors (coprime count)
ll countCoprime(ll N, vector<int>& divisors) {
    return N - inclusionExclusion(N, divisors);
}

// Derangements D(n): permutations with no fixed point
// D(n) = n! * Σ_{k=0}^{n} (-1)^k / k!
// Using inclusion-exclusion: subtract all perms with at least one fixed point
ll derangements(int n) {
    ll fact = 1;
    for (int i = 1; i <= n; i++) fact *= i;
    ll result = 0;
    ll sign = 1;
    ll k_fact = 1;
    ll comb = 1;
    for (int k = 0; k <= n; k++) {
        // subtract C(n,k) * (n-k)! perms that fix exactly k positions
        result += sign * comb * (fact / k_fact / comb); // = C(n,k) * (n-k)!
        // Simpler: D(n) = n! * sum(-1^k / k!)
        if (k > 0) { sign *= -1; k_fact *= k; comb = comb * (n - k + 1) / k; }
        else { sign = -1; k_fact = 1; comb = n; }
    }
    // Use the simple formula instead
    result = 0;
    ll sub = 1;
    sign = 1;
    for (int k = 0; k <= n; k++) {
        result += sign * fact / sub;
        sign *= -1;
        sub *= (k + 1);
    }
    return result;
}

// Count integers in [1,N] coprime to N using Euler's phi formula
ll countCoprimeToN(ll N) {
    ll result = N;
    ll temp = N;
    for (ll p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            while (temp % p == 0) temp /= p;
            result -= result / p;
        }
    }
    if (temp > 1) result -= result / temp;
    return result;
}

int main() {
    cout << "===== Count Divisible by at Least One =====\n";
    vector<int> d1 = {2, 3, 5};
    cout << "Count in [1, 30] divisible by 2, 3, or 5: "
         << inclusionExclusion(30, d1) << "\n"; // 22

    vector<int> d2 = {2, 3};
    cout << "Count in [1, 100] divisible by 2 or 3: "
         << inclusionExclusion(100, d2) << "\n"; // 67

    cout << "\n===== Count Not Divisible (Coprime to divisors) =====\n";
    cout << "Count in [1, 30] coprime to {2,3,5}: "
         << countCoprime(30, d1) << "\n"; // 8

    cout << "\n===== Derangements D(n) =====\n";
    cout << "D(1)=0, D(2)=1, D(3)=2, D(4)=9, D(5)=44\n";
    for (int i = 1; i <= 8; i++)
        cout << "D(" << i << ") = " << derangements(i) << "\n";

    cout << "\n===== Count Coprime to N =====\n";
    for (int n : {6, 10, 12, 36, 100}) {
        cout << "φ(" << n << ") = " << countCoprimeToN(n) << "\n";
    }

    cout << "\n===== LCM ≤ N Problem =====\n";
    // Count numbers in [1,60] divisible by at least one of: 4, 6, 10
    vector<int> d3 = {4, 6, 10};
    cout << "Count in [1,60] divisible by 4, 6, or 10: "
         << inclusionExclusion(60, d3) << "\n";

    return 0;
}
