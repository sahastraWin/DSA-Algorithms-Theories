/*
 * Prime Factorisation
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

map<int, int> primeFactors(int n) {
    map<int, int> factors;
    for (int i = 2; (long long)i * i <= n; i++) {
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    if (n > 1) factors[n]++;  // remaining prime factor > √n
    return factors;
}

vector<int> buildSPF(int n) {
    vector<int> spf(n + 1);
    iota(spf.begin(), spf.end(), 0);  // spf[i] = i initially

    for (int i = 2; (long long)i * i <= n; i++) {
        if (spf[i] == i) {  // i is prime
            for (int j = i * i; j <= n; j += i) {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }
    return spf;
}

map<int,int> factorize(int n, vector<int>& spf) {
    map<int,int> factors;
    while (n > 1) {
        factors[spf[n]]++;
        n /= spf[n];
    }
    return factors;
}

int main() {
    map<int,int> want = {{2, 3}, {3, 2}, {5, 1}};
    assert(primeFactors(360) == want);
    vector<int> spf = buildSPF(400);
    assert(factorize(360, spf) == want);
    cout << "Prime Factorisation: all checks passed\n";
    return 0;
}
