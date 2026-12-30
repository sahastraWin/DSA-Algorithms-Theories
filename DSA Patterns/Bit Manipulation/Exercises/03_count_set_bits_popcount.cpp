/*
=============================================================================
  COUNT SET BITS (Popcount / Brian Kernighan's / Parallel / DP)
=============================================================================
  INTUITION:
  Count the number of 1-bits in an integer.

  BRIAN KERNIGHAN'S TRICK:
    n & (n-1) removes the LOWEST SET BIT of n.
    Repeat until n = 0 → number of iterations = number of set bits.

  Why n & (n-1) removes lowest set bit:
    n   = ...XY10...0   (trailing zeros after lowest set bit)
    n-1 = ...XY01...1   (borrows flip the trailing zeros and the set bit)
    AND = ...XY00...0   ← lowest set bit and all below it become 0

  PARALLEL POPCOUNT (Hamming Weight): O(1) using bit magic.
  Groups bits into pairs, then quads, then bytes, then sums all bytes.

  DP for 0..n: dp[i] = dp[i/2] + (i & 1)
  Right shift removes LSB; add 1 if LSB was set.

  Brian Kernighan: TC: O(set bits count), SC: O(1)
  Parallel:        TC: O(1),             SC: O(1)
  DP for 0..n:     TC: O(n),             SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Brian Kernighan's algorithm
int countSetBits(int n) {
    int count = 0;
    while (n) {
        n &= (n - 1); // erase lowest set bit
        count++;
    }
    return count;
}

// Parallel bit counting (Hamming Weight) — O(1)
unsigned int popcount32(unsigned int n) {
    n = n - ((n >> 1) & 0x55555555u);                    // 2-bit sums
    n = (n & 0x33333333u) + ((n >> 2) & 0x33333333u);   // 4-bit sums
    n = (n + (n >> 4)) & 0x0F0F0F0Fu;                    // 8-bit sums
    return (n * 0x01010101u) >> 24;                       // sum all bytes
}

// DP: count set bits for all integers 0..n
vector<int> countBitsDP(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++)
        dp[i] = dp[i >> 1] + (i & 1); // dp[i] = dp[i/2] + LSB
    return dp;
}

// Lookup table approach: precompute for 8-bit chunks
int popcountLookup(unsigned int n) {
    static int table[256] = {-1}; // lazily initialized
    if (table[0] == -1) {
        table[0] = 0;
        for (int i = 1; i < 256; i++)
            table[i] = table[i >> 1] + (i & 1);
    }
    return table[n & 0xFF]
         + table[(n >> 8)  & 0xFF]
         + table[(n >> 16) & 0xFF]
         + table[(n >> 24) & 0xFF];
}

// Check if number has even/odd number of set bits (parity)
bool hasOddPopcount(int n) {
    n ^= (n >> 16);
    n ^= (n >> 8);
    n ^= (n >> 4);
    n ^= (n >> 2);
    n ^= (n >> 1);
    return n & 1;
}

int main() {
    cout << "===== Brian Kernighan =====\n";
    for (int x : {0, 1, 7, 255, 0b10110100, 0xDEAD}) {
        cout << "countSetBits(" << x << ") = " << countSetBits(x)
             << " [binary: " << bitset<16>(x) << "]\n";
    }

    cout << "\n===== Parallel Popcount32 =====\n";
    for (unsigned int x : {0u, 1u, 255u, 0xDEADu, 0xFFFFFFFFu}) {
        cout << "popcount32(" << x << ") = " << popcount32(x) << "\n";
    }

    cout << "\n===== DP for 0..16 =====\n";
    auto dp = countBitsDP(16);
    cout << "n:    "; for (int i = 0; i <= 16; i++) cout << setw(2) << i << " "; cout << "\n";
    cout << "bits: "; for (int b : dp) cout << setw(2) << b << " "; cout << "\n";

    cout << "\n===== Lookup Table =====\n";
    for (int x : {0xDEAD, 0xBEEF}) {
        cout << "popcountLookup(" << hex << x << dec << ") = "
             << popcountLookup(x) << "\n";
    }

    cout << "\n===== Parity (odd number of set bits?) =====\n";
    for (int x : {7, 8, 15, 6}) {
        cout << x << " (" << bitset<4>(x) << "): odd popcount = "
             << (hasOddPopcount(x) ? "YES" : "NO") << "\n";
    }

    cout << "\n===== vs __builtin_popcount =====\n";
    for (int x : {0, 255, 0b10110100, 1234567}) {
        cout << x << ": manual=" << countSetBits(x)
             << " builtin=" << __builtin_popcount(x) << "\n";
    }

    return 0;
}
