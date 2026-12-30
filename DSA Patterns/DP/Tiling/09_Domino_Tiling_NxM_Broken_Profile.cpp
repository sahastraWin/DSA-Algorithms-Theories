/*
 * Problem: Count ways to tile N×M board with 1×2 dominoes.
 * N and M can be up to 10.
 * Answer modulo 1e9+7.
 *
 * Input: N=4, M=4
 * Output: 36
 *
 * Input: N=2, M=3
 * Output: 3
 *
 * Intuition (Optimized Broken Profile):
 * - Process cell by cell, column by column, top to bottom.
 * - dp[mask] has N bits. When we stand at cell (row, col):
 *     bits row..N-1  → is that cell of the CURRENT column already filled?
 *     bits 0..row-1  → is that cell of the NEXT column already filled?
 *   (this is the "broken" profile: part of it belongs to each column)
 * - Transition at cell (row, col):
 *     bit row is 1 → cell already filled: clear the bit (next column's cell is empty)
 *     bit row is 0 → cell is empty, we must cover it now:
 *       Horizontal: set bit row (the domino sticks out into the next column)
 *       Vertical  : needs row+1 < N and bit row+1 clear: set bit row+1
 * - After the last cell, dp[0] = tilings with nothing sticking out of the board.
 *
 * TC: O(M * 2^N * N) where N = smaller dimension
 * SC: O(2^N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

long long brokenProfileTiling(int N, int M) {
    if (N > M) swap(N, M);              // keep the mask on the smaller side

    int states = 1 << N;
    vector<long long> dp(states, 0);
    dp[0] = 1;                          // nothing is pre-filled

    for (int col = 0; col < M; col++) {
        for (int row = 0; row < N; row++) {
            vector<long long> ndp(states, 0);
            for (int mask = 0; mask < states; mask++) {
                if (!dp[mask]) continue;
                int bit = 1 << row;
                if (mask & bit) {
                    // already covered → the same row of the next column is empty
                    ndp[mask ^ bit] = (ndp[mask ^ bit] + dp[mask]) % MOD;
                } else {
                    // horizontal domino: covers (row,col) and (row,col+1)
                    ndp[mask | bit] = (ndp[mask | bit] + dp[mask]) % MOD;
                    // vertical domino: covers (row,col) and (row+1,col)
                    if (row + 1 < N && !(mask & (bit << 1))) {
                        int nm = mask | (bit << 1);
                        ndp[nm] = (ndp[nm] + dp[mask]) % MOD;
                    }
                }
            }
            dp = ndp;
        }
    }
    return dp[0];                       // no domino sticks out of the last column
}

int main() {
    int N, M;
    cin >> N >> M;
    cout << brokenProfileTiling(N, M) << "\n";

    /*
     * TC: O(M * N * 2^N)
     * SC: O(2^N)
     */
}
