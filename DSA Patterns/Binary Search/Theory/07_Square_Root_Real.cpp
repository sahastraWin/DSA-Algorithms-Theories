/*
 * Binary Search on Floating Point Answers
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Find square root of x with precision 1e-6
double sqrtBS(double x) {
    double lo = 0, hi = max(1.0, x);

    for (int iter = 0; iter < 100; iter++) {  // 100 iterations gives ~10^-30 precision
        double mid = (lo + hi) / 2.0;

        if (mid * mid < x)
            lo = mid;
        else
            hi = mid;
    }

    return lo;
}

int main() {
    assert(fabs(sqrtBS(2) - sqrt(2.0)) < 1e-6);
    assert(fabs(sqrtBS(0.25) - 0.5) < 1e-6);   // x < 1 needs hi = max(1, x)
    cout << "Binary Search on Floating Point Answers: all checks passed\n";
    return 0;
}
