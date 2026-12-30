/*
 * Method 2 - Extended Euclidean Algorithm (General)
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

int main() {
    long long x, y;
    assert(extGCD(35, 15, x, y) == 5 && 35 * x + 15 * y == 5);
    assert(modInverseExtGCD(3, 11) == 4);
    cout << "Method 2: all checks passed\n";
    return 0;
}
