/*
 * Primality Test - Trial Division
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    assert(isPrime(2) && isPrime(97) && !isPrime(1) && !isPrime(91));
    cout << "Primality Test: all checks passed\n";
    return 0;
}
