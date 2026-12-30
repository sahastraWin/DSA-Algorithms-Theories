/*
 * The n & (n-1) Trick - The Most Useful Bit Trick
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// 1. Count set bits in O(popcount) time
int countSetBits(int n) {
    int count = 0;
    while (n) { n &= (n - 1); count++; }
    return count;
}

// 2. Check if power of 2
bool isPow2(int n) { return n > 0 && !(n & (n - 1)); }

// 3. Check if n is a power of 4
// Powers of 4: 1, 4, 16, 64, 256 → only bit positions 0, 2, 4, 6...
// Mask 0x55555555 = 01010101...01 (bits at even positions)
bool isPow4(int n) {
    return n > 0 && !(n & (n - 1)) && (n & 0x55555555);
}



int main() {
    assert(countSetBits(255) == 8);
    assert(isPow2(16) && !isPow2(18));
    assert(isPow4(16) && !isPow4(8));
    cout << "The n & (n-1) Trick: all checks passed\n";
    return 0;
}
