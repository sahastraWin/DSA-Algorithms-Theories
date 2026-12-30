/*
 * Method 3 - Precompute All Inverses 1 to N in O(n)
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<long long> computeInverses(int n, long long mod) {
    vector<long long> inv(n + 1);
    inv[1] = 1;
    for (int i = 2; i <= n; i++) {
        // inv[i] = -(mod/i) * inv[mod%i] % mod
        inv[i] = (mod - (mod / i) * inv[mod % i] % mod) % mod;
    }
    return inv;
}

int main() {
    auto inv = computeInverses(10, 13);
    for (int i = 1; i <= 10; i++) assert(inv[i] * i % 13 == 1);
    cout << "Method 3: all checks passed\n";
    return 0;
}
