/*
=============================================================================
  BRANCHLESS OPERATIONS — XOR Swap, Abs, Min, Max, Sign, Negate
=============================================================================
  INTUITION:
  Classic programmer tricks using bits to avoid branches (if-statements).
  Branches can cause CPU pipeline stalls due to misprediction — expensive
  on unpredictable data (e.g., random arrays).

  XOR SWAP (swap without temporary variable):
    a ^= b;  // a = a ^ b
    b ^= a;  // b = (a^b) ^ b = a  ← b now has original a
    a ^= b;  // a = (a^b) ^ a = b  ← a now has original b
    WARNING: a and b must be DIFFERENT memory locations! (a ^= a = 0 if same)

  BRANCHLESS ABS:
    mask = x >> 31  → all 0s if x ≥ 0, all 1s (-1 in two's complement) if x < 0
    return (x + mask) ^ mask
    If x ≥ 0: (x+0)^0 = x unchanged
    If x < 0: (x-1)^(-1) = ~(x-1) = -x  (two's complement negation)

  BRANCHLESS MIN/MAX:
    min(a,b) = b ^ ((a^b) & -(a<b))
    (a<b) is 0 or 1; -(a<b) is 0 or -1 (all 1s). AND selects a^b or 0.

  BRANCHLESS SIGN: (x > 0) - (x < 0) → +1, 0, or -1

  Think: replacing branches with arithmetic avoids prediction failures.
  The CPU computes BOTH branches but the mask selects the right one.
  Great for tight loops over unpredictable data.

  TC: O(1) for all operations
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void xorSwap(int& a, int& b) {
    if (&a != &b) { // must be different memory locations!
        a ^= b;
        b ^= a;
        a ^= b;
    }
}

int branchlessAbs(int x) {
    int mask = x >> 31;           // 0 if x≥0, -1 (all 1s) if x<0
    return (x + mask) ^ mask;     // negate if x was negative
}

int branchlessMin(int a, int b) {
    return b ^ ((a ^ b) & -(a < b)); // a if a<b, else b
}

int branchlessMax(int a, int b) {
    return a ^ ((a ^ b) & -(a < b)); // a if a<b, else b
}

int branchlessSign(int x) {
    return (x > 0) - (x < 0); // +1, 0, or -1
}

// Check if two integers have opposite signs
bool oppositeSign(int a, int b) {
    return (a ^ b) < 0; // MSBs differ → opposite signs
}

// Conditional negation: negate x if flag is true
int condNegate(int x, bool flag) {
    int mask = -flag;          // 0 if false, -1 (all 1s) if true
    return (x ^ mask) - mask;  // either x, or -x
}

// Conditional select: return a if flag is true, else b
int condSelect(int a, int b, bool flag) {
    int mask = -flag; // all 1s if true, all 0s if false
    return (a & mask) | (b & ~mask);
}

// Round up to next multiple of power-of-2
int roundUpTo(int n, int powerOf2) {
    return (n + powerOf2 - 1) & ~(powerOf2 - 1);
}

// Check if n is divisible by power of 2 (branchless)
bool divisibleByPow2(int n, int powerOf2) {
    return (n & (powerOf2 - 1)) == 0;
}

// Mod by power of 2: n % (2^k) = n & (2^k - 1)
int modPow2(int n, int powerOf2) {
    return n & (powerOf2 - 1);
}

int main() {
    cout << "===== XOR Swap =====\n";
    int a = 15, b = 42;
    cout << "Before: a=" << a << " b=" << b << "\n";
    xorSwap(a, b);
    cout << "After:  a=" << a << " b=" << b << "\n"; // a=42, b=15
    // Self-swap guard test
    xorSwap(a, a);
    cout << "Self-swap(a,a): a=" << a << " (unchanged)\n";

    cout << "\n===== Branchless Abs =====\n";
    for (int x : {-7, -1, 0, 1, 7, -2147483647, INT_MIN+1}) {
        cout << "abs(" << x << ") = " << branchlessAbs(x)
             << "  (std::abs=" << abs(x) << ")\n";
    }

    cout << "\n===== Branchless Min/Max =====\n";
    for (auto [x,y] : vector<pair<int,int>>{{5,3},{-2,7},{0,0},{-5,-10}}) {
        cout << "min(" << x << "," << y << ")=" << branchlessMin(x,y)
             << "  max=" << branchlessMax(x,y) << "\n";
    }

    cout << "\n===== Branchless Sign =====\n";
    for (int x : {-100, -1, 0, 1, 100}) {
        cout << "sign(" << x << ") = " << branchlessSign(x) << "\n";
    }

    cout << "\n===== Opposite Sign =====\n";
    cout << "oppositeSign(3, -5)  = " << oppositeSign(3, -5)  << "\n"; // 1
    cout << "oppositeSign(-3, -5) = " << oppositeSign(-3, -5) << "\n"; // 0
    cout << "oppositeSign(3, 5)   = " << oppositeSign(3, 5)   << "\n"; // 0

    cout << "\n===== Conditional Negate =====\n";
    cout << "condNegate(7, true)  = " << condNegate(7, true)  << "\n"; // -7
    cout << "condNegate(7, false) = " << condNegate(7, false) << "\n"; // 7

    cout << "\n===== Round Up to Multiple of Power-of-2 =====\n";
    for (int n : {7, 13, 16, 17, 100}) {
        cout << "roundUpTo(" << n << ", 16) = " << roundUpTo(n, 16) << "\n";
    }

    cout << "\n===== Mod by Power of 2 =====\n";
    for (int n : {15, 16, 17, 100}) {
        cout << n << " % 16 = " << modPow2(n, 16)
             << "  (verify: " << n % 16 << ")\n";
    }

    return 0;
}
