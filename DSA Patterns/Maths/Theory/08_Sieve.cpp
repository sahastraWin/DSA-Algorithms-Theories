/*
 * Sieve of Eratosthenes - O(n log log n)
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<bool> sieve(int n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; (long long)i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                // Start from i*i — all smaller multiples already marked
                isPrime[j] = false;
            }
        }
    }
    return isPrime;
}

int main() {
    auto s = sieve(30);
    int c = 0;
    for (int i = 2; i <= 30; i++) c += s[i];
    assert(c == 10);
    cout << "Sieve of Eratosthenes: all checks passed\n";
    return 0;
}
