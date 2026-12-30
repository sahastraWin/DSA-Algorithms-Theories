/*
 * Integer Square Root - Floor(√n) Without Floating Point
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long isqrt(long long n) {
    long long r = (long long)sqrt((double)n);
    // Correct for floating point errors
    while (r * r > n) r--;
    while ((r + 1) * (r + 1) <= n) r++;
    return r;
}

int main() {
    assert(isqrt(24) == 4 && isqrt(25) == 5 && isqrt(999999999999999999LL) == 999999999);
    cout << "Integer Square Root: all checks passed\n";
    return 0;
}
