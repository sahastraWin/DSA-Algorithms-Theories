/*
 * Why 10^9 + 7?
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

long long add(long long a, long long b) {
    return (a + b) % MOD;
}

long long mul(long long a, long long b) {
    return (a % MOD) * (b % MOD) % MOD;
}

long long sub(long long a, long long b) {
    return ((a - b) % MOD + MOD) % MOD;
}

int main() {
    assert(add(MOD - 1, 5) == 4);
    assert(sub(3, 5) == MOD - 2);
    assert(mul(MOD - 1, MOD - 1) == 1);
    cout << "Why 10^9 + 7?: all checks passed\n";
    return 0;
}
