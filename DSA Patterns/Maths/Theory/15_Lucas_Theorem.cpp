/*
 * Lucas' Theorem - C(n, r) mod p for Large n
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long C(long long n, long long r, long long p) {   // small nCr by Pascal rows
    if (r < 0 || r > n) return 0;
    vector<long long> row(r + 1, 0);
    row[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = min<long long>(i, r); j >= 1; j--) row[j] = (row[j] + row[j - 1]) % p;
    return row[r];
}

long long lucasC(long long n, long long r, long long p) {
    if (r == 0) return 1;
    return (lucasC(n / p, r / p, p) * C(n % p, r % p, p)) % p;
    // C(n, r, p) is the small binomial mod p, computed with Pascal's triangle
}

int main() {
    assert(lucasC(10, 3, 7) == 120 % 7);
    assert(lucasC(1000, 500, 13) == 0);
    cout << "Lucas' Theorem: all checks passed\n";
    return 0;
}
