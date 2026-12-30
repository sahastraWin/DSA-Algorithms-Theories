/*
 * Bit Manipulation in Competitive Programming
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool oppositeSigns(int a, int b) {
    return (a ^ b) < 0;
    // XOR of two numbers with opposite signs has MSB (sign bit) = 1 → negative
}

// n = 10111100
// Result should be 10000000 (turn off trailing block of 1s)
int turnOffTrailing1s(int n) {
    return ((n | (n - 1)) + 1) & n;
}

uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1);
        n >>= 1;
    }
    return result;
}

// Number of positions where bits differ
int hammingDistance(int a, int b) {
    return __builtin_popcount(a ^ b);
    // XOR gives 1 at every position where bits differ
    // popcount counts those positions
}

vector<int> singleNumber3(vector<int>& nums) {
    int xorAll = 0;
    for (int x : nums) xorAll ^= x;

    // Rightmost bit where the two unique numbers differ
    int diffBit = xorAll & (-xorAll);

    int a = 0, b = 0;
    for (int x : nums) {
        if (x & diffBit) a ^= x;
        else             b ^= x;
    }
    return {a, b};
}

// Use Trie of binary representations
// For each number, greedily try to pick the bit that gives XOR = 1
int findMaximumXOR(vector<int>& nums) {
    int maxXOR = 0, mask = 0;

    for (int i = 31; i >= 0; i--) {
        mask |= (1 << i);
        unordered_set<int> prefixes;
        for (int n : nums)
            prefixes.insert(n & mask);

        int candidate = maxXOR | (1 << i);
        for (int p : prefixes) {
            if (prefixes.count(candidate ^ p)) {
                maxXOR = candidate;
                break;
            }
        }
    }
    return maxXOR;
}

// For each bit position, count how many subsets have that bit set in XOR
// A bit is set in XOR of subset iff ODD number of elements in subset have it set
// If k elements have bit b set, contribution = 2^(n-1) * (that bit value)
// (for any bit that appears at least once in array)
int subsetXORSum(vector<int>& nums) {
    int orAll = 0;
    for (int x : nums) orAll |= x;
    return orAll * (1 << ((int)nums.size() - 1));
}

int main() {
    assert(oppositeSigns(-3, 4) && !oppositeSigns(3, 4));
    assert(turnOffTrailing1s(0b1011) == 0b1000);
    assert(reverseBits(1u) == 1u << 31);
    assert(hammingDistance(1, 4) == 2);
    vector<int> a = {1, 2, 1, 3, 2, 5}, b = {3, 10, 5, 25, 2, 8}, c = {5, 1, 6};
    vector<int> r = singleNumber3(a); sort(r.begin(), r.end());
    assert((r == vector<int>{3, 5}));
    assert(findMaximumXOR(b) == 28);
    assert(subsetXORSum(c) == 28);
    cout << "Bit Manipulation in Competitive Programming: all checks passed\n";
    return 0;
}
