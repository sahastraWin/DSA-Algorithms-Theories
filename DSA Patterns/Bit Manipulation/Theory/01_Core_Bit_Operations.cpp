/*
 * Fundamental Bit Operations - The Complete Toolkit
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// CHECK if bit k is set (0-indexed from right)
// ─────────────────────────────────────────────
bool isSet(int n, int k) {
    return (n >> k) & 1;
    // OR equivalently: (n & (1 << k)) != 0
}

// ─────────────────────────────────────────────
// SET bit k (turn ON)
// ─────────────────────────────────────────────
int setBit(int n, int k) {
    return n | (1 << k);
}

// ─────────────────────────────────────────────
// CLEAR bit k (turn OFF)
// ─────────────────────────────────────────────
int clearBit(int n, int k) {
    return n & ~(1 << k);
}

// ─────────────────────────────────────────────
// TOGGLE bit k (flip 0→1 or 1→0)
// ─────────────────────────────────────────────
int toggleBit(int n, int k) {
    return n ^ (1 << k);
}

// ─────────────────────────────────────────────
// GET value of bit k (returns 0 or 1)
// ─────────────────────────────────────────────
int getBit(int n, int k) {
    return (n >> k) & 1;
}

// ─────────────────────────────────────────────
// COUNT set bits (popcount / Hamming weight)
// ─────────────────────────────────────────────
// Method 1: Built-in (fastest)
int countBits(int n) {
    return __builtin_popcount(n);    // for int
    // __builtin_popcountll(n)       // for long long
}

// Method 2: Brian Kernighan's trick — O(number of set bits)
int countBitsBK(int n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // removes the lowest set bit
        count++;
    }
    return count;
}

// Method 3: Check each bit — O(32)
int countBitsNaive(int n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

// ─────────────────────────────────────────────
// GET the lowest set bit (isolate rightmost 1)
// ─────────────────────────────────────────────
int lowestSetBit(int n) {
    return n & (-n);
    // OR: n & (~n + 1)  — same thing since -n = ~n + 1
}
// Example: n = 12 = 1100
// -n = -12 = ...11110100 (two's complement)
// n & (-n) = 0100 = 4  (rightmost set bit)

// ─────────────────────────────────────────────
// CLEAR the lowest set bit
// ─────────────────────────────────────────────
int clearLowestSetBit(int n) {
    return n & (n - 1);
}
// Example: n = 12 = 1100
// n - 1 = 11 = 1011
// n & (n-1) = 1000 = 8  (removed the rightmost 1)
// KEY INSIGHT: n & (n-1) == 0 iff n is a power of 2!

// ─────────────────────────────────────────────
// CHECK if n is a power of 2
// ─────────────────────────────────────────────
bool isPowerOf2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}
// Powers of 2 have exactly one set bit
// n-1 flips all bits up to and including that bit
// AND gives 0 iff there was only one set bit

// ─────────────────────────────────────────────
// GET position of highest set bit (floor log2)
// ─────────────────────────────────────────────
int highestSetBit(int n) {
    return 31 - __builtin_clz(n);   // count leading zeros
    // __builtin_clzll(n) for long long (use 63 - ...)
}

// ─────────────────────────────────────────────
// SWAP two numbers without temp variable
// ─────────────────────────────────────────────
void swapXOR(int& a, int& b) {
    a ^= b;
    b ^= a;
    a ^= b;
}
// ⚠ DANGER: If a and b are the same variable (a == b by reference),
// this sets the value to 0! Use swap(a, b) in production.

int main() {
    assert(isSet(5, 2) && !isSet(5, 1));
    assert(setBit(5, 1) == 7 && clearBit(7, 1) == 5 && toggleBit(5, 0) == 4);
    assert(countBits(13) == 3 && countBitsBK(13) == 3 && countBitsNaive(13) == 3);
    assert(lowestSetBit(12) == 4 && clearLowestSetBit(12) == 8);
    assert(isPowerOf2(64) && !isPowerOf2(0) && !isPowerOf2(12));
    int x = 3, y = 9; swapXOR(x, y);
    assert(x == 9 && y == 3);
    cout << "highestSetBit(10) = " << highestSetBit(10) << "\n";
    cout << "Fundamental Bit Operations: all checks passed\n";
    return 0;
}
