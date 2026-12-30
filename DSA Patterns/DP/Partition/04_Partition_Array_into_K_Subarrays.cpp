/*
 * Problem: Given array arr[] of N integers and integer K,
 * partition array into exactly K contiguous subarrays.
 * Minimize the maximum sum among all K subarrays.
 *
 * Input:
 * N=5, K=3
 * arr = [1, 2, 3, 4, 5]
 *
 * Output: 6
 * Partitions: [1,2,3] | [4] | [5] → max=6
 *          or [1,2] | [3,4] | [5] → max=7
 *          or [1] | [2,3] | [4,5] → max=9
 * Best: [1,2,3]|[4]|[5] → max=6 ✓
 *
 * Intuition (DP approach):
 * - dp[i][k] = minimum of the maximum sum when splitting
 *   first i elements into exactly k parts
 * - Base: dp[i][1] = sum(arr[0..i-1]) (one part = entire prefix)
 * - Transition: for each split point j < i:
 *   dp[i][k] = min over j of max(dp[j][k-1], sum(arr[j..i-1]))
 *   → left part: first j elements in k-1 parts (dp[j][k-1])
 *   → right part: elements j..i-1 in ONE part (sum = prefix[i]-prefix[j])
 *   → take max of both (we want to minimize this max)
 * - Answer: dp[N][K]
 *
 * ALTERNATIVE (Binary Search on answer):
 * Binary search on the answer X (max allowed sum).
 * Check: can we partition into ≤ K parts each with sum ≤ X?
 * Greedy check: greedily extend each part as far as possible.
 * TC: O(N log(sum)) — often faster in practice
 *
 * TC (DP): O(N^2 * K)
 * SC (DP): O(N * K)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int dp[505][105];   // dp[i][k] = min-max-sum for first i elements in k parts
int prefix[505];
int n, K;

int partitionMinMaxSum(vector<int>& arr) {
    /*
     * Intuition:
     * - dp[i][k] = min possible value of (max subarray sum)
     *   when splitting arr[0..i-1] into exactly k parts
     * - For each split: last part = arr[j..i-1] for some j
     *   Previous parts: dp[j][k-1]
     *   Max of this split = max(dp[j][k-1], sum(j..i-1))
     * - We minimize this max over all valid j
     * - Base case: dp[i][1] = prefix[i] (only one part: whole prefix)
     */
    n = arr.size();
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i+1] = prefix[i] + arr[i];

    // Initialize all to INF
    for (int i = 0; i <= n; i++)
        for (int k = 0; k <= K; k++)
            dp[i][k] = INF;

    // Base: dp[i][1] = sum of first i elements
    for (int i = 1; i <= n; i++) dp[i][1] = prefix[i];

    // Fill dp
    for (int k = 2; k <= K; k++) {
        for (int i = k; i <= n; i++) {  // need at least k elements for k parts
            for (int j = k - 1; j < i; j++) {
                // Left: first j elements in k-1 parts
                // Right: elements j..i-1 in one part
                int rightSum = prefix[i] - prefix[j];
                int cost = max(dp[j][k-1], rightSum);
                dp[i][k] = min(dp[i][k], cost);
            }
        }
    }
    return dp[n][K];
}

// Binary Search approach (O(N log Sum))
bool canPartition(vector<int>& arr, int K, long long maxSum) {
    int parts = 1;
    long long curSum = 0;
    for (int x : arr) {
        if (x > maxSum) return false;  // single element exceeds limit
        if (curSum + x > maxSum) {
            parts++;
            curSum = x;
        } else {
            curSum += x;
        }
    }
    return parts <= K;
}

long long partitionBinarySearch(vector<int>& arr, int K) {
    long long lo = *max_element(arr.begin(), arr.end());
    long long hi = 0;
    for (int x : arr) hi += x;

    long long ans = hi;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (canPartition(arr, K, mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

int main() {
    cin >> n >> K;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << partitionMinMaxSum(arr) << "\n";
    cout << partitionBinarySearch(arr, K) << "\n";

    /*
     * TC (DP): O(N^2 * K)
     * SC (DP): O(N * K)
     * TC (BS): O(N * log(Sum))
     * SC (BS): O(1)
     */
}
