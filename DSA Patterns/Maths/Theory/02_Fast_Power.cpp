/*
 * Implementation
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

long long fastPowRec(long long base, long long exp, long long mod) {
    if (exp == 0) return 1;
    long long half = fastPowRec(base, exp / 2, mod);
    long long result = half * half % mod;
    if (exp % 2 == 1)
        result = result * base % mod;
    return result;
}

int main() {
    assert(fastPow(2, 10, 1000) == 24 && fastPowRec(2, 10, 1000) == 24);
    assert(fastPow(3, 0, 7) == 1 && fastPow(2, 1000000006, 1000000007) == 1);
    cout << "Implementation: all checks passed\n";
    return 0;
}
