/*
 * ============================================================
 * QUESTION: Probability DP — Coupon Collector (Expected Value)
 * ============================================================
 * You have a fair k-sided die. Each roll shows face 1..k with equal
 * probability 1/k. Find the EXPECTED NUMBER OF ROLLS needed to see
 * ALL k distinct faces at least once.
 * (Classic Coupon Collector's Problem, solved via Bitmask DP)
 *
 * Example:
 *   k = 1 → Output: 1.000000
 *   k = 2 → Output: 3.000000
 *   k = 6 → Output: 14.700000  (the classical result)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - State: bitmask of which faces have been SEEN so far.
 * - dp[mask] = expected number of ADDITIONAL ROLLS to complete
 *              all k faces, given currently seen faces = mask.
 * - Base case: dp[(1<<k)-1] = 0.0  (all seen, done, 0 more rolls).
 *
 * - From state 'mask' with 'seen = popcount(mask)' faces seen:
 *     Each roll:
 *       With prob seen/k → hit a seen face → stay at same mask (but 1 roll used)
 *       With prob 1/k    → hit each unseen face j → go to mask|(1<<j)
 *
 *   Equation: dp[mask] = 1 + (seen/k)*dp[mask]
 *                          + (1/k)*sum(dp[mask|(1<<j)] for each unseen j)
 *
 *   Rearrange (move dp[mask] term to left side):
 *   dp[mask]*(1 - seen/k) = 1 + (1/k)*sum(dp[mask|(1<<j)])
 *   dp[mask]*((k - seen)/k) = 1 + (1/k)*sum(dp[mask|(1<<j)])
 *   dp[mask] = k/(k-seen) + (1/(k-seen))*sum(dp[mask|(1<<j)])
 *
 * - Process masks from FULL-1 down to 0 (states with more seen faces
 *   have smaller expected remaining rolls → compute them first).
 *
 * ============================================================
 * TC: O(2^k * k)   — 2^k states, each checking k bits
 * SC: O(2^k)       — dp array
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int k;
    cin >> k;

    int FULL = (1 << k) - 1;
    vector<double> dp(1 << k, 0.0);

    // Fill from largest mask (most seen) to 0 (nothing seen)
    for (int mask = FULL - 1; mask >= 0; mask--)
    {
        int seen = __builtin_popcount(mask);
        int unseen = k - seen;

        double sumNext = 0.0;
        for (int j = 0; j < k; j++)
        {
            if (!(mask & (1 << j)))
            { // face j not yet seen
                sumNext += dp[mask | (1 << j)];
            }
        }

        // dp[mask] = k/unseen + sumNext/unseen
        dp[mask] = (double)k / unseen + sumNext / unseen;
    }

    cout << fixed << setprecision(6) << dp[0] << "\n";
    return 0;
}

/*
 * VERIFICATION (Analytical formula):
 *   E = k * (1/1 + 1/2 + 1/3 + ... + 1/k)  = k * H_k  (harmonic number)
 *   For k=6: 6*(1 + 1/2 + 1/3 + 1/4 + 1/5 + 1/6) = 6*2.45 = 14.7 ✓
 */
