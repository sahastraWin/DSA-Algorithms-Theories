/*
=============================================================================
  SET / GET / CLEAR / TOGGLE — Basic Bit Operations
=============================================================================
  INTUITION:
  Every integer is a sequence of bits (binary digits).
  We use MASKS — integers with specific bits set — to operate on ONE bit.

  Position i corresponds to the value 2^i = (1 << i).

  GET   (read bit i):      (n >> i) & 1
    → Right-shift n by i, then AND with 1 to isolate that bit.
    → Returns 0 or 1.

  SET   (turn bit i ON):   n | (1 << i)
    → OR with a mask that has only bit i set.
    → Forces bit i to 1, leaves all others unchanged.

  CLEAR (turn bit i OFF):  n & ~(1 << i)
    → AND with a mask that has bit i = 0, all others = 1.
    → Forces bit i to 0, leaves all others unchanged.

  TOGGLE (flip bit i):     n ^ (1 << i)
    → XOR with mask: flips only bit i.

  Think: OR sets, AND+NOT clears, XOR toggles, shift selects position.

  TC: O(1) for all operations
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int getBit(int n, int i)    { return (n >> i) & 1; }
int setBit(int n, int i)    { return n | (1 << i); }
int clearBit(int n, int i)  { return n & ~(1 << i); }
int toggleBit(int n, int i) { return n ^ (1 << i); }

// Update bit i to value v (0 or 1)
int updateBit(int n, int i, int v) {
    return (n & ~(1 << i)) | (v << i); // clear first, then OR the new value
}

// Check if bit i is set
bool isBitSet(int n, int i) { return (n >> i) & 1; }

// Set a range of bits [lo, hi] (0-indexed, inclusive)
int setRange(int n, int lo, int hi) {
    int mask = ((1 << (hi - lo + 1)) - 1) << lo;
    return n | mask;
}

// Clear a range of bits [lo, hi]
int clearRange(int n, int lo, int hi) {
    int mask = ((1 << (hi - lo + 1)) - 1) << lo;
    return n & ~mask;
}

int main() {
    int n = 0b01010110; // 86
    cout << "n = " << n << " (binary: " << bitset<8>(n) << ")\n\n";

    cout << "===== GET BIT =====\n";
    for (int i = 0; i < 8; i++)
        cout << "getBit(n," << i << ") = " << getBit(n, i) << "\n";

    cout << "\n===== SET BIT =====\n";
    cout << "setBit(n,0) = " << bitset<8>(setBit(n, 0)) << " (bit 0 forced ON)\n";
    cout << "setBit(n,3) = " << bitset<8>(setBit(n, 3)) << " (bit 3 forced ON)\n";

    cout << "\n===== CLEAR BIT =====\n";
    cout << "clearBit(n,1) = " << bitset<8>(clearBit(n, 1)) << " (bit 1 forced OFF)\n";
    cout << "clearBit(n,4) = " << bitset<8>(clearBit(n, 4)) << " (bit 4 forced OFF)\n";

    cout << "\n===== TOGGLE BIT =====\n";
    cout << "toggleBit(n,2) = " << bitset<8>(toggleBit(n, 2)) << " (bit 2 flipped)\n";
    cout << "toggleBit(n,1) = " << bitset<8>(toggleBit(n, 1)) << " (bit 1 flipped)\n";

    cout << "\n===== UPDATE BIT =====\n";
    cout << "updateBit(n,0,1) = " << bitset<8>(updateBit(n, 0, 1)) << " (set bit 0 to 1)\n";
    cout << "updateBit(n,1,0) = " << bitset<8>(updateBit(n, 1, 0)) << " (set bit 1 to 0)\n";

    cout << "\n===== IS BIT SET =====\n";
    cout << "isBitSet(n,1) = " << isBitSet(n, 1) << " (bit 1 is set)\n";
    cout << "isBitSet(n,0) = " << isBitSet(n, 0) << " (bit 0 is not set)\n";

    cout << "\n===== SET RANGE [2,4] =====\n";
    cout << "setRange(0, 2, 4) = " << bitset<8>(setRange(0, 2, 4))
         << " (bits 2,3,4 ON)\n";

    cout << "\n===== CLEAR RANGE [1,4] =====\n";
    cout << "clearRange(n, 1, 4) = " << bitset<8>(clearRange(n, 1, 4))
         << " (bits 1..4 OFF)\n";

    return 0;
}
