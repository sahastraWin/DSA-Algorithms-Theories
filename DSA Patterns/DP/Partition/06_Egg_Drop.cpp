/*
 * Problem: You have E eggs and F floors.
 * Find minimum number of TRIALS (in worst case) needed to determine
 * the critical floor (highest floor from which egg doesn't break).
 * If egg breaks → can't reuse. If it doesn't break → can reuse.
 *
 * Input: E=2, F=10
 * Output: 4
 *
 * Input: E=2, F=100
 * Output: 14
 *
 * Intuition (Classic DP - O(E*F^2)):
 * - dp[e][f] = min trials needed with e eggs and f floors
 * - Drop egg from floor k (1 ≤ k ≤ f):
 *   → Egg BREAKS: critical floor is below k, need dp[e-1][k-1] more trials
 *   → Egg SURVIVES: critical floor is above k, need dp[e][f-k] more trials
 * - We don't know which happens → worst case = max of both scenarios
 * - dp[e][f] = 1 + min over k of max(dp[e-1][k-1], dp[e][f-k])
 * - Base: dp[1][f] = f (1 egg: must try every floor from 1 up)
 *         dp[e][0] = 0 (0 floors: 0 trials)
 *         dp[e][1] = 1 (1 floor: 1 trial)
 *
 * OPTIMIZED (Binary Search on k): O(E*F*log F)
 * Since dp[e-1][k-1] is INCREASING in k (more floors below)
 * and dp[e][f-k] is DECREASING in k (fewer floors above)
 * The optimal k is where these two curves CROSS
 * → Binary search for crossing point!
 *
 * MOST OPTIMIZED (O(E*F) reformulation):
 * Redefine: dp[e][t] = max floors we can check with e eggs and t trials
 * dp[e][t] = dp[e-1][t-1] + dp[e][t-1] + 1
 * (floors below from breaking + floors above from surviving + 1 for current)
 * Find minimum t where dp[E][t] >= F
 *
 * TC: O(E*F^2) naive, O(E*F log F) with BS, O(E*F) reformulated
 * SC: O(E*F)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// O(E*F^2) - Classic Partition DP
int eggDropClassic(int E, int F) {
    /*
     * Intuition:
     * - dp[e][f] = min worst-case trials with e eggs and f floors
     * - For each floor k to drop from:
     *   worst case = 1 + max(break scenario, survive scenario)
     *   = 1 + max(dp[e-1][k-1], dp[e][f-k])
     * - Minimize over all k
     */
    vector<vector<int>> dp(E+1, vector<int>(F+1, INF));

    // Base cases
    for (int e = 1; e <= E; e++) {
        dp[e][0] = 0;  // 0 floors: 0 trials
        dp[e][1] = 1;  // 1 floor: 1 trial
    }
    for (int f = 1; f <= F; f++) {
        dp[1][f] = f;  // 1 egg: must try every floor linearly
    }

    for (int e = 2; e <= E; e++) {
        for (int f = 2; f <= F; f++) {
            // Try dropping from every floor k
            for (int k = 1; k <= f; k++) {
                int cost = 1 + max(dp[e-1][k-1],  // egg breaks
                                   dp[e][f-k]);     // egg survives
                dp[e][f] = min(dp[e][f], cost);
            }
        }
    }
    return dp[E][F];
}

// O(E*F) - Reformulated DP (most optimal)
int eggDropOptimal(int E, int F) {
    /*
     * Intuition:
     * - Instead of "min trials for F floors with E eggs",
     *   ask "max floors checkable with E eggs and T trials"
     * - dp[e][t] = max floors we can definitively check
     *   with e eggs and t trials
     * - If we drop an egg:
     *   Breaks: check dp[e-1][t-1] floors below
     *   Survives: check dp[e][t-1] floors above
     *   + 1 for the floor we just tested
     * - dp[e][t] = dp[e-1][t-1] + dp[e][t-1] + 1
     * - Answer: minimum t where dp[E][t] >= F
     */
    vector<vector<long long>> dp(E+1, vector<long long>(F+1, 0));

    int t = 0;
    while (dp[E][t] < F) {
        t++;
        for (int e = 1; e <= E; e++) {
            dp[e][t] = dp[e-1][t-1] + dp[e][t-1] + 1;
        }
    }
    return t;
}

int main() {
    int E, F;
    cin >> E >> F;
    cout << eggDropOptimal(E, F) << "\n";

    /*
     * TC: O(E*F^2) classic, O(E*F) optimal
     * SC: O(E*F)
     */
}
