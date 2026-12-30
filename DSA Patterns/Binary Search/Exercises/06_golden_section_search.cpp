/*
=============================================================================
  GOLDEN SECTION SEARCH
=============================================================================
  INTUITION:
  A more efficient version of ternary search for REAL-VALUED unimodal functions.

  Instead of dividing into thirds (2 function evaluations per step, removes 1/3),
  golden section search removes ~38.2% of the interval per step using only
  ONE new function evaluation (reusing the other from the previous step).

  The golden ratio φ = (√5 - 1) / 2 ≈ 0.618.
  Place points at:
    m1 = hi - φ * (hi - lo)
    m2 = lo + φ * (hi - lo)

  If f(m1) < f(m2) → lo = m1 (m2 becomes new m1, only compute new m2)
  If f(m1) > f(m2) → hi = m2 (m1 becomes new m2, only compute new m1)

  This reuse of one evaluation per step makes it faster than ternary search
  in practice (fewer total function evaluations).

  Think: like ternary search but "smarter" about where to place probe points
  so you can recycle one probe from the previous iteration.

  TC: O(log_{1/phi}(range/eps)) — converges ~1.618x faster per eval than ternary
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Find x in [lo, hi] that MAXIMIZES f(x) — unimodal function
double goldenSectionSearchMax(double lo, double hi, function<double(double)> f) {
    const double phi = (sqrt(5.0) - 1.0) / 2.0; // ≈ 0.618
    double m1 = hi - phi * (hi - lo);
    double m2 = lo + phi * (hi - lo);
    double f1 = f(m1), f2 = f(m2);
    for (int i = 0; i < 200; i++) {
        if (f1 < f2) {
            lo = m1;
            m1 = m2; f1 = f2;
            m2 = lo + phi * (hi - lo);
            f2 = f(m2);
        } else {
            hi = m2;
            m2 = m1; f2 = f1;
            m1 = hi - phi * (hi - lo);
            f1 = f(m1);
        }
    }
    return (lo + hi) / 2.0;
}

// Find x in [lo, hi] that MINIMIZES f(x) — unimodal function
double goldenSectionSearchMin(double lo, double hi, function<double(double)> f) {
    // Minimize f = maximize -f
    return goldenSectionSearchMax(lo, hi, [&](double x) { return -f(x); });
}

int main() {
    cout << fixed << setprecision(9);

    cout << "===== Golden Section Search (Maximization) =====\n";
    // f(x) = -(x-4)^2 + 25, peak at x=4
    auto g = [](double x) { return -(x - 4) * (x - 4) + 25; };
    double peak = goldenSectionSearchMax(0.0, 10.0, g);
    cout << "Peak of -(x-4)^2+25: x = " << peak << ", f(x) = " << g(peak) << "\n";
    // Expected: x ≈ 4.0, f(x) ≈ 25.0

    // f(x) = sin(x) on [0, pi], peak at x = pi/2
    auto sinf = [](double x) { return sin(x); };
    double sinPeak = goldenSectionSearchMax(0.0, acos(-1.0), sinf);
    cout << "Peak of sin(x) on [0,pi]: x = " << sinPeak << "\n";
    // Expected: x ≈ 1.570796327 (pi/2)

    cout << "\n===== Golden Section Search (Minimization) =====\n";
    // f(x) = (x-3)^2 + 1, valley at x=3
    auto valley = [](double x) { return (x - 3) * (x - 3) + 1; };
    double minX = goldenSectionSearchMin(0.0, 10.0, valley);
    cout << "Valley of (x-3)^2+1: x = " << minX << ", f(x) = " << valley(minX) << "\n";
    // Expected: x ≈ 3.0, f(x) ≈ 1.0

    return 0;
}
