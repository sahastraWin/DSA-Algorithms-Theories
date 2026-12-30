/*
 * The Euclidean Algorithm
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;  // divide first to avoid overflow
}

int main() {
    assert(gcd(48, 18) == 6);
    assert(lcm(4, 6) == 12);
    cout << "The Euclidean Algorithm: all checks passed\n";
    return 0;
}
