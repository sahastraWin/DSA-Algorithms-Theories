/*
 * Ternary Search - When Binary Isn't Enough
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

double f(double x) { return -(x - 2) * (x - 2) + 3; }   // peak at x = 2

// Find maximum of a unimodal function f(x) on [lo, hi]
double ternarySearch(double lo, double hi) {
    for (int iter = 0; iter < 200; iter++) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;

        if (f(m1) < f(m2))
            lo = m1;
        else
            hi = m2;
    }

    return (lo + hi) / 2.0;  // approximate peak location
}

int main() {
    assert(fabs(ternarySearch(-10, 10) - 2) < 1e-6);
    cout << "Ternary Search: all checks passed\n";
    return 0;
}
