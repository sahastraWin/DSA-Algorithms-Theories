/*
=============================================================================
  ITERATING SUBMASKS — Efficient Submask Enumeration
=============================================================================
  INTUITION:
  A SUBMASK of 'mask' is any mask formed by turning some (or all) bits of
  'mask' OFF. Every bit in a submask must also be in 'mask'.

  TOTAL SUBMASK COUNT: sum over all masks of 2^popcount(mask) = 3^n total.
  (Each bit is in 3 states for any (mask, submask) pair: 00, 10, 11.)

  NAIVE: iterate i from 0 to mask, check (i & mask) == i → O(2^n) per mask.

  EFFICIENT TRICK: submask = (submask - 1) & mask
    Decrementing submask flips bits from LSB upward.
    ANDing with mask keeps only bits that are in mask.
    This jumps DIRECTLY to the next smaller submask.

  Loop: for (int s = mask; s > 0; s = (s-1) & mask) { use s; }
  Add s = 0 (empty submask) separately at the end.

  Think: counting down, but after each decrement you "snap" to valid
  submask territory using AND with mask. Efficiently skips all gaps.

  Iterate submasks of ONE mask: TC: O(2^popcount(mask))
  Over ALL masks:               TC: O(3^n) total
  SC: O(1) per mask
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Print all submasks of a given mask
void iterateSubmasks(int mask) {
    cout << "Submasks of " << mask << " (" << bitset<8>(mask) << "): ";
    for (int s = mask; s > 0; s = (s - 1) & mask) {
        cout << s << " ";
    }
    cout << "0\n"; // empty submask s=0 is always included
}

// Collect all submasks of a mask into a vector
vector<int> getAllSubmasks(int mask) {
    vector<int> result;
    for (int s = mask; s > 0; s = (s - 1) & mask)
        result.push_back(s);
    result.push_back(0); // include empty submask
    return result;
}

// Count total submasks across all masks of n bits = 3^n
// (verified by enumeration)
long long countAllSubmasks(int n) {
    long long total = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        for (int s = mask; s > 0; s = (s - 1) & mask) total++;
        total++; // count s=0
    }
    return total;
}

// Sum Over Submasks: compute f[mask] = sum of g[submask] for all submasks
// Naive O(3^n) version
vector<int> sumOverSubmasksBrute(vector<int>& g, int n) {
    int total = 1 << n;
    vector<int> f(total, 0);
    for (int mask = 0; mask < total; mask++) {
        for (int s = mask; s > 0; s = (s - 1) & mask)
            f[mask] += g[s];
        f[mask] += g[0];
    }
    return f;
}

// Application: check if mask can be partitioned into two disjoint submasks A,B
// such that A | B = mask and A & B = 0
void enumeratePartitions(int mask) {
    cout << "Partitions of " << bitset<4>(mask) << ":\n";
    int count = 0;
    for (int A = mask; A > 0; A = (A - 1) & mask) {
        int B = mask ^ A; // complement of A within mask
        if (A <= B) { // avoid duplicates (A,B) and (B,A)
            cout << "  " << bitset<4>(A) << " | " << bitset<4>(B) << "\n";
            count++;
        }
    }
    cout << "  Total: " << count << " partitions\n";
}

int main() {
    cout << "===== Iterate Submasks =====\n";
    iterateSubmasks(0b0110);  // {1,2} → {1,2}, {2}, {1}, {}
    iterateSubmasks(0b1010);  // {1,3} → {1,3}, {3}, {1}, {}
    iterateSubmasks(0b1111);  // all 16 submasks of full 4-bit

    cout << "\n===== Count Submasks =====\n";
    for (int mask : {0b0110, 0b1111, 0b10110100}) {
        int count = 0;
        for (int s = mask; s > 0; s = (s-1) & mask) count++;
        count++; // include 0
        cout << bitset<8>(mask) << " has " << count << " submasks"
             << " (= 2^" << __builtin_popcount(mask) << ")\n";
    }

    cout << "\n===== Total Submasks Across All n-bit Masks =====\n";
    for (int n = 1; n <= 5; n++) {
        long long pow3 = 1;
        for (int i = 0; i < n; i++) pow3 *= 3;
        cout << "n=" << n << ": total submask pairs = " << countAllSubmasks(n)
             << " (= 3^" << n << " = " << pow3 << ")\n";
    }

    cout << "\n===== Sum Over Submasks Demo =====\n";
    int n = 3;
    vector<int> g(1<<n, 0);
    g[0b001]=1; g[0b010]=2; g[0b011]=3; g[0b100]=4; g[0b101]=5; g[0b110]=6; g[0b111]=7;
    auto f = sumOverSubmasksBrute(g, n);
    cout << "f[0b111] = sum of g over all submasks of 111 = " << f[0b111] << "\n"; // 28
    cout << "f[0b110] = sum over submasks of 110 = " << f[0b110] << "\n"; // g[110]+g[100]+g[010]+g[0] = 12

    cout << "\n===== Partition Enumeration =====\n";
    enumeratePartitions(0b0111); // {0,1,2}

    return 0;
}
