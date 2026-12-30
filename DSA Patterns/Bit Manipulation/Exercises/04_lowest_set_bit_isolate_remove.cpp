/*
=============================================================================
  LOWEST SET BIT — Isolate / Remove / Iterate
=============================================================================
  INTUITION:
  The LOWEST SET BIT (LSB / rightmost 1-bit) is the key to many algorithms.

  ISOLATE lowest set bit: n & (-n)
    In two's complement: -n = ~n + 1.
    ~n flips all bits. Adding 1 causes a carry through trailing zeros
    and flips only the lowest set bit (and clears the carry above it).
    n & (-n) keeps only the bit that's 1 in BOTH = the lowest set bit.

  Example: n = 10110100
    ~n     = 01001011
    -n     = 01001100   (add 1: carry ripples through trailing zeros)
    n&(-n) = 00000100   ← lowest set bit isolated!

  REMOVE lowest set bit: n & (n-1)
    n-1 clears the lowest set bit and sets all bits below it.
    AND keeps only the bits ABOVE the lowest set bit.

  APPLICATIONS:
    - Fenwick Tree: n & (-n) gives the "responsibility range" of a node.
    - Iterate over all set bits of a mask one by one.
    - Gosper's Hack for enumerating k-bit masks.

  TC: O(1) for isolate/remove; O(set bits) to iterate
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int lowestSetBit(int n)    { return n & (-n); }
int removeLowestBit(int n) { return n & (n - 1); }
int lowestSetBitIndex(int n) { return __builtin_ctz(n); } // count trailing zeros

// Iterate over all set bits of n
void iterateSetBits(int n) {
    cout << "Set bits in " << n << " (" << bitset<8>(n) << "):\n";
    while (n) {
        int lsb = n & (-n);               // isolate lowest set bit
        int idx = __builtin_ctz(n);       // its 0-based index
        cout << "  bit[" << idx << "] = 1  (value = " << lsb << ")\n";
        n &= (n - 1);                     // remove lowest set bit
    }
}

// Collect all set bit positions into a vector
vector<int> getSetBitPositions(int n) {
    vector<int> positions;
    while (n) {
        positions.push_back(__builtin_ctz(n));
        n &= (n - 1);
    }
    return positions;
}

// Fenwick Tree (BIT) uses n & (-n) — show the responsibility ranges
void fenwickDemo(int n) {
    cout << "Fenwick Tree responsibility ranges for n=" << n << ":\n";
    for (int i = 1; i <= n; i++) {
        int responsibility = i & (-i); // number of elements this node covers
        cout << "  node[" << i << "]: covers " << responsibility << " elements\n";
    }
}

int main() {
    cout << "===== Isolate Lowest Set Bit =====\n";
    for (int x : {0b10110100, 0b11111000, 0b00000001, 0b10000000}) {
        cout << bitset<8>(x) << " → lowest bit: "
             << bitset<8>(lowestSetBit(x)) << "\n";
    }

    cout << "\n===== Remove Lowest Set Bit =====\n";
    int n = 0b10110100;
    cout << "Stripping set bits one by one from " << bitset<8>(n) << ":\n";
    while (n) {
        cout << "  " << bitset<8>(n);
        n = removeLowestBit(n);
        cout << " → " << bitset<8>(n) << "\n";
    }

    cout << "\n===== Lowest Set Bit Index =====\n";
    for (int x : {0b10110100, 1, 8, 16, 0b11111110}) {
        cout << bitset<8>(x) << " → index of lowest set bit: "
             << lowestSetBitIndex(x) << "\n";
    }

    cout << "\n===== Iterate All Set Bits =====\n";
    iterateSetBits(0b10110100);
    cout << "\n";
    iterateSetBits(0b11001010);

    cout << "\n===== Get All Set Bit Positions =====\n";
    int mask = 0b10110101;
    auto positions = getSetBitPositions(mask);
    cout << bitset<8>(mask) << " → set bit positions: ";
    for (int p : positions) cout << p << " "; cout << "\n";

    cout << "\n===== Fenwick Tree Application =====\n";
    fenwickDemo(8);

    return 0;
}
