/*
=============================================================================
    DP PATTERN 1: FIBONACCI / CLIMBING STAIRS
    Category: Linear DP
    State: dp[i] = dp[i-1] + dp[i-2]
=============================================================================
INTUITION:
  Count the number of ways to reach state i, where you can come from
  i-1 or i-2 steps back. This is the classic 1D recurrence.

  For Climbing Stairs: you can take 1 or 2 steps. Ways to reach step i
  = ways from step i-1 (take 1 step) + ways from step i-2 (take 2 steps).

  TC: O(n)   SC: O(1) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

// Climbing Stairs: count ways to reach step n
int climbStairs(int n) {
    if (n <= 1) return 1;
    int prev2 = 1, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// Fibonacci number (0-indexed)
long long fibonacci(int n) {
    if (n <= 1) return n;
    long long prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// Generalized: k-step climbing (can take 1..k steps at a time)
int climbStairsK(int n, int k) {
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= k && j <= i; j++)
            dp[i] += dp[i - j];
    return dp[n];
}

int main() {
    cout << "Climbing Stairs:\n";
    for (int i = 1; i <= 6; i++)
        cout << "  n=" << i << " -> " << climbStairs(i) << " ways\n";

    cout << "\nFibonacci:\n";
    for (int i = 0; i <= 8; i++)
        cout << "  F(" << i << ") = " << fibonacci(i) << "\n";

    cout << "\nClimbing Stairs (k=3 steps allowed):\n";
    for (int i = 1; i <= 6; i++)
        cout << "  n=" << i << " -> " << climbStairsK(i, 3) << " ways\n";

    return 0;
}
