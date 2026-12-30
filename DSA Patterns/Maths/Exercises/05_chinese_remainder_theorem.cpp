/*
=============================================================================
  CHINESE REMAINDER THEOREM (CRT)
=============================================================================
  INTUITION:
  Given a system of congruences:
    x ≡ r1 (mod m1)
    x ≡ r2 (mod m2)
    ...
  where all m_i are pairwise coprime.
  CRT guarantees a unique solution x in [0, m1*m2*...*mk).

  Algorithm (combine two congruences at a time):
    We have x ≡ r1 (mod m1) and x ≡ r2 (mod m2).
    x = r1 + m1 * t  for some integer t.
    Substitute: r1 + m1*t ≡ r2 (mod m2)
    → m1*t ≡ (r2 - r1) (mod m2)
    → t ≡ (r2 - r1) * inv(m1, m2) (mod m2)
    → x = r1 + m1 * t

  The combined modulus becomes lcm(m1, m2).
  Repeat for each remaining congruence.

  Think: CRT stitches together "local" information from each modulus
  into one "global" solution.

  TC: O(log(min(m1, m2))) per pair — dominated by ExtGCD
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

ll extGcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

// Combine two congruences: x ≡ r1 (mod m1) and x ≡ r2 (mod m2)
// Returns {r, m} where x ≡ r (mod m), or {-1,-1} if no solution
pair<ll,ll> crt(ll r1, ll m1, ll r2, ll m2) {
    ll x, y;
    ll g = extGcd(m1, m2, x, y);
    if ((r2 - r1) % g != 0) return {-1, -1}; // no solution

    ll m2g = m2 / g;
    ll lcmVal = m1 / g * m2; // = lcm(m1, m2)

    // Use __int128 to avoid overflow in intermediate multiplication
    ll diff = ((r2 - r1) / g % m2g + m2g) % m2g;
    ll t = (lll)x % m2g * diff % m2g;
    t = (t + m2g) % m2g;
    ll r = r1 + m1 * t;
    r = ((r % lcmVal) + lcmVal) % lcmVal;
    return {r, lcmVal};
}

// Solve system of congruences: x ≡ rem[i] (mod mod[i])
pair<ll,ll> crtSystem(vector<ll>& rem, vector<ll>& mod) {
    ll r = rem[0], m = mod[0];
    for (int i = 1; i < (int)rem.size(); i++) {
        auto [nr, nm] = crt(r, m, rem[i], mod[i]);
        if (nr == -1) return {-1, -1}; // no solution
        r = nr; m = nm;
    }
    return {r, m};
}

int main() {
    cout << "===== Two Congruences =====\n";
    // x ≡ 2 (mod 3), x ≡ 3 (mod 5) → x ≡ 8 (mod 15)
    auto [r1, m1] = crt(2, 3, 3, 5);
    cout << "x ≡ 2 (mod 3), x ≡ 3 (mod 5)\n";
    cout << "Solution: x ≡ " << r1 << " (mod " << m1 << ")\n";
    cout << "Verify: " << r1 << " % 3 = " << r1%3 << ", "
         << r1 << " % 5 = " << r1%5 << "\n\n";

    // x ≡ 1 (mod 2), x ≡ 2 (mod 3) → x ≡ 5 (mod 6)
    auto [r2, m2] = crt(1, 2, 2, 3);
    cout << "x ≡ 1 (mod 2), x ≡ 2 (mod 3)\n";
    cout << "Solution: x ≡ " << r2 << " (mod " << m2 << ")\n\n";

    cout << "===== No Solution Case =====\n";
    // x ≡ 1 (mod 4), x ≡ 0 (mod 6) → no solution (2|gcd but diff is odd)
    auto [r3, m3] = crt(1, 4, 0, 6);
    cout << "x ≡ 1 (mod 4), x ≡ 0 (mod 6): ";
    if (r3 == -1) cout << "No solution\n\n";
    else cout << "x ≡ " << r3 << " (mod " << m3 << ")\n\n";

    cout << "===== System of Congruences =====\n";
    // x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7) → x ≡ 23 (mod 105)
    vector<ll> rem = {2, 3, 2};
    vector<ll> mod = {3, 5, 7};
    auto [rs, ms] = crtSystem(rem, mod);
    cout << "x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7)\n";
    cout << "Solution: x ≡ " << rs << " (mod " << ms << ")\n";
    cout << "Verify: " << rs << " % 3=" << rs%3
         << ", " << rs << " % 5=" << rs%5
         << ", " << rs << " % 7=" << rs%7 << "\n";

    return 0;
}
