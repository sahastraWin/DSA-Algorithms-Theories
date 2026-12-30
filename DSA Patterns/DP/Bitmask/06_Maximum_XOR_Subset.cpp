/*
 * Problem: Given an array of N integers, find the maximum XOR
 * of any non-empty subset of the array.
 *
 * Input:
 * 4
 * 3 5 7 9
 *
 * Output: 15
 * The best subset is found with a linear basis (Gaussian elimination):
 * insert 3 (0011), 5 (0101), 7 (0111) and 9 (1001); the basis can build 1111 = 15.
 * Check: 3^5^9 = 15
 *
 * Intuition:
 * - Brute force: try all 2^N subsets → O(2^N), TLE for large N
 * - Better: Gaussian Elimination to build a "linear basis"
 * - Basis = set of at most N numbers such that any XOR combination
 *   of original array = any XOR combination of basis
 * - Build basis greedily: for each number, try to insert it
 *   If its highest bit is already represented → XOR with that basis element
 *   If not → add to basis at that bit position
 * - Max XOR: greedily pick basis elements that maximize result
 *
 * This isn't bitmask DP per se, but it IS bit manipulation + DP thinking:
 * dp[bit] = basis element responsible for this bit position
 *
 * TC: O(N * 32) = O(N) for building basis
 *     O(32) for querying max XOR
 * SC: O(32) = O(1) for basis array
 */

#include <bits/stdc++.h>
using namespace std;

int basis[32]; // basis[i] = basis element with highest bit at position i
int sz; // number of elements in basis

void insertBasis(int x) {
    for (int i = 31; i >= 0; i--) {
        if (!(x & (1 << i))) continue; // bit i not set in x
        if (!basis[i]) {
            basis[i] = x; // new basis element
            sz++;
            return;
        }
        x ^= basis[i]; // eliminate bit i using existing basis element
    }
    // x became 0: it's linearly dependent on existing basis (ignore)
}

int maxXOR() {
    int result = 0;
    for (int i = 31; i >= 0; i--) {
        // Greedily try to set bit i in result
        result = max(result, result ^ basis[i]);
    }
    return result;
}

int main() {
    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        insertBasis(x);
    }
    cout << maxXOR() << "\n";

    /*
     * TC: O(N * 32) build + O(32) query = O(N)
     * SC: O(32) = O(1)
     */
}
