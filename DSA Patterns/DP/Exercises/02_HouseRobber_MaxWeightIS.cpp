/*
=============================================================================
    DP PATTERN 2: HOUSE ROBBER / MAX WEIGHT INDEPENDENT SET
    Category: Linear DP
    State: dp[i] = max(dp[i-1], val[i] + dp[i-2])
=============================================================================
INTUITION:
  Maximize the sum of selected elements such that no two adjacent elements
  are both selected (Independent Set on a path/array).

  GREEDY CHOICE AT EACH HOUSE:
    Either skip house i  -> best is dp[i-1]
    Or rob house i       -> best is val[i] + dp[i-2]
  Take the max of both options.

  House Robber II: houses in a circle.
    Either first house is robbed (can't rob last) or it isn't (can rob last).
    Solve linear robber on [0..n-2] and [1..n-1], take the max.

  TC: O(n)   SC: O(1) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

// House Robber I (linear array)
int robLinear(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    if (n == 1) return nums[0];
    int prev2 = 0, prev1 = 0;
    for (int x : nums) {
        int curr = max(prev1, x + prev2);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// Helper for circular version
int robRange(vector<int>& nums, int lo, int hi) {
    int prev2 = 0, prev1 = 0;
    for (int i = lo; i <= hi; i++) {
        int curr = max(prev1, nums[i] + prev2);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// House Robber II (circular array)
int robCircular(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    // Either include nums[0] (skip nums[n-1]) or skip nums[0]
    return max(robRange(nums, 0, n - 2), robRange(nums, 1, n - 1));
}

int main() {
    vector<int> nums1 = {2, 7, 9, 3, 1};
    cout << "House Robber I  [2,7,9,3,1]:  " << robLinear(nums1) << "\n"; // Expected: 12

    vector<int> nums2 = {1, 2, 3, 1};
    cout << "House Robber II [1,2,3,1]:    " << robCircular(nums2) << "\n"; // Expected: 4

    vector<int> nums3 = {2, 3, 2};
    cout << "House Robber II [2,3,2]:      " << robCircular(nums3) << "\n"; // Expected: 3

    return 0;
}
