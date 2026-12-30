/*
 * Problem: Given a board of length N (1 x N),
 * tile it using:
 * - 1x1 tiles (covers 1 cell)
 * - 1x2 tiles (covers 2 consecutive cells)
 * Count the number of ways to tile the board completely.
 *
 * Input: N = 4
 * Output: 5
 * [1][1][1][1]
 * [1][1][2  ]
 * [1][2  ][1]
 * [2  ][1][1]
 * [2  ][2  ]
 * (input also gives K and the tile sizes: "4 2 1 2" means N=4, sizes {1,2})
 * Length 1 → 1 way, length 2 → 2 ways, length 3 → 3 ways, length 4 → 3+2 = 5 ways
 *
 * Intuition:
 * - dp[i] = number of ways to tile board of length i
 * - Last tile placed is either:
 *   → 1x1: dp[i] += dp[i-1] (remaining board has length i-1)
 *   → 1x2: dp[i] += dp[i-2] (remaining board has length i-2)
 * - This is exactly Fibonacci!
 * - Base: dp[0]=1 (empty board: 1 way), dp[1]=1
 *
 * GENERALIZATION: tiles of sizes {s1, s2, ..., sk}:
 * dp[i] = dp[i-s1] + dp[i-s2] + ... + dp[i-sk]
 *
 * TC: O(N)
 * SC: O(N) → O(1) with rolling variables
 */

#include <bits/stdc++.h>
using namespace std;

long long tiling1D(int n, vector<int>& tileSizes) {
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;  // empty board: 1 way

    for (int i = 1; i <= n; i++) {
        for (int s : tileSizes) {
            if (i - s >= 0) dp[i] += dp[i - s];
        }
    }
    return dp[n];
}

// Special case: only 1x1 and 1x2 tiles (Fibonacci)
long long tilingFibonacci(int n) {
    if (n == 0) return 1;
    if (n == 1) return 1;

    long long prev2 = 1, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int main() {
    int n; cin >> n;
    int k; cin >> k;
    vector<int> sizes(k);
    for (int i = 0; i < k; i++) cin >> sizes[i];
    cout << tiling1D(n, sizes) << "\n";

    /*
     * TC: O(N * K) where K = number of tile sizes
     * SC: O(N)
     */
}
