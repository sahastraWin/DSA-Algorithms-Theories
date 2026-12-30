/*
=============================================================================
  CHECK POWER OF 2 — isPowerOf2 / floorPow2 / ceilPow2
=============================================================================
  INTUITION:
  Powers of 2 in binary have EXACTLY ONE bit set:
    1 = 0001,  2 = 0010,  4 = 0100,  8 = 1000

  TRICK: n & (n-1) clears the LOWEST SET BIT of n.
  Why? n-1 flips all bits from the lowest set bit downward:
    n   = ...1000...
    n-1 = ...0111...
    AND = ...0000... → all zeros if n was a power of 2.

  So: n is a power of 2  iff  n > 0  AND  n & (n-1) == 0.
  (n > 0 excludes 0, which would falsely satisfy the AND condition.)

  floorPow2(n): find largest power of 2 ≤ n.
    Smear all bits below the MSB to 1 using OR-shifts,
    then clear all but the highest bit.

  ceilPow2(n): find smallest power of 2 ≥ n.
    Decrement, smear, then add 1.

  TC: O(1)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

bool isPowerOf2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

// Largest power of 2 ≤ n
int floorPow2(int n) {
    if (n <= 0) return 0;
    n |= (n >> 1);
    n |= (n >> 2);
    n |= (n >> 4);
    n |= (n >> 8);
    n |= (n >> 16);
    return n - (n >> 1); // clear all but the highest bit
}

// Smallest power of 2 ≥ n
int ceilPow2(int n) {
    if (n <= 1) return 1;
    n--;
    n |= (n >> 1);
    n |= (n >> 2);
    n |= (n >> 4);
    n |= (n >> 8);
    n |= (n >> 16);
    return n + 1;
}

// Count how many powers of 2 are ≤ n
int countPow2UpTo(int n) {
    int count = 0;
    for (int p = 1; p <= n; p <<= 1) count++;
    return count;
}

// Check if n is a power of 4 (power of 2 AND in a "4-power" bit position)
bool isPowerOf4(int n) {
    return n > 0 && (n & (n-1)) == 0 && (n & 0x55555555) != 0;
    // 0x55555555 = bits 0,2,4,6... set — positions 0,2,4,... are powers of 4
}

int main() {
    cout << "===== isPowerOf2 =====\n";
    for (int x : {0, 1, 2, 3, 4, 5, 6, 7, 8, 15, 16, 1023, 1024}) {
        cout << x << " → isPowerOf2: " << (isPowerOf2(x) ? "YES" : "NO") << "\n";
    }

    cout << "\n===== floorPow2 =====\n";
    for (int x : {1, 2, 3, 5, 7, 8, 9, 15, 16, 17, 100, 1000}) {
        cout << "floorPow2(" << x << ") = " << floorPow2(x) << "\n";
    }

    cout << "\n===== ceilPow2 =====\n";
    for (int x : {1, 2, 3, 5, 7, 8, 9, 15, 16, 17, 100, 1000}) {
        cout << "ceilPow2(" << x << ") = " << ceilPow2(x) << "\n";
    }

    cout << "\n===== isPowerOf4 =====\n";
    for (int x : {1, 2, 4, 8, 16, 64, 256}) {
        cout << x << " → isPowerOf4: " << (isPowerOf4(x) ? "YES" : "NO") << "\n";
    }

    cout << "\n===== Practical Use: Round Up to Power of 2 =====\n";
    cout << "Buffer sizes rounded up to power of 2:\n";
    for (int size : {100, 500, 1000, 4096, 5000}) {
        cout << "  " << size << " → " << ceilPow2(size) << "\n";
    }

    return 0;
}
