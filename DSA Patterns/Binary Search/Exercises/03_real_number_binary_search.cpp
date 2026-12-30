/*
=============================================================================
  REAL NUMBER BINARY SEARCH (Floating Point BS)
=============================================================================
  INTUITION:
  We search over REAL NUMBERS (doubles/floats) instead of integers.
  Since we can't enumerate all real values, we run a FIXED number of iterations
  (e.g., 100 iterations) to get precision up to ~10^-30,
  OR we loop while (hi - lo > EPS) for a desired epsilon.

  Example: Find sqrt(x) = find y such that y*y == x.
    lo = 0, hi = x. At each step: mid = (lo + hi) / 2.
    If mid*mid < x  → answer is in [mid, hi], so lo = mid.
    If mid*mid >= x → answer is in [lo, mid], so hi = mid.

  Think: You're homing in on a real-valued answer like a laser pointer
  getting closer and closer each iteration.

  Common use cases:
    - Square root, cube root.
    - Minimizing/maximizing real-valued cost functions.
    - Finding x where f(x) = target for monotone f.

  TC: O(100) = O(1) fixed iterations (or O(log(range/eps)) iterations)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Find square root of x using binary search
double sqrtBS(double x)
{
    double lo = 0.0, hi = max(1.0, x);
    for (int i = 0; i < 100; i++)
    { // 100 iterations → precision ~10^-30
        double mid = (lo + hi) / 2.0;
        if (mid * mid < x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

// Find cube root of x using binary search
double cbrtBS(double x)
{
    double lo = (x < 0) ? x : 0.0;
    double hi = (x < 0) ? 0.0 : max(1.0, x);
    for (int i = 0; i < 100; i++)
    {
        double mid = (lo + hi) / 2.0;
        if (mid * mid * mid < x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

// Generic: find x in [lo, hi] such that f(x) >= target (monotone increasing f)
double realBSGeneric(double lo, double hi, double target,
                     function<double(double)> f)
{
    for (int i = 0; i < 100; i++)
    {
        double mid = (lo + hi) / 2.0;
        if (f(mid) < target)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

int main()
{
    cout << fixed << setprecision(9);

    cout << "===== Square Root =====\n";
    cout << "sqrt(2)    = " << sqrtBS(2.0) << "\n";  // 1.414213562
    cout << "sqrt(9)    = " << sqrtBS(9.0) << "\n";  // 3.000000000
    cout << "sqrt(0.25) = " << sqrtBS(0.25) << "\n"; // 0.500000000

    cout << "\n===== Cube Root =====\n";
    cout << "cbrt(8)    = " << cbrtBS(8.0) << "\n";  // 2.000000000
    cout << "cbrt(27)   = " << cbrtBS(27.0) << "\n"; // 3.000000000
    cout << "cbrt(-8)   = " << cbrtBS(-8.0) << "\n"; // -2.000000000

    cout << "\n===== Generic Real BS: find x where x^3 = 125 =====\n";
    auto cube = [](double x)
    { return x * x * x; };
    double ans = realBSGeneric(0.0, 10.0, 125.0, cube);
    cout << "x^3 = 125 → x = " << ans << "\n"; // 5.000000000

    return 0;
}
