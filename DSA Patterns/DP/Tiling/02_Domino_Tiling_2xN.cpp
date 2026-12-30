/*
 * Problem: Count the number of ways to tile a 2×N board
 * using 1×2 dominoes (placed horizontally or vertically).
 *
 * Input: N = 4
 * Output: 5
 *
 * Visualize for N=4:
 * Way 1: All vertical   |V|V|V|V|  (4 vertical dominoes)
 * Way 2: 2H at col 0,1  |H H|V|V|  ...
 * Way 3: |V|H H|V|
 * Way 4: |V|V|H H|
 * Way 5: |H H|H H|
 * Total = 5 ✓ (same as Fibonacci: f(4)=5)
 *
 * Intuition:
 * - dp[i] = ways to tile 2×i board
 * - Base: dp[0]=1, dp[1]=1 (only vertical domino fits)
 * - When we place at column i:
 *   Option 1: Place ONE vertical domino at column i
 *             → remaining: 2×(i-1) board → dp[i-1] ways
 *   Option 2: Place TWO horizontal dominoes at columns i-1 and i
 *             (one on top row, one on bottom row)
 *             → remaining: 2×(i-2) board → dp[i-2] ways
 * - dp[i] = dp[i-1] + dp[i-2]
 * - THIS IS FIBONACCI again! dp[n] = fib(n+1)
 *
 * WHY only these 2 options?
 * - Can't place just one horizontal without the other
 *   (would leave a gap in the 2-row board)
 * - These are the only two valid "last column" configurations
 *
 * TC: O(N)
 * SC: O(1)
 */

#include <bits/stdc++.h>
using namespace std;

long long tiling2xN(int n) {
    /*
     * Intuition:
     * - dp[i] = ways to tile 2 x i board
     * - Option A: last piece is vertical domino -> dp[i-1]
     * - Option B: last two pieces are horizontal pair -> dp[i-2]
     * - dp[i] = dp[i-1] + dp[i-2]  (Fibonacci)
     * - Base: dp[0]=1 (empty board), dp[1]=1 (only vertical fits)
     */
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
    cout << tiling2xN(n) << "\n";

    /*
     * TC: O(N)
     * SC: O(1)
     */
}
