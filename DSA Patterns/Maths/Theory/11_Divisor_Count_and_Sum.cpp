/*
 * Number of Divisors and Sum of Divisors
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Count divisors of n — O(√n)
int countDivisors(int n) {
    int count = 0;
    for (int i = 1; (long long)i * i <= n; i++) {
        if (n % i == 0) {
            count += (i == n / i) ? 1 : 2;
        }
    }
    return count;
}

// Sum of divisors of n — O(√n)
long long sumDivisors(int n) {
    long long total = 0;
    for (int i = 1; (long long)i * i <= n; i++) {
        if (n % i == 0) {
            total += i;
            if (i != n / i) total += n / i;
        }
    }
    return total;
}

int main() {
    assert(countDivisors(12) == 6 && sumDivisors(12) == 28);
    cout << "Number of Divisors and Sum of Divisors: all checks passed\n";
    return 0;
}
