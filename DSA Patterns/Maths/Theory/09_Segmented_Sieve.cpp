/*
 * Segmented Sieve - For Large Ranges
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<long long> segmentedSieve(long long L, long long R) {
    int limit = (int)sqrt(R) + 1;
    vector<bool> basePrime(limit + 1, true);
    basePrime[0] = basePrime[1] = false;

    vector<int> primes;
    for (int i = 2; i <= limit; i++) {
        if (basePrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= limit; j += i)
                basePrime[j] = false;
        }
    }

    // Sieve the segment [L, R]
    int segSize = (int)(R - L + 1);
    vector<bool> isComposite(segSize, false);

    for (int p : primes) {
        long long start = max((long long)p * p, ((L + p - 1) / p) * p);
        for (long long j = start; j <= R; j += p)
            isComposite[j - L] = true;
    }

    vector<long long> result;
    for (long long i = L; i <= R; i++) {
        if (!isComposite[i - L] && i >= 2)
            result.push_back(i);
    }
    return result;
}

int main() {
    assert((segmentedSieve(10, 30) == vector<long long>{11, 13, 17, 19, 23, 29}));
    cout << "Segmented Sieve: all checks passed\n";
    return 0;
}
