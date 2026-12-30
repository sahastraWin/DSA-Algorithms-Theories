/*
 * XOR - The Swiss Army Knife
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// XOR all elements — pairs cancel out (a ^ a = 0)
// What remains is the unique element
int findUnique(vector<int>& arr) {
    int result = 0;
    for (int x : arr)
        result ^= x;
    return result;
}
// arr = [2, 3, 2, 4, 4]
// 0 ^ 2 ^ 3 ^ 2 ^ 4 ^ 4 = 0 ^ (2^2) ^ 3 ^ (4^4) = 0 ^ 0 ^ 3 ^ 0 = 3 ✅

pair<int,int> findTwoUnique(vector<int>& arr) {
    int xorAll = 0;
    for (int x : arr) xorAll ^= x;
    // xorAll = a ^ b (the two unique elements)

    // Find a bit where a and b differ
    // (xorAll has that bit set, since a and b differ there)
    int diffBit = xorAll & (-xorAll);  // rightmost set bit

    // Divide elements into two groups:
    // Group 1: bit is set (contains exactly one of a, b)
    // Group 2: bit is not set (contains exactly the other)
    int a = 0, b = 0;
    for (int x : arr) {
        if (x & diffBit) a ^= x;
        else             b ^= x;
    }
    return {a, b};
}

int missingNumber(vector<int>& arr) {
    int n = arr.size();
    int result = 0;
    for (int i = 0; i <= n; i++) result ^= i;
    for (int x : arr) result ^= x;
    return result;
    // Each present number cancels itself out
    // The missing number has no pair → remains
}
// Alternative: result = n*(n+1)/2 - sum(arr)

int main() {
    vector<int> a = {4, 1, 2, 1, 2}, b = {1, 2, 1, 3, 2, 5}, c = {3, 0, 1};
    assert(findUnique(a) == 4);
    auto p = findTwoUnique(b);
    assert(minmax(p.first, p.second) == minmax(3, 5) || p.first + p.second == 8);
    assert(missingNumber(c) == 2);
    cout << "XOR: all checks passed\n";
    return 0;
}
