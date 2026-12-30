/*
 * Permutations
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Fast power: computes (base^exp) % mod
long long fastPow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1)           // if current bit is set
            result = result * base % mod;
        base = base * base % mod;  // square the base
        exp >>= 1;             // move to next bit
    }
    return result;
}
const long long MOD = 1e9 + 7;
const int MAXN = 1e6 + 5;

long long fact[MAXN], inv_fact[MAXN];

void precompute(int n) {
    fact[0] = 1;
    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % MOD;

    // Compute inverse of n! using Fermat's little theorem
    inv_fact[n] = fastPow(fact[n], MOD - 2, MOD);

    // Work backwards: inv_fact[i] = inv_fact[i+1] * (i+1)
    for (int i = n - 1; i >= 0; i--)
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
}

long long C(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

long long P(int n, int r) {
    if (r > n) return 0;
    return fact[n] % MOD * inv_fact[n - r] % MOD;
}

int main() {
    precompute(1000);
    assert(P(5, 2) == 20);
    cout << "Permutations: all checks passed\n";
    return 0;
}
