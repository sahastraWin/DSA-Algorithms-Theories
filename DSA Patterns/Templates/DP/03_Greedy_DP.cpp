/*
 * ============================================================
 * QUESTION: Weighted Job Scheduling
 * ============================================================
 * Given n jobs each with a start time, end time, and profit,
 * select a subset of NON-OVERLAPPING jobs to MAXIMIZE total profit.
 * Two jobs overlap if one starts before the other ends.
 *
 * Example:
 *   n = 4
 *   Jobs: (start, end, profit) = (1,3,50), (2,5,20), (4,6,100), (6,9,200)
 *   Output: 350  (take job 0: 50, job 2: 100, job 3: 200 → 350)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - Sort jobs by END TIME. This is the greedy insight:
 *   processing jobs by end time lets dp[i] mean "best profit using
 *   first i jobs" in a clean, monotone way.
 * - dp[i] = max profit using jobs from sorted indices 0..i-1.
 *   (1-indexed offset so dp[0]=0 = no jobs taken)
 * - For job i (0-indexed after sort), two choices:
 *   SKIP: dp[i+1] = dp[i]
 *   TAKE: find last job j whose end <= start of job i (binary search)
 *         dp[i+1] = profit[i] + dp[j+1]
 * - Binary search gives O(log n) per job → total O(n log n).
 * - Key insight: "ends" array is SORTED, so binary search works.
 *   After sorting by end, ends[0..i-1] are all <= ends[i],
 *   and we want the rightmost one that doesn't overlap with job i.
 *
 * ============================================================
 * TC: O(n log n)  — sort + n binary searches
 * SC: O(n)        — dp array + sorted index array
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<int> s(n), e(n), p(n);
    for (int i = 0; i < n; i++)
        cin >> s[i] >> e[i] >> p[i];

    // Sort jobs by end time
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b)
         { return e[a] < e[b]; });

    // ends[i] = end time of i-th job in sorted order (for binary search)
    vector<int> ends(n);
    for (int i = 0; i < n; i++)
        ends[i] = e[idx[i]];

    // dp[i] = max profit using first i jobs (in sorted order), 1-indexed
    vector<long long> dp(n + 1, 0);

    for (int i = 0; i < n; i++)
    {
        int start_i = s[idx[i]];
        int profit_i = p[idx[i]];

        // Binary search: find last job in ends[0..i-1] with end <= start_i
        int lo = 0, hi = i - 1, pos = -1;
        while (lo <= hi)
        {
            int mid = (lo + hi) / 2;
            if (ends[mid] <= start_i)
            {
                pos = mid;
                lo = mid + 1;
            }
            else
                hi = mid - 1;
        }
        // pos+1 is the dp index of the last compatible job's result
        long long take = profit_i + dp[pos + 1];
        dp[i + 1] = max(dp[i], take);
    }

    cout << dp[n] << "\n";
    return 0;
}
