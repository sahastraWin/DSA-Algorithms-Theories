/*
 * Problem: Given N jobs, each with start time, end time, and profit,
 * find maximum profit subset of non-overlapping jobs.
 *
 * Input:
 * N = 6
 * Jobs: {start, end, profit}
 * {1,2,50}, {3,5,20}, {6,19,100}, {2,100,200}, {4,7,30}, {6,8,25}
 *
 * Output: 250
 * Non-overlapping means end <= start of the next job, so touching jobs are allowed.
 * {1,2,50} + {2,100,200} touch at time 2 (2 <= 2) → 250
 * {1,2,50} + {3,5,20} + {6,19,100} = 170, and {2,100,200} alone = 200
 *
 * Intuition:
 * - GREEDY STEP: Sort jobs by END TIME (greedy ordering!)
 *   Why end time? Same as activity selection: earlier finishing
 *   jobs leave more room for future jobs
 * - dp[i] = max profit considering first i jobs (sorted by end time)
 * - For each job i, two choices:
 *   (a) SKIP job i: dp[i] = dp[i-1]
 *   (b) TAKE job i: find latest job j that ends <= start[i]
 *       dp[i] = profit[i] + dp[j]  (j found via binary search!)
 * - dp[i] = max of (a) and (b)
 * - Binary search on end times to find compatible job j: O(log N)
 *
 * WHY GREEDY + DP?
 * Sorting by end time (greedy) enables binary search for compatible jobs
 * Without sorting: we'd need O(N) scan for each job → O(N^2)
 * With sorting + binary search: O(N log N)
 *
 * TC: O(N log N) sort + O(N log N) DP = O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

struct Job {
    int start, end, profit;
};

int weightedJobScheduling(vector<Job>& jobs) {
    int n = jobs.size();

    // GREEDY: sort by end time
    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        return a.end < b.end;
    });

    vector<int> dp(n + 1, 0);
    // dp[i] = max profit using first i jobs (1-indexed)

    // Extract end times for binary search
    vector<int> endTimes(n);
    for (int i = 0; i < n; i++) endTimes[i] = jobs[i].end;

    for (int i = 1; i <= n; i++) {
        // Option 1: skip current job
        dp[i] = dp[i-1];

        // Option 2: take current job (0-indexed: jobs[i-1])
        // Find latest job j with end <= start of current job
        int start = jobs[i-1].start;
        // Binary search: largest end time <= start
        int lo = 0, hi = i - 1, compatible = 0;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (endTimes[mid] <= start) {
                compatible = mid + 1;  // 1-indexed dp
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        dp[i] = max(dp[i], jobs[i-1].profit + dp[compatible]);
    }
    return dp[n];
}

int main() {
    int n; cin >> n;
    vector<Job> jobs(n);
    for (int i = 0; i < n; i++)
        cin >> jobs[i].start >> jobs[i].end >> jobs[i].profit;
    cout << weightedJobScheduling(jobs) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
