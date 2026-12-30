/*
=============================================================================
  WQS BINARY SEARCH (ALIENS TRICK)
=============================================================================
  INTUITION:
  Given a DP problem: f(k) = min cost to do exactly k operations.
  f(k) is typically CONVEX (forms a convex curve when plotted).

  WQS (Aliens) trick: instead of solving for k directly, ADD a penalty λ
  per operation. Now solve the unconstrained problem g(λ) = min over all k
  of {f(k) + λ * k}. This is the Legendre transform.

  Binary search on λ:
    - If the optimal k in g(λ) > target k → increase λ (make each op more costly).
    - If optimal k < target k → decrease λ.
    - When optimal k == target k → f(k) = g(λ) - λ * k.

  This reduces O(n * k) DP to O(n log(C)) where C is the cost range.

  Classic IOI 2016 "Aliens" problem:
    Minimum cost to photograph exactly k satellites.
    f(k) is convex in k → apply WQS.

  TC: O(n^2 * log(C)) — demo; optimal is O(n log C) with CHT inside
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// dp(penalty): returns {min_cost, num_groups_used} with penalty per group
// Partition cost[] into groups, minimize total + penalty * numGroups
pair<long long, int> dpWithPenalty(vector<int>& cost, long long penalty) {
    int n = cost.size();
    vector<long long> dp(n + 1, LLONG_MAX / 2);
    vector<int> cnt(n + 1, 0);
    dp[0] = 0; cnt[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            long long segCost = 0;
            for (int x = j; x < i; x++) segCost += cost[x];
            long long newCost = dp[j] + segCost + penalty;
            if (newCost < dp[i] || (newCost == dp[i] && cnt[j] + 1 < cnt[i])) {
                dp[i] = newCost;
                cnt[i] = cnt[j] + 1;
            }
        }
    }
    return {dp[n], cnt[n]};
}

long long wqsBinarySearch(vector<int>& cost, int k) {
    long long lo = -1000000000LL, hi = 1000000000LL;
    long long ans = LLONG_MAX;
    while (lo <= hi) {
        long long penalty = lo + (hi - lo) / 2;
        auto [minCost, numGroups] = dpWithPenalty(cost, penalty);
        if (numGroups >= k) {
            ans = minCost - (long long)penalty * k;
            lo = penalty + 1;
        } else {
            hi = penalty - 1;
        }
    }
    return ans;
}

// Brute force for verification: min cost to split arr into exactly k groups
long long bruteForce(vector<int>& cost, int k) {
    int n = cost.size();
    // prefix sums
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + cost[i];

    // dp[i][j] = min cost to partition first j elements into i groups
    vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, LLONG_MAX / 2));
    dp[0][0] = 0;
    for (int g = 1; g <= k; g++) {
        for (int j = g; j <= n; j++) {
            for (int prev = g - 1; prev < j; prev++) {
                if (dp[g - 1][prev] != LLONG_MAX / 2) {
                    long long segCost = pre[j] - pre[prev];
                    dp[g][j] = min(dp[g][j], dp[g - 1][prev] + segCost);
                }
            }
        }
    }
    return dp[k][n];
}

int main() {
    vector<int> cost = {1, 2, 3, 4, 5};
    cout << "Cost array: ";
    for (int x : cost) cout << x << " ";
    cout << "\n";

    for (int k = 1; k <= 5; k++) {
        long long wqs = wqsBinarySearch(cost, k);
        long long brute = bruteForce(cost, k);
        cout << "k=" << k << "  WQS=" << wqs << "  Brute=" << brute
             << (wqs == brute ? "  ✓" : "  ✗") << "\n";
    }

    return 0;
}
