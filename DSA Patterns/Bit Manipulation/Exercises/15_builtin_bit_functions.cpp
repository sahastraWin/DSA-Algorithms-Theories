/*
=============================================================================
  BUILT-IN BIT FUNCTIONS — GCC/Clang Hardware Intrinsics
=============================================================================
  INTUITION:
  Modern CPUs have dedicated hardware instructions for common bit operations.
  GCC/Clang expose these as built-in functions that compile to SINGLE instructions.

  __builtin_popcount(n)   — count of set bits (population count / Hamming weight)
  __builtin_clz(n)        — count of LEADING zeros (from most significant bit)
  __builtin_ctz(n)        — count of TRAILING zeros (from least significant bit)
  __builtin_parity(n)     — 1 if odd number of set bits, 0 if even
  __builtin_ffs(n)        — find first set bit (1-indexed from LSB), 0 if n=0

  64-bit versions: __builtin_popcountll, __builtin_clzll, __builtin_ctzll

  DERIVED COMPUTATIONS:
    floor(log2(n)) = 31 - __builtin_clz(n)     (position of highest set bit)
    Highest set bit value = 1 << (31 - clz(n))
    Lowest set bit index  = __builtin_ctz(n)
    n is power of 2       = (n > 0) && !__builtin_popcount(n & (n-1))

  Think: the CPU does these in a single clock cycle using dedicated circuits.
  Always use built-ins in competitive programming — faster and cleaner.

  TC: O(1) — single CPU instruction for each
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

// Useful wrappers and derived computations
int popcount(int n)         { return __builtin_popcount(n); }
int popcountll(ll n)        { return __builtin_popcountll(n); }
int leadingZeros(int n)     { return __builtin_clz(n); }  // undefined for n=0!
int trailingZeros(int n)    { return __builtin_ctz(n); }  // undefined for n=0!
int parity(int n)           { return __builtin_parity(n); }
int firstSetBit(int n)      { return __builtin_ffs(n); }  // 1-indexed, 0 if n=0

int floorLog2(int n)        { return 31 - __builtin_clz(n); }
int highestSetBitPos(int n)  { return 31 - __builtin_clz(n); }
int highestSetBitVal(int n)  { return 1 << (31 - __builtin_clz(n)); }
int lowestSetBitPos(int n)   { return __builtin_ctz(n); }

bool isPowerOf2Fast(int n)   { return n > 0 && __builtin_popcount(n) == 1; }

void demonstrateBuiltins(int n) {
    cout << "\nn = " << n << "  (binary: " << bitset<8>(n) << ")\n";
    cout << "  popcount   = " << __builtin_popcount(n)   << "  (set bits)\n";
    if (n != 0) {
        cout << "  clz        = " << __builtin_clz(n)       << "  (leading zeros)\n";
        cout << "  ctz        = " << __builtin_ctz(n)       << "  (trailing zeros)\n";
        cout << "  floor log2 = " << floorLog2(n)           << "\n";
        cout << "  highest bit= " << highestSetBitVal(n)    << "\n";
    }
    cout << "  parity     = " << __builtin_parity(n)     << "  (odd set bits? 1=yes)\n";
    cout << "  ffs (1-idx)= " << __builtin_ffs(n)        << "  (0 means no set bit)\n";
}

int main() {
    cout << "===== Demonstrate Built-ins =====\n";
    for (int n : {1, 6, 0b10110100, 255, 0}) {
        demonstrateBuiltins(n);
    }

    cout << "\n===== popcount variants =====\n";
    ull bigNum = 0xDEADBEEFCAFEBABEULL;
    cout << "popcountll(0xDEADBEEFCAFEBABE) = "
         << __builtin_popcountll(bigNum) << "\n";

    cout << "\n===== log2 via clz =====\n";
    for (int n : {1, 2, 3, 4, 7, 8, 100, 1000, 1024}) {
        cout << "floor(log2(" << setw(4) << n << ")) = " << floorLog2(n) << "\n";
    }

    cout << "\n===== Trailing zeros (ctz) applications =====\n";
    cout << "n & (-n) vs ctz:\n";
    for (int n : {12, 24, 100, 128}) {
        cout << "  n=" << n << ": lowest bit index = " << trailingZeros(n)
             << " (n&-n = " << (n & -n) << ")\n";
    }

    cout << "\n===== Parity =====\n";
    for (int n : {7, 8, 15, 6, 255}) {
        cout << n << " (" << bitset<8>(n) << "): parity="
             << parity(n) << " (popcount=" << popcount(n) << ")\n";
    }

    cout << "\n===== isPowerOf2 via popcount =====\n";
    for (int n : {1, 2, 3, 4, 6, 8, 16, 15, 1024}) {
        cout << n << " → " << (isPowerOf2Fast(n) ? "power of 2" : "not power of 2") << "\n";
    }

    return 0;
}
