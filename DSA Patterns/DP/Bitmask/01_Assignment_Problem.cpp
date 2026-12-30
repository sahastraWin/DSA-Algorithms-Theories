/*
 * Problem: You have N workers and N jobs (0-indexed).
 * cost[i][j] = cost of assigning worker i to job j.
 * Assign each job to exactly one worker (one-to-one assignment)
 * to minimize total cost.
 * This is the "Assignment Problem" solved via Bitmask DP.
 *
 * Input:
 * N = 3
 * cost:
 * 9 2 7
 * 3 6 4
 * 1 8 5
 *
 * Output: 7
 * Assignment: worker0→job1 (2) + worker1→job2 (4) + worker2→job0 (1) = 7
 *
 * Intuition:
 * - dp[mask] = minimum cost to assign jobs to the first popcount(mask) workers
 *   where mask represents which jobs have been assigned
 * - The worker index is not stored: we process workers 0,1,...,N-1 in order, so
 *   When mask has k bits set, we've assigned k jobs to workers 0..k-1
 *   So the NEXT worker to assign is worker k = __builtin_popcount(mask)
 * - Transition: try assigning each unassigned job j to current worker
 *   dp[mask | (1<<j)] = min(dp[mask | (1<<j)], dp[mask] + cost[worker][j])
 * - Base case: dp[0] = 0 (no jobs assigned, no cost)
 * - Answer: dp[(1<<N) - 1] (all jobs assigned)
 *
 * TC: O(N * 2^N) — for each of 2^N masks, try N jobs
 * SC: O(2^N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;
const int INF = 1e9;
int cost[MAXN][MAXN];
int dp[1 << MAXN];
int n;

int assignmentProblem() {
    int full = (1 << n);
    fill(dp, dp + full, INF);
    dp[0] = 0;

    for (int mask = 0; mask < full; mask++) {
        if (dp[mask] == INF) continue;

        int worker = __builtin_popcount(mask); // next worker to assign
        if (worker == n) continue;

        // Try assigning each unassigned job to this worker
        for (int j = 0; j < n; j++) {
            if (mask & (1 << j)) continue; // job j already assigned
            int newMask = mask | (1 << j);
            dp[newMask] = min(dp[newMask], dp[mask] + cost[worker][j]);
        }
    }

    return dp[(1 << n) - 1];
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> cost[i][j];

    cout << assignmentProblem() << "\n";

    /*
     * TC: O(N * 2^N)
     * SC: O(2^N)
     */
}
