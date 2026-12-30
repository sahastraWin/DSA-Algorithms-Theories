/*
 * Problem: Given array arr[] of N integers, find the length of the
 * Longest Increasing Subsequence (strictly increasing).
 *
 * Input:
 * N = 8
 * arr = [10, 9, 2, 5, 3, 7, 101, 18]
 *
 * Output: 4
 * LIS = [2, 3, 7, 101] or [2, 5, 7, 101]
 *
 * Intuition (O(N^2) DP):
 * - dp[i] = length of LIS ENDING at index i (arr[i] is last element)
 * - Base: dp[i] = 1 for all i (every element alone is LIS of length 1)
 * - Transition: for each j < i, if arr[j] < arr[i]:
 *   arr[i] can extend the LIS ending at j
 *   dp[i] = max(dp[i], dp[j] + 1)
 * - Answer: max(dp[i]) over all i
 *
 * HOW TO THINK:
 * "For each position i, what is the best LIS I can form
 *  if I MUST include arr[i] as the last element?"
 * Look back at all j < i where arr[j] < arr[i]
 * and take the best one.
 *
 * TC: O(N^2)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

int lisDP(vector<int>& arr) {
    int n = arr.size();
    vector<int> dp(n, 1);  // every element alone = LIS of 1

    int ans = 1;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i]) {
                // arr[i] extends LIS ending at j
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << lisDP(arr) << "\n";

    /*
     * TC: O(N^2)
     * SC: O(N)
     */
}
