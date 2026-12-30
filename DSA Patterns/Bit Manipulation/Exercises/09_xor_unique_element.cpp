/*
=============================================================================
  XOR UNIQUE ELEMENT — Find the Number Appearing Once
=============================================================================
  INTUITION:
  XOR has magical properties:
    X ^ X = 0  (any number XORed with itself = 0)
    X ^ 0 = X  (XOR with 0 changes nothing)
    XOR is commutative and associative.

  FIND ONE UNIQUE (all others appear twice):
    XOR all elements → paired elements cancel: a ^ a = 0.
    The unique element remains: result = unique.

  FIND TWO UNIQUES (all others appear twice):
    1. XOR all → xorAll = a ^ b (the two uniques).
    2. Find any bit differing in a and b: diffBit = xorAll & (-xorAll).
    3. Partition array by diffBit: one group has a, other has b.
    4. XOR each group → gives a and b separately.

  FIND ONE UNIQUE (all others appear THREE times):
    For each bit position, count total 1s. bit_count % 3 gives the unique's bit.
    OR: use "bitwise voting" with variables ones, twos to track bit counts mod 3.

  Think: XOR is a "cancellation machine." Two identical numbers cancel (→ 0).
  One unique number has no partner → survives.

  findUniqueOne:    TC: O(n), SC: O(1)
  findUniqueTwo:    TC: O(n), SC: O(1)
  findUniqueThree:  TC: O(32n), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// All others appear twice → find the one unique
int findUniqueOne(vector<int>& arr) {
    int result = 0;
    for (int x : arr) result ^= x;
    return result;
}

// All others appear twice → find the two unique elements
pair<int,int> findUniqueTwoElements(vector<int>& arr) {
    int xorAll = 0;
    for (int x : arr) xorAll ^= x; // xorAll = a ^ b

    // Find a bit where a and b differ (lowest set bit of xorAll)
    int diffBit = xorAll & (-xorAll);

    int a = 0, b = 0;
    for (int x : arr) {
        if (x & diffBit) a ^= x; // group 1: contains one of the two uniques
        else             b ^= x; // group 2: contains the other
    }
    return {a, b};
}

// All others appear three times → find the one unique
int findUniqueThree(vector<int>& arr) {
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int bitCount = 0;
        for (int x : arr) bitCount += (x >> i) & 1;
        if (bitCount % 3 != 0) result |= (1 << i);
    }
    return result;
}

// Optimal O(n), O(1) version using bit voting for the "appears 3 times" problem
int findUniqueThreeOptimal(vector<int>& arr) {
    int ones = 0, twos = 0;
    for (int x : arr) {
        // ones: bits seen 1 time (mod 3)
        // twos: bits seen 2 times (mod 3)
        ones = (ones ^ x) & ~twos;
        twos = (twos ^ x) & ~ones;
    }
    return ones; // bits that appeared exactly once mod 3
}

// Find one element appearing k times while all others appear n times
// Generic approach using bit counting
int findUniqueKN(vector<int>& arr, int k, int n) {
    int result = 0;
    for (int i = 0; i < 32; i++) {
        int bitCount = 0;
        for (int x : arr) bitCount += (x >> i) & 1;
        if (bitCount % n == k % n) result |= (1 << i);
    }
    return result;
}

int main() {
    cout << "===== One Unique (others appear twice) =====\n";
    vector<int> arr1 = {4, 2, 7, 2, 4};
    cout << "{4,2,7,2,4} → unique: " << findUniqueOne(arr1) << "\n"; // 7

    vector<int> arr2 = {1, 3, 3, 1, 5};
    cout << "{1,3,3,1,5} → unique: " << findUniqueOne(arr2) << "\n"; // 5

    cout << "\n===== Two Uniques (others appear twice) =====\n";
    vector<int> arr3 = {1, 2, 3, 2, 4, 1};
    auto [a, b] = findUniqueTwoElements(arr3);
    cout << "{1,2,3,2,4,1} → two uniques: " << a << " and " << b << "\n"; // 3,4

    vector<int> arr4 = {5, 7, 5, 9, 7, 11};
    auto [x1, x2] = findUniqueTwoElements(arr4);
    cout << "{5,7,5,9,7,11} → two uniques: " << x1 << " and " << x2 << "\n"; // 9,11

    cout << "\n===== One Unique (others appear three times) =====\n";
    vector<int> arr5 = {3, 3, 3, 5, 5, 5, 7};
    cout << "{3,3,3,5,5,5,7} → unique: " << findUniqueThree(arr5) << "\n"; // 7

    vector<int> arr6 = {2, 2, 2, 4, 4, 4, 9};
    cout << "{2,2,2,4,4,4,9} → unique: " << findUniqueThreeOptimal(arr6) << "\n"; // 9

    cout << "\n===== Generic: One Unique, Others Appear N Times =====\n";
    vector<int> arr7 = {6, 6, 6, 6, 13}; // n=4, k=1
    cout << "Others appear 4 times → unique: " << findUniqueKN(arr7, 1, 4) << "\n"; // 13

    cout << "\n===== XOR Properties Demo =====\n";
    cout << "a ^ a = " << (42 ^ 42) << " (any number XOR itself = 0)\n";
    cout << "a ^ 0 = " << (42 ^ 0)  << " (any number XOR 0 = itself)\n";
    cout << "Commutative: 3^5 = " << (3^5) << ", 5^3 = " << (5^3) << "\n";
    int arr_demo[] = {1,2,3,4,5,1,2,3,4};
    int xr = 0;
    for (int x : arr_demo) xr ^= x;
    cout << "{1,2,3,4,5,1,2,3,4} XOR all = " << xr << " (unique=5)\n";

    return 0;
}
