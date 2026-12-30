/*
 * Bit Tricks for Arithmetic
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isOdd(int n)  { return n & 1; }
bool isEven(int n) { return !(n & 1); }

// ─────────────────────────────────────────────
// ABSOLUTE VALUE without branching
// ─────────────────────────────────────────────
int absVal(int n) {
    int mask = n >> 31;  // -1 if negative, 0 if positive (arithmetic shift)
    return (n ^ mask) - mask;
    // if n >= 0: mask = 0,  (n ^ 0) - 0 = n
    // if n < 0:  mask = -1, (n ^ -1) - (-1) = (~n) + 1 = -n
}

// ─────────────────────────────────────────────
// MINIMUM and MAXIMUM without branching
// ─────────────────────────────────────────────
int bitwiseMin(int a, int b) {
    return b ^ ((a ^ b) & -(a < b));
}
int bitwiseMax(int a, int b) {
    return a ^ ((a ^ b) & -(a < b));
}
// Note: These are clever but harder to read. In practice, use std::min/max.

// ─────────────────────────────────────────────
// ROUND UP to next power of 2
// ─────────────────────────────────────────────
int nextPow2(int n) {
    if (n <= 0) return 1;
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}
// Fills all bits below the highest set bit with 1s, then adds 1
// 5 (101) → 4 (100) → fill → 7 (111) → +1 → 8 (1000) ✅

// ─────────────────────────────────────────────
// SIGN of a number
// ─────────────────────────────────────────────
int sign(int n) {
    return (n > 0) - (n < 0);  // 1, 0, or -1
    // Bit trick: 1 | (n >> 31) — but this gives 1 for positive, -1 for negative, 1 for zero
}

int main() {
    assert(isOdd(7) && isEven(8));
    assert(absVal(-9) == 9 && bitwiseMin(3, -5) == -5 && bitwiseMax(3, -5) == 3);
    assert(nextPow2(17) == 32 && nextPow2(16) == 16);
    assert(sign(-4) == -1 && sign(0) == 0 && sign(8) == 1);
    cout << "Bit Tricks for Arithmetic: all checks passed\n";
    return 0;
}
