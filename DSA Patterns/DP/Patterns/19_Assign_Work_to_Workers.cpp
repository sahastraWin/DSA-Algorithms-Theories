#include <bits/stdc++.h>
using namespace std;

int assignWork(vector<vector<int>>& cost) {
    int n = cost.size();

    // dp[mask] = min cost where the jobs in mask are assigned to workers 0..popcount-1
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;

    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INT_MAX) continue;

        // the next worker is the number of jobs already assigned
        int workerIndex = __builtin_popcount(mask);
        if (workerIndex == n) continue;

        for (int job = 0; job < n; job++) {
            if (mask & (1 << job)) continue;

            int newMask = mask | (1 << job);
            dp[newMask] = min(dp[newMask], dp[mask] + cost[workerIndex][job]);
        }
    }
    return dp[(1 << n) - 1];
}

int main() {
    vector<vector<int>> cost = {
        {9, 2, 7, 8},
        {6, 4, 3, 7},
        {5, 8, 1, 8},
        {7, 6, 9, 4}
    };
    cout << assignWork(cost) << "\n"; // 13
    return 0;
}

/*
🧠 INTUITION:
Workers are handled in order, so popcount(mask) tells us whose turn it is. The
mask alone encodes both "which jobs are taken" and "which worker is next", so
no second dimension is needed.

⏱️ TC / SC:
Time O(2^n * n), Space O(2^n)
*/
