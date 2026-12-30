/*
 * What Is Euler's Totient?
 * Theory code from the "Maths" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int eulerTotient(int n) {
    int result = n;
    for (int i = 2; (long long)i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            result -= result / i;  // result *= (1 - 1/i)
        }
    }
    if (n > 1) result -= result / n;  // remaining prime factor
    return result;
}

vector<int> eulerSieve(int n) {
    vector<int> phi(n + 1);
    iota(phi.begin(), phi.end(), 0);  // phi[i] = i

    for (int i = 2; i <= n; i++) {
        if (phi[i] == i) {  // i is prime
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    return phi;
}

int main() {
    assert(eulerTotient(12) == 4 && eulerTotient(13) == 12);
    vector<int> phi = eulerSieve(20);
    assert(phi[12] == 4 && phi[20] == 8);
    cout << "What Is Euler's Totient?: all checks passed\n";
    return 0;
}
