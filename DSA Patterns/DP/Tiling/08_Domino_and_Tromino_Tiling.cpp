/*
 * Problem: Count ways to tile a 2×N board using:
 * - 1×2 dominoes (horizontal or vertical)
 * - L-shaped trominos (covers 3 cells in L-shape, 4 orientations)
 * Answer modulo 1e9+7.
 *
 * Input: N = 3
 * Output: 5
 *
 * Input: N = 4
 * Output: 11
 *
 * Intuition:
 * - States are more complex: the RIGHT BOUNDARY of the filled region
 *   can be "jagged" (one row ahead of the other)
 * - Define 3 states at column i:
 *   dp[i][0] = ways where both rows filled up to column i exactly
 *   dp[i][1] = ways where top row filled to col i, bottom to col i-1
 *              (top row is one ahead)
 *   dp[i][2] = ways where bottom row filled to col i, top to col i-1
 *              (bottom row is one ahead)
 *
 * Which piece finishes each state?
 * dp[i][0] (both rows full up to i):
 *   dp[i-1][0] + one vertical domino
 *   dp[i-2][0] + two horizontal dominoes
 *   dp[i-1][1] + tromino covering bottom i-1, bottom i, top i
 *   dp[i-1][2] + the mirrored tromino
 * dp[i][1] (top full up to i, bottom up to i-1):
 *   dp[i-2][0] + tromino covering column i-1 and top i
 *   dp[i-1][2] + horizontal domino in the top row (cols i-1, i)
 * dp[i][2]: mirror image of dp[i][1]
 *
 * CLOSED RECURRENCE:
 * By symmetry dp[i][1] = dp[i][2] = J[i], so
 *   D[i] = D[i-1] + D[i-2] + 2*J[i-1]   and   J[i] = D[i-2] + J[i-1]
 * Subtracting D[i-1] from D[i] and using 2*(J[i-1]-J[i-2]) = 2*D[i-3] gives
 *   D[i] = 2*D[i-1] + D[i-3]      with D[0]=1, D[1]=1, D[2]=2
 *
 * TC: O(N)
 * SC: O(N) → O(1) with 3 variables
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

long long dominoTromino(int n) {
    // dp[i][0]: both rows full up to column i
    // dp[i][1]: top row full up to i, bottom row up to i-1
    // dp[i][2]: bottom row full up to i, top row up to i-1
    vector<array<long long, 3>> dp(n + 2);
    dp[0] = {1, 0, 0};
    dp[1] = {1, 0, 0};          // one vertical domino; a single jagged cell is impossible

    for (int i = 2; i <= n; i++) {
        dp[i][0] = (dp[i-1][0] + dp[i-2][0] + dp[i-1][1] + dp[i-1][2]) % MOD;
        dp[i][1] = (dp[i-2][0] + dp[i-1][2]) % MOD;
        dp[i][2] = (dp[i-2][0] + dp[i-1][1]) % MOD;
    }
    return dp[n][0];
}

// Same answer with the closed recurrence D[i] = 2*D[i-1] + D[i-3]
long long dominoTrominoShort(int n) {
    vector<long long> d(max(3, n + 1));
    d[0] = 1; d[1] = 1; d[2] = 2;
    for (int i = 3; i <= n; i++) d[i] = (2 * d[i-1] + d[i-3]) % MOD;
    return d[n];
}

int main() {
    int n; cin >> n;
    long long a = dominoTromino(n);
    assert(a == dominoTrominoShort(n));     // both versions must agree
    cout << a << "\n";

    /*
     * TC: O(N)
     * SC: O(N) → reducible to O(1) with 3 variables
     */
}
