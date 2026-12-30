#include <bits/stdc++.h>
using namespace std;

// O(n^2) — understand this first
int lengthOfLIS_n2(vector<int>& nums) {
    int n = nums.size();

    // dp[i] = length of LIS ending at index i
    vector<int> dp(n, 1);

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
    }
    return *max_element(dp.begin(), dp.end());
}

// O(n log n) — patience sorting
int lengthOfLIS(vector<int>& nums) {
    // tails[i] = smallest tail of all increasing subsequences of length i+1
    vector<int> tails;

    for (int value : nums) {
        auto position = lower_bound(tails.begin(), tails.end(), value);

        if (position == tails.end()) {
            tails.push_back(value);   // extends the longest subsequence
        } else {
            *position = value;        // keep the tail as small as possible
        }
    }
    return tails.size();
}

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << lengthOfLIS_n2(nums) << "\n"; // 4
    cout << lengthOfLIS(nums) << "\n";    // 4
    return 0;
}

/*
🧠 INTUITION:
O(n^2): dp[i] asks "what is the best chain ending exactly at i?" -> try
extending every smaller earlier element.
O(n log n): a smaller tail is always better for future extension, so for
each length keep only the smallest possible tail. tails stays sorted, so
lower_bound finds where the new value belongs. Note that tails is NOT the
actual LIS, only its correct length.

⏱️ TC / SC:
O(n^2) version  : Time O(n^2),    Space O(n)
O(n log n) one  : Time O(n log n), Space O(n)
*/
