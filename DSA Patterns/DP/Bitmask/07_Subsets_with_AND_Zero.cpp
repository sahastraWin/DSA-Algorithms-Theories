/*
 * Problem: Given array of N integers, count the number of non-empty
 * subsets whose bitwise AND equals 0.
 *
 * Input:
 * 3
 * 1 2 3
 * Binary: 01 10 11
 *
 * Output: 2
 * Subsets: {1,2}=01&10=00=0 ✓, {1,2,3}=01&10&11=00=0 ✓
 *
 * Intuition:
 * - Naive: iterate all 2^N subsets → O(2^N * N), too slow for N = 30
 * - AND = 0 means: for EVERY bit there is at least one element with that bit OFF.
 *   Counting this directly is hard, so count the opposite and use inclusion-exclusion.
 * - cnt[mask] = number of elements that CONTAIN every bit of mask (x & mask == mask).
 *   This is SOS DP over SUPERSETS: cnt[mask] += cnt[mask | (1<<i)] for each bit i off.
 * - 2^cnt[mask] - 1 = number of non-empty subsets whose AND keeps all bits of mask on.
 * - Inclusion-exclusion over the set of bits that stay on:
 *     answer = sum over mask of (-1)^popcount(mask) * (2^cnt[mask] - 1)
 * - Works while 2^N fits in long long (N <= 62); take it modulo 1e9+7 for larger N.
 *
 * TC: O(N * 2^B + B * 2^B) where B = number of bits
 * SC: O(2^B)
 */

#include <bits/stdc++.h>
using namespace std;

long long countSubsetsAndZero(const vector<int>& arr) {
    int B = 1;                                   // number of bits needed
    for (int x : arr) while ((1 << B) <= x) B++;
    int full = 1 << B;

    // cnt[mask] = how many elements contain every bit of mask
    vector<long long> cnt(full, 0);
    for (int x : arr) cnt[x]++;
    for (int i = 0; i < B; i++)                  // SOS DP over supersets
        for (int mask = 0; mask < full; mask++)
            if (!(mask & (1 << i)))
                cnt[mask] += cnt[mask | (1 << i)];

    // inclusion-exclusion over the bits that remain ON in the AND
    long long ans = 0;
    for (int mask = 0; mask < full; mask++) {
        long long subsets = (1LL << cnt[mask]) - 1;   // non-empty subsets
        ans += (__builtin_popcount(mask) & 1) ? -subsets : subsets;
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << countSubsetsAndZero(arr) << "\n";

    /*
     * TC: O(N + B * 2^B) where B = number of bits
     * SC: O(2^B)
     */
}
