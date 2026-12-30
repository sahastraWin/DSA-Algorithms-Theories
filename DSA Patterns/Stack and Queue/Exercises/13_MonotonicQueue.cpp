/*
=============================================================================
QUESTION:
    Using a Monotonic Queue (deque), solve:
    1. Sliding Window Maximum — max in every window of size k, O(n)
    2. Sliding Window Minimum — min in every window of size k, O(n)
    3. Shortest Subarray with Sum >= k (using monotonic deque on prefix sums)
    4. Constrained Subsequence Sum (DP optimized with monotonic queue)

INTUITION:
    MONOTONIC QUEUE:
      A deque where elements are maintained in SORTED ORDER (mono-increasing
      or mono-decreasing) at all times.
      It supports O(1) peek at the optimal element AND O(1) removal of
      out-of-window elements from the front.

    SLIDING WINDOW MAXIMUM (decreasing deque):
      Deque stores indices; arr values at those indices are DECREASING.
      For each new element at index i:
        1. FRONT CLEANUP: pop front while front index < i - k + 1 (out of window).
        2. BACK CLEANUP:  pop back  while arr[back] <= arr[i] (new element is better).
        3. PUSH i to back.
        4. If i >= k-1: deque.front() is the maximum of the current window.

      WHY BACK CLEANUP WORKS:
        If arr[j] <= arr[i] and j < i, then arr[j] will never be the maximum
        of any future window (arr[i] exists in the same window and is larger,
        and arr[i] will stay in the window longer). So arr[j] is USELESS.

    SHORTEST SUBARRAY WITH SUM >= k:
      Build prefix sum P[0..n].
      We want the smallest (i - j) where P[i] - P[j] >= k and i > j.
      Use a monotonic INCREASING deque of indices for the j candidates.
      For each i: pop front while P[i] - P[front] >= k (update answer, pop).
      Then add i to back only if P[i] >= P[back] (maintain increasing).

TC: Sliding window max/min → O(n) total, O(1) amortized per element
    Shortest subarray → O(n)
SC: O(k) deque
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 1. Sliding Window Maximum (monotonic decreasing deque)
vector<int> slidingWindowMax(vector<int>& nums, int k) {
    int n = nums.size();
    deque<int> dq;   // stores indices; values are DECREASING
    vector<int> result;

    for (int i = 0; i < n; i++) {
        // Remove out-of-window index from front
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();
        // Remove indices whose values are <= nums[i] from back
        while (!dq.empty() && nums[dq.back()] <= nums[i])
            dq.pop_back();
        dq.push_back(i);
        // Front is the maximum of current window
        if (i >= k - 1)
            result.push_back(nums[dq.front()]);
    }
    return result;
}

// 2. Sliding Window Minimum (monotonic increasing deque)
vector<int> slidingWindowMin(vector<int>& nums, int k) {
    int n = nums.size();
    deque<int> dq;   // values are INCREASING
    vector<int> result;

    for (int i = 0; i < n; i++) {
        while (!dq.empty() && dq.front() < i - k + 1)
            dq.pop_front();
        while (!dq.empty() && nums[dq.back()] >= nums[i])
            dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1)
            result.push_back(nums[dq.front()]);
    }
    return result;
}

// 3. Shortest Subarray with Sum >= k
int shortestSubarrayWithSumK(vector<int>& nums, int k) {
    int n = nums.size();
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];

    deque<int> dq;   // monotonic increasing deque of prefix sum indices
    int ans = INT_MAX;

    for (int i = 0; i <= n; i++) {
        // While front satisfies sum >= k, record answer and pop
        while (!dq.empty() && prefix[i] - prefix[dq.front()] >= k) {
            ans = min(ans, i - dq.front());
            dq.pop_front();
        }
        // Maintain increasing deque (pop back if prefix[back] >= prefix[i])
        while (!dq.empty() && prefix[dq.back()] >= prefix[i])
            dq.pop_back();
        dq.push_back(i);
    }
    return (ans == INT_MAX) ? -1 : ans;
}

// 4. Constrained Subsequence Sum
// dp[i] = max sum of subsequence ending at i where no two chosen elements
// are more than k indices apart.
// dp[i] = nums[i] + max(0, max(dp[j]) for j in [i-k..i-1])
// Use monotonic decreasing deque on dp values
int constrainedSubsequenceSum(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> dp(n);
    deque<int> dq;   // stores indices; dp values are DECREASING
    int ans = nums[0];

    for (int i = 0; i < n; i++) {
        // Remove out-of-window from front
        while (!dq.empty() && dq.front() < i - k)
            dq.pop_front();
        // dp[i] = nums[i] + max(0, best dp in window)
        dp[i] = nums[i] + (dq.empty() ? 0 : max(0, dp[dq.front()]));
        ans = max(ans, dp[i]);
        // Maintain decreasing deque on dp values
        while (!dq.empty() && dp[dq.back()] <= dp[i])
            dq.pop_back();
        dq.push_back(i);
    }
    return ans;
}

void printVec(const string& name, vector<int>& v) {
    cout << "  " << name << ": ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

int main() {
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    cout << "Array: ";
    for (int x : nums) cout << x << " ";
    cout << "\n\n";

    cout << "=== Sliding Window Maximum ===\n";
    for (int k = 1; k <= 4; k++) {
        auto res = slidingWindowMax(nums, k);
        cout << "  k=" << k << ": "; for (int x : res) cout << x << " "; cout << "\n";
    }
    // k=3: 3 3 5 5 6 7

    cout << "\n=== Sliding Window Minimum ===\n";
    for (int k = 1; k <= 4; k++) {
        auto res = slidingWindowMin(nums, k);
        cout << "  k=" << k << ": "; for (int x : res) cout << x << " "; cout << "\n";
    }
    // k=3: -1 -3 -3 -3 3 3

    cout << "\n=== Shortest Subarray with Sum >= k ===\n";
    vector<int> a1 = {1};         cout << "  {1}, k=1: " << shortestSubarrayWithSumK(a1, 1) << "\n"; // 1
    vector<int> a2 = {1,2};       cout << "  {1,2}, k=4: " << shortestSubarrayWithSumK(a2, 4) << "\n"; // -1
    vector<int> a3 = {2,-1,2};    cout << "  {2,-1,2}, k=3: " << shortestSubarrayWithSumK(a3, 3) << "\n"; // 3
    vector<int> a4 = {84,-37,32,40,95}; cout << "  {84,-37,32,40,95}, k=167: " << shortestSubarrayWithSumK(a4, 167) << "\n"; // 3

    cout << "\n=== Constrained Subsequence Sum ===\n";
    vector<int> c1 = {10,2,-10,5,20};
    cout << "  {10,2,-10,5,20}, k=2: " << constrainedSubsequenceSum(c1, 2) << "\n"; // 37
    vector<int> c2 = {-1,-2,-3};
    cout << "  {-1,-2,-3}, k=1: " << constrainedSubsequenceSum(c2, 1) << "\n"; // -1

    return 0;
}
