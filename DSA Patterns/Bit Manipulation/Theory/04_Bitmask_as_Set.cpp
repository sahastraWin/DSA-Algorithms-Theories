/*
 * Bitmask - Representing Sets
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

namespace bitset_ops {

// Universe: elements 0 to 4 (5 elements)

int empty = 0;           // {} — empty set
int full  = (1 << 5) - 1; // {0,1,2,3,4} — full set = 11111 = 31

// Add element i to set S
int add(int S, int i) { return S | (1 << i); }

// Remove element i from set S
int rem(int S, int i) { return S & ~(1 << i); }

// Check if element i is in set S
bool has(int S, int i) { return (S >> i) & 1; }

// Union of two sets
int unite(int A, int B) { return A | B; }

// Intersection of two sets
int intersect(int A, int B) { return A & B; }

// Difference A - B (elements in A but not B)
int diff(int A, int B) { return A & ~B; }

// Complement of A in universe U
int complement(int A, int U) { return A ^ U; }

// Size of set (number of elements)
int size(int S) { return __builtin_popcount(S); }

// Check if A is a subset of B
bool isSubset(int A, int B) { return (A & B) == A; }

}  // namespace bitset_ops

int main() {
    using namespace bitset_ops;
    int S = bitset_ops::add(bitset_ops::empty, 1);
    S = bitset_ops::add(S, 3);                       // {1, 3}
    assert(has(S, 3) && !has(S, 0) && bitset_ops::size(S) == 2);
    assert(unite(S, 1) == 11 && intersect(S, 2) == 2 && diff(S, 2) == 8);
    assert(complement(S, full) == 21 && isSubset(2, S) && rem(S, 1) == 8);
    int subsets = 0;
    for (int sub = S; sub > 0; sub = (sub - 1) & S) subsets++;
    assert(subsets == 3);                              // non-empty submasks of {1, 3}
    cout << "Bitmask: all checks passed\n";
    return 0;
}
