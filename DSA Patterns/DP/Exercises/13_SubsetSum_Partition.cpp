/*
=============================================================================
    DP PATTERN 13: SUBSET SUM / PARTITION
    Category: Knapsack Variants
    State: dp[sum] (Boolean) — can we form 'sum' using elements?
=============================================================================
INTUITION:
  Determine if a subset of given integers can sum to a target.

  RECURRENCE (0/1 style):
    dp[0] = true (empty subset sums to 0)
    For each element x, traverse sum from target down to x:
      dp[s] |= dp[s - x]

  EQUAL PARTITION:
    Split array into two equal-sum halves.
    Feasible only if total sum is even.
    Then: subset sum with target = total/2.

  COUNT OF SUBSETS WITH GIVEN SUM:
    Same DP but count instead of boolean.

  TC: O(n * target)   SC: O(target)
*/

#include <bits/stdc++.h>
using namespace std;

// Can we form exactly 'target' sum?
bool subsetSum(vector<int>& nums, int target) {
    vector<bool> dp(target + 1, false);
    dp[0] = true;
    for (int x : nums)
        for (int s = target; s >= x; s--)
            dp[s] = dp[s] || dp[s - x];
    return dp[target];
}

// Equal partition: split array into two equal-sum subsets
bool canPartition(vector<int>& nums) {
    int total = 0;
    for (int x : nums) total += x;
    if (total % 2 != 0) return false;
    return subsetSum(nums, total / 2);
}

// Count subsets with given sum
int countSubsets(vector<int>& nums, int target) {
    vector<long long> dp(target + 1, 0);
    dp[0] = 1;
    for (int x : nums)
        for (int s = target; s >= x; s--)
            dp[s] += dp[s - x];
    return dp[target];
}

// Minimum absolute difference partition
int minPartitionDiff(vector<int>& nums) {
    int total = 0;
    for (int x : nums) total += x;
    int half = total / 2;
    vector<bool> dp(half + 1, false);
    dp[0] = true;
    for (int x : nums)
        for (int s = half; s >= x; s--)
            dp[s] = dp[s] || dp[s - x];
    // Find largest s <= half such that dp[s] is true
    for (int s = half; s >= 0; s--)
        if (dp[s]) return total - 2 * s;
    return total; // fallback
}

int main() {
    cout << "Subset Sum:\n";
    vector<int> nums1 = {3, 34, 4, 12, 5, 2};
    cout << "  {3,34,4,12,5,2} target=9:  " << boolalpha << subsetSum(nums1, 9)  << "\n"; // true
    cout << "  {3,34,4,12,5,2} target=30: " << subsetSum(nums1, 30) << "\n";              // false

    cout << "\nEqual Partition:\n";
    vector<int> nums2 = {1, 5, 11, 5};
    cout << "  {1,5,11,5}: " << canPartition(nums2) << "\n"; // true (1+5+5=11)
    vector<int> nums3 = {1, 2, 3, 5};
    cout << "  {1,2,3,5}: " << canPartition(nums3) << "\n";  // false

    cout << "\nCount Subsets with Sum:\n";
    vector<int> nums4 = {1, 1, 2, 3};
    cout << "  {1,1,2,3} sum=3: " << countSubsets(nums4, 3) << "\n"; // Expected: 3

    cout << "\nMin Partition Difference:\n";
    vector<int> nums5 = {1, 6, 11, 5};
    cout << "  {1,6,11,5}: " << minPartitionDiff(nums5) << "\n"; // Expected: 1

    return 0;
}
