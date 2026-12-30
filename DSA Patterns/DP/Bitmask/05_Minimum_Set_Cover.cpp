/*
 * Problem: Given N elements and M sets (each set is a bitmask of elements),
 * find the minimum number of sets needed to cover all N elements.
 * This is Set Cover (NP-hard in general, but feasible with bitmask DP for N≤20).
 *
 * Input:
 * N=4 elements, M=5 sets
 * Sets (as bitmasks): 0011, 1100, 0101, 1010, 1111
 * (binary, bit i = element i is in this set)
 *
 * Output: 1 (set 4 = 1111 covers all elements)
 *
 * Intuition:
 * - dp[mask] = minimum sets needed to cover exactly the elements in mask
 * - Base: dp[0] = 0 (cover nothing = 0 sets)
 * - Transition: for each mask, try adding each available set S:
 *   dp[mask | S] = min(dp[mask | S], dp[mask] + 1)
 * - Answer: dp[(1<<N) - 1]
 *
 * OPTIMIZATION: Preprocess — for each mask, find the "best single set"
 * to add next (the set that covers the most uncovered bits).
 * Or just try all M sets for each mask.
 *
 * TC: O(M * 2^N)
 * SC: O(2^N)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int dp[1 << 20];
int n, m;

int setCover(vector<int>& sets) {
    int full = (1 << n);
    fill(dp, dp + full, INF);
    dp[0] = 0;

    for (int mask = 0; mask < full; mask++) {
        if (dp[mask] == INF) continue;

        for (int s : sets) {
            int newMask = mask | s;
            dp[newMask] = min(dp[newMask], dp[mask] + 1);
        }
    }

    return dp[full - 1];
}

int main() {
    cin >> n >> m;
    vector<int> sets(m);
    for (int i = 0; i < m; i++) cin >> sets[i];

    int ans = setCover(sets);
    cout << (ans == INF ? -1 : ans) << "\n";

    /*
     * TC: O(M * 2^N)
     * SC: O(2^N)
     */
}
