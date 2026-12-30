#include <bits/stdc++.h>
using namespace std;

int rob(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];

    // prevTwo = best up to i-2, prevOne = best up to i-1
    int prevTwo = nums[0];
    int prevOne = max(nums[0], nums[1]);

    for (int i = 2; i < n; i++) {
        int current = max(prevOne, prevTwo + nums[i]);
        prevTwo = prevOne;
        prevOne = current;
    }
    return prevOne;
}

int main() {
    vector<int> nums = {2, 7, 9, 3, 1};
    cout << rob(nums) << "\n"; // 12 (2 + 9 + 1)
    return 0;
}

/*
🧠 INTUITION:
Rob house i -> you gain nums[i] but must have skipped house i-1, so the
previous contribution is dp[i-2]. Skip house i -> carry forward dp[i-1].
Take the better of the two choices at every house.

⏱️ TC / SC:
Time O(n), Space O(1)
*/
