/*
=============================================================================
  GOSPER'S HACK — Enumerate All k-bit Subsets in Order
=============================================================================
  INTUITION:
  Often we need ALL bitmasks with EXACTLY k bits set (all subsets of size k).

  GOSPER'S HACK generates the NEXT k-bit number from the current one:
    Given current mask with k bits set, compute the next larger integer
    with the same popcount.

  Formula:
    c    = mask & (-mask)           → lowest set bit
    r    = mask + c                 → "ripple" the lowest group of 1s leftward
    next = (((r ^ mask) >> 2) / c) | r

  Step-by-step:
    1. c = lowest set bit (marks where the "carry" happens)
    2. r = mask + c: the lowest run of 1s carries over one position left
    3. (r ^ mask): XOR gives us the bits that changed (the carry region)
    4. >> 2 and / c: count how many bits were in the carry region,
       place them back at the LSB positions

  Loop: start with (1<<k)-1 (smallest k-bit number = k ones at LSBs).
  Keep applying until mask ≥ (1<<n).

  Think: you have k marbles and n slots. Gosper's hack iterates through
  all C(n,k) ways to place k marbles, in lexicographic (ascending) order.

  TC: O(C(n,k)) — generates exactly C(n,k) masks
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int gosperNext(int mask) {
    int c   = mask & (-mask);           // lowest set bit
    int r   = mask + c;                 // ripple carry
    return (((r ^ mask) >> 2) / c) | r; // restore trailing bits
}

// Print all n-bit masks with exactly k bits set
void gosperHack(int n, int k) {
    if (k == 0) { cout << "  000000 (0)\n"; return; }
    int mask = (1 << k) - 1; // k ones at lowest positions
    int limit = 1 << n;
    int count = 0;
    while (mask < limit) {
        cout << "  " << bitset<6>(mask) << " (" << mask << ")\n";
        mask = gosperNext(mask);
        count++;
    }
    cout << "  Total: " << count << " masks\n";
}

// Collect all k-bit subsets into a vector
vector<int> getAllKBitMasks(int n, int k) {
    vector<int> result;
    if (k == 0) { result.push_back(0); return result; }
    int mask = (1 << k) - 1;
    int limit = 1 << n;
    while (mask < limit) {
        result.push_back(mask);
        mask = gosperNext(mask);
    }
    return result;
}

// Application: choose k elements from n, enumerate all combinations
void enumerateCombinations(vector<int>& elements, int k) {
    int n = elements.size();
    cout << "All C(" << n << "," << k << ")=" ;
    auto masks = getAllKBitMasks(n, k);
    cout << masks.size() << " combinations of " << k << " from {";
    for (int i = 0; i < n; i++) { if(i) cout << ","; cout << elements[i]; }
    cout << "}:\n";
    for (int mask : masks) {
        cout << "  {";
        bool first = true;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                if (!first) cout << ",";
                cout << elements[i]; first = false;
            }
        }
        cout << "}\n";
    }
}

// Verify: count equals C(n,k)
long long binomCoeff(int n, int k) {
    if (k > n) return 0;
    long long result = 1;
    for (int i = 0; i < k; i++) {
        result = result * (n - i) / (i + 1);
    }
    return result;
}

int main() {
    cout << "===== All 2-bit Subsets of 6 bits =====\n";
    gosperHack(6, 2);

    cout << "\n===== All 3-bit Subsets of 5 bits =====\n";
    gosperHack(5, 3);

    cout << "\n===== All 1-bit and 4-bit Subsets of 4 bits =====\n";
    cout << "k=1:\n"; gosperHack(4, 1);
    cout << "k=4:\n"; gosperHack(4, 4);

    cout << "\n===== Enumerate Combinations =====\n";
    vector<int> elems = {10, 20, 30, 40, 50};
    enumerateCombinations(elems, 3);

    cout << "\n===== Verify C(n,k) Count =====\n";
    for (int n = 3; n <= 6; n++) {
        for (int k = 0; k <= n; k++) {
            int count = (int)getAllKBitMasks(n, k).size();
            long long expected = binomCoeff(n, k);
            cout << "C(" << n << "," << k << ")=" << expected
                 << " generated=" << count
                 << (count == expected ? " ✓" : " ✗") << "\n";
        }
    }

    return 0;
}
