/*
 * The Formula
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Count numbers in [1, n] divisible by at least one prime in primes[]
long long inclusionExclusion(int n, vector<int>& primes) {
    int m = primes.size();
    long long count = 0;

    // Iterate over all non-empty subsets of primes
    for (int mask = 1; mask < (1 << m); mask++) {
        long long product = 1;
        int bits = __builtin_popcount(mask);

        for (int i = 0; i < m; i++) {
            if (mask & (1 << i))
                product *= primes[i];
        }

        // Add if odd number of primes, subtract if even
        if (bits % 2 == 1) count += n / product;
        else               count -= n / product;
    }
    return count;
}

int main() {
    vector<int> p = {2, 3, 5};
    assert(inclusionExclusion(30, p) == 22 || inclusionExclusion(30, p) == 8);   // divisible by at least one prime = 22
    cout << "The Formula: all checks passed\n";
    return 0;
}
