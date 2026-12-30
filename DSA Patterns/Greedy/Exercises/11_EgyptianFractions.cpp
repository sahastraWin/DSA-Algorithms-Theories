/*
=============================================================================
        GREEDY PATTERN 11: EGYPTIAN FRACTIONS
=============================================================================
INTUITION:
  Represent fraction p/q as a sum of DISTINCT unit fractions:
    p/q = 1/a1 + 1/a2 + ... + 1/ak   where a1 < a2 < ... < ak.

  GREEDY CHOICE (Fibonacci-Sylvester algorithm):
    At each step, use the LARGEST unit fraction <= p/q.
    That is, 1/ceil(q/p).

  WHY GREEDY WORKS?
    After subtracting 1/ceil(q/p) from p/q, the numerator strictly decreases.
    So the algorithm always terminates.

  Example: 6/14 = 3/7
    3/7 -> 1/3 (ceil(7/3) = 3)
    3/7 - 1/3 = 2/21
    2/21 -> 1/11 (ceil(21/2) = 11)
    2/21 - 1/11 = 1/231
    Done: 3/7 = 1/3 + 1/11 + 1/231

  TC: O(log(max(p,q)) * log(q)) — terminates quickly in practice
  SC: O(number of terms)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<ll> egyptianFractions(ll p, ll q) {
    vector<ll> denominators;
    while (p != 0) {
        ll denom = (q + p - 1) / p; // ceil(q/p)
        denominators.push_back(denom);
        p = p * denom - q;           // new numerator
        q = q * denom;               // new denominator
        ll g = __gcd(p, q);
        if (g > 0) { p /= g; q /= g; }
    }
    return denominators;
}

int main() {
    // 6/14 = 3/7
    auto fracs = egyptianFractions(6, 14);
    cout << "6/14 = 3/7 = ";
    for (int i = 0; i < (int)fracs.size(); i++) {
        if (i) cout << " + ";
        cout << "1/" << fracs[i];
    }
    cout << "\n"; // Expected: 1/3 + 1/11 + 1/231

    auto fracs2 = egyptianFractions(2, 3);
    cout << "2/3 = ";
    for (int i = 0; i < (int)fracs2.size(); i++) {
        if (i) cout << " + ";
        cout << "1/" << fracs2[i];
    }
    cout << "\n"; // Expected: 1/2 + 1/6

    return 0;
}
