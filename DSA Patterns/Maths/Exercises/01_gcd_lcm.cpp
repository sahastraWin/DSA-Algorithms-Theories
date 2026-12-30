/*
=============================================================================
  EUCLIDEAN ALGORITHM — GCD & LCM
=============================================================================
  INTUITION:
  gcd(a, b) = gcd(b, a % b)    (Euclid's observation)

  Why does this work?
  If d divides both a and b, it also divides (a - b), (a - 2b), ..., (a % b).
  So gcd(a, b) = gcd(b, a % b).
  Base case: gcd(a, 0) = a, because everything divides 0.

  Example: gcd(48, 18)
    gcd(48, 18) → gcd(18, 12) → gcd(12, 6) → gcd(6, 0) = 6

  Think: the remainder keeps getting smaller each step.
  At most O(log(min(a,b))) steps by Fibonacci analysis.

  LCM(a, b) = a * b / gcd(a, b).
  Use ll to avoid overflow: (a / gcd) * b.

  TC: O(log(min(a, b)))
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll gcd(ll a, ll b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

ll lcm(ll a, ll b) {
    return (a / gcd(a, b)) * b; // divide first to prevent overflow
}

// GCD of an entire array
ll gcdArray(vector<ll>& arr) {
    ll result = arr[0];
    for (int i = 1; i < (int)arr.size(); i++)
        result = gcd(result, arr[i]);
    return result;
}

// LCM of an entire array (be careful of overflow for large arrays)
ll lcmArray(vector<ll>& arr) {
    ll result = arr[0];
    for (int i = 1; i < (int)arr.size(); i++)
        result = lcm(result, arr[i]);
    return result;
}

int main() {
    cout << "===== GCD =====\n";
    cout << "gcd(48, 18)   = " << gcd(48, 18)   << "\n"; // 6
    cout << "gcd(100, 75)  = " << gcd(100, 75)  << "\n"; // 25
    cout << "gcd(7, 13)    = " << gcd(7, 13)    << "\n"; // 1 (coprime)
    cout << "gcd(0, 5)     = " << gcd(0, 5)     << "\n"; // 5
    cout << "gcd(1000000000LL, 999999999LL) = "
         << gcd(1000000000LL, 999999999LL) << "\n"; // 1

    cout << "\n===== LCM =====\n";
    cout << "lcm(4, 6)    = " << lcm(4, 6)   << "\n"; // 12
    cout << "lcm(12, 18)  = " << lcm(12, 18) << "\n"; // 36
    cout << "lcm(7, 13)   = " << lcm(7, 13)  << "\n"; // 91

    cout << "\n===== GCD / LCM of Array =====\n";
    vector<ll> arr = {12, 18, 24, 36};
    cout << "Array: 12 18 24 36\n";
    cout << "GCD of array = " << gcdArray(arr) << "\n"; // 6
    cout << "LCM of array = " << lcmArray(arr) << "\n"; // 72

    cout << "\n===== Application: Reduce Fraction =====\n";
    ll num = 84, den = 60;
    ll g = gcd(num, den);
    cout << num << "/" << den << " = " << num/g << "/" << den/g << "\n"; // 7/5

    return 0;
}
