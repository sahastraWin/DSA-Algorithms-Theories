#include <bits/stdc++.h>
using namespace std;

bool canPartition(vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if (total % 2 != 0) return false;

    int target = total / 2;

    // dp[w] = true if some subset sums to w
    vector<bool> dp(target + 1, false);
    dp[0] = true; // the empty subset

    for (int number : nums) {
        for (int w = target; w >= number; w--) {
            dp[w] = dp[w] || dp[w - number];
        }
    }
    return dp[target];
}

int main() {
    vector<int> nums = {1, 5, 11, 5};
    cout << (canPartition(nums) ? "true" : "false") << "\n"; // true
    return 0;
}

/*
🧠 INTUITION:
Two equal halves exist iff one subset reaches exactly total/2. An odd total can
never split evenly. Reverse traversal keeps each number to a single use.

⏱️ TC / SC:
Time O(n * sum/2), Space O(sum/2)
*/
