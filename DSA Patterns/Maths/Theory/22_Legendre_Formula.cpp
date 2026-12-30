/*
 * Legendre's Formula - Largest Power of p in n!
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long legendreFormula(long long n, long long p) {
    long long count = 0;
    long long pk = p;
    while (pk <= n) {
        count += n / pk;
        pk *= p;
    }
    return count;
}

// Classic use: count trailing zeros in n! = min(v2(n!), v5(n!)) = v5(n!)
long long trailingZeros(long long n) {
    return legendreFormula(n, 5);
}

int main() {
    assert(legendreFormula(10, 2) == 8 && trailingZeros(25) == 6);
    cout << "Legendre's Formula: all checks passed\n";
    return 0;
}
