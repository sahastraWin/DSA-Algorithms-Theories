/*
 * Bitsets - Compact Bit Arrays
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e7;
bitset<MAXN + 1> isComposite;

void sieve() {
    isComposite[0] = isComposite[1] = 1;
    for (int i = 2; i * i <= MAXN; i++) {
        if (!isComposite[i]) {
            for (int j = i * i; j <= MAXN; j += i)
                isComposite[j] = 1;
        }
    }
}
// Uses only MAXN/8 bytes instead of MAXN bytes — 8x memory reduction

int main() {
    sieve();
    assert(!isComposite[2] && isComposite[9] && !isComposite[9999991]);
    cout << "Bitsets: all checks passed\n";
    return 0;
}
