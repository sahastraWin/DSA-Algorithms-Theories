/*
 * Method 1 - Fermat's Little Theorem (When m is Prime)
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

long long modInverse(long long a, long long mod) {
    return fastPow(a, mod - 2, mod);  // only valid when mod is prime
}

int main() {
    const long long M = 1e9 + 7;
    assert(modInverse(3, M) * 3 % M == 1);
    cout << "Method 1: all checks passed\n";
    return 0;
}
