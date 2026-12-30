/*
=============================================================================
  EXTENDED EUCLIDEAN ALGORITHM
=============================================================================
  INTUITION:
  Bezout's Identity: for any a, b there exist integers x, y such that:
    a*x + b*y = gcd(a, b)

  Extended Euclidean computes BOTH the gcd AND the coefficients x, y.

  Recursive derivation:
    We know: gcd(a, b) = gcd(b, a%b)
    Base case: gcd(a, 0) = a, x=1, y=0  (a*1 + 0*0 = a)
    Recursive: if b*x1 + (a%b)*y1 = gcd
      then a*y1 + b*(x1 - (a/b)*y1) = gcd
      so x = y1,  y = x1 - (a/b)*y1

  Used for:
    - Modular inverse (when gcd(a, m) = 1, the x is the inverse)
    - Solving linear Diophantine equations ax + by = c

  Think: we run normal Euclidean forward, then "back-substitute" to find x, y.

  TC: O(log(min(a, b)))
  SC: O(log(min(a, b))) — recursion stack
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll extGcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Solve ax + by = c
// Returns false if no integer solution exists
bool solveDiophantine(ll a, ll b, ll c, ll &x, ll &y) {
    ll g = extGcd(a, b, x, y);
    if (c % g != 0) return false; // no solution if c is not divisible by gcd
    x *= c / g;
    y *= c / g;
    return true;
}

// Modular inverse of a mod m using extended GCD
ll modInverse(ll a, ll m) {
    ll x, y;
    ll g = extGcd(a, m, x, y);
    if (g != 1) return -1; // inverse doesn't exist
    return (x % m + m) % m;
}

int main() {
    cout << "===== Extended GCD =====\n";
    ll x, y, g;

    g = extGcd(35, 15, x, y);
    cout << "extGcd(35, 15): gcd=" << g << ", x=" << x << ", y=" << y << "\n";
    cout << "Verify: 35*" << x << " + 15*" << y << " = " << 35*x + 15*y << "\n";

    g = extGcd(48, 18, x, y);
    cout << "\nextGcd(48, 18): gcd=" << g << ", x=" << x << ", y=" << y << "\n";
    cout << "Verify: 48*" << x << " + 18*" << y << " = " << 48*x + 18*y << "\n";

    g = extGcd(7, 13, x, y);
    cout << "\nextGcd(7, 13): gcd=" << g << ", x=" << x << ", y=" << y << "\n";
    cout << "Verify: 7*" << x << " + 13*" << y << " = " << 7*x + 13*y << "\n";

    cout << "\n===== Linear Diophantine Equation ax + by = c =====\n";
    // 6x + 10y = 14 → gcd(6,10)=2, 14%2=0 → has solution
    ll sx, sy;
    bool ok = solveDiophantine(6, 10, 14, sx, sy);
    cout << "6x + 10y = 14: ";
    if (ok) cout << "x=" << sx << ", y=" << sy
                 << " (verify: " << 6*sx + 10*sy << ")\n";
    else cout << "No solution\n";

    // 6x + 10y = 15 → gcd(6,10)=2, 15%2=1 → no solution
    ok = solveDiophantine(6, 10, 15, sx, sy);
    cout << "6x + 10y = 15: " << (ok ? "Has solution" : "No solution") << "\n";

    cout << "\n===== Modular Inverse via Extended GCD =====\n";
    ll inv = modInverse(3, 1000000007LL);
    cout << "inv(3) mod 1e9+7 = " << inv << "\n";
    cout << "Verify: 3 * " << inv << " mod 1e9+7 = " << 3LL * inv % 1000000007LL << "\n";

    inv = modInverse(7, 13);
    cout << "\ninv(7) mod 13 = " << inv << "\n";
    cout << "Verify: 7 * " << inv << " mod 13 = " << 7*inv % 13 << "\n";

    // No inverse case
    cout << "\ninv(4) mod 6 = " << modInverse(4, 6) << " (gcd(4,6)=2, no inverse)\n";

    return 0;
}
