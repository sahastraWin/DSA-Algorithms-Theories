/*
=============================================================================
  SUBSET REPRESENTATION (Bitmask as Set)
=============================================================================
  INTUITION:
  A BITMASK of n bits naturally represents subsets of an n-element set.
  Bit i = 1 → element i is IN the subset.
  Bit i = 0 → element i is NOT in the subset.

  For a set of n elements, there are 2^n possible bitmasks = 2^n subsets.

  KEY OPERATIONS:
    Add element i:     mask | (1 << i)
    Remove element i:  mask & ~(1 << i)
    Check element i:   (mask >> i) & 1    (or mask & (1<<i))
    Complement:        (~mask) & ((1<<n)-1)  [flip all within n bits]
    Union   (A∪B):     A | B
    Intersection(A∩B): A & B
    Difference (A-B):  A & ~B
    Is A ⊆ B?:         (A & B) == A

  Think: your n elements are like n labeled boxes. A bitmask is a checklist
  — each box is ticked (1) or unticked (0). All 2^n checklists = all 2^n subsets.

  Used in: DP on subsets, state encoding, Hamiltonian path, scheduling.

  All subset operations: TC: O(1) per op
  Enumerate all subsets: TC: O(2^n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

bool contains(int mask, int i)   { return (mask >> i) & 1; }
int  addElem(int mask, int i)    { return mask | (1 << i); }
int  removeElem(int mask, int i) { return mask & ~(1 << i); }
int  unionSet(int a, int b)      { return a | b; }
int  intersect(int a, int b)     { return a & b; }
int  setDiff(int a, int b)       { return a & ~b; }       // a - b
bool isSubset(int a, int b)      { return (a & b) == a; } // is a ⊆ b?
int  complement(int mask, int n) { return (~mask) & ((1 << n) - 1); }

// Size of the set (number of elements = number of set bits)
int setSize(int mask) { return __builtin_popcount(mask); }

// Print a subset given element names
void printSubset(int mask, vector<string>& elements) {
    cout << "{";
    bool first = true;
    for (int i = 0; i < (int)elements.size(); i++) {
        if (contains(mask, i)) {
            if (!first) cout << ", ";
            cout << elements[i];
            first = false;
        }
    }
    cout << "}";
}

// Print all 2^n subsets of {0,1,...,n-1}
void printAllSubsets(int n) {
    cout << "All " << (1 << n) << " subsets of {0.." << n-1 << "}:\n";
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "  " << bitset<4>(mask) << " → {";
        bool first = true;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                if (!first) cout << ",";
                cout << i; first = false;
            }
        }
        cout << "}\n";
    }
}

int main() {
    cout << "===== Element Operations =====\n";
    int mask = 0b0110; // {1, 2}
    cout << "Initial mask: " << bitset<4>(mask) << " = {1,2}\n";
    mask = addElem(mask, 0);
    cout << "After addElem(0):    " << bitset<4>(mask) << " = {0,1,2}\n";
    mask = removeElem(mask, 1);
    cout << "After removeElem(1): " << bitset<4>(mask) << " = {0,2}\n";
    cout << "contains(mask, 2) = " << contains(mask, 2) << "\n";
    cout << "contains(mask, 1) = " << contains(mask, 1) << "\n";

    cout << "\n===== Set Operations =====\n";
    int A = 0b0110, B = 0b1010;
    cout << "A = " << bitset<4>(A) << " = {1,2}\n";
    cout << "B = " << bitset<4>(B) << " = {1,3}\n";
    cout << "A ∪ B = " << bitset<4>(unionSet(A,B)) << "\n";  // {1,2,3}
    cout << "A ∩ B = " << bitset<4>(intersect(A,B)) << "\n"; // {1}
    cout << "A - B = " << bitset<4>(setDiff(A,B))   << "\n"; // {2}
    cout << "B - A = " << bitset<4>(setDiff(B,A))   << "\n"; // {3}
    cout << "~A (4 bits) = " << bitset<4>(complement(A,4))  << "\n"; // {0,3}

    cout << "\n===== Subset Check =====\n";
    int sub = 0b0100; // {2}
    cout << "{2} ⊆ {1,2}? " << (isSubset(sub, A) ? "YES" : "NO") << "\n"; // YES
    cout << "{1,2} ⊆ {1}? " << (isSubset(A, 0b0010) ? "YES" : "NO") << "\n"; // NO

    cout << "\n===== Named Elements =====\n";
    vector<string> items = {"apple", "banana", "cherry", "date"};
    int basket = 0b1011; // {apple, banana, date}
    cout << "Basket: "; printSubset(basket, items); cout << "\n";
    basket = addElem(basket, 2); // add cherry
    cout << "After adding cherry: "; printSubset(basket, items); cout << "\n";

    cout << "\n===== Enumerate All Subsets =====\n";
    printAllSubsets(3);

    return 0;
}
