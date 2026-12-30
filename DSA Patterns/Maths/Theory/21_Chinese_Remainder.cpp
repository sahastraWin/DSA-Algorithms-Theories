/*
 * Key Theorems at a Glance
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long extGCD(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;  // gcd
    }
    long long x1, y1;
    long long g = extGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

long long modInverseExtGCD(long long a, long long mod) {
    long long x, y;
    long long g = extGCD(a, mod, x, y);
    if (g != 1) return -1;  // inverse doesn't exist
    return (x % mod + mod) % mod;
}
long long modInverse(long long a, long long m) { return modInverseExtGCD(a, m); }

// CRT for two congruences: x ≡ a1 (mod m1), x ≡ a2 (mod m2)
// gcd(m1, m2) must be 1
long long crt(long long a1, long long m1, long long a2, long long m2) {
    long long M = m1 * m2;
    long long inv_m1 = modInverse(m1, m2);
    long long inv_m2 = modInverse(m2, m1);
    long long x = (a1 * m2 % M * inv_m2 % M + a2 * m1 % M * inv_m1 % M) % M;
    return x;
}

int main() {
    assert(crt(2, 3, 3, 5) == 8);
    cout << "Key Theorems at a Glance: all checks passed\n";
    return 0;
}
