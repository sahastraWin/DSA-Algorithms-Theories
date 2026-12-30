/*
=============================================================================
    DP PATTERN 3: LONGEST INCREASING SUBSEQUENCE (LIS)
    Category: Linear DP
    State: dp[i] = length of LIS ending at index i
=============================================================================
INTUITION:
  Find the length of the longest strictly increasing subsequence.

  DP APPROACH (O(n^2)):
    dp[i] = max(dp[j] + 1) for all j < i where nums[j] < nums[i].
    Base: dp[i] = 1 (each element is a subsequence by itself).

  BINARY SEARCH APPROACH (O(n log n)):
    Maintain a "tails" array where tails[k] = smallest tail element
    of all increasing subsequences of length k+1 seen so far.
    For each element, binary search for its position in tails.
    - If it extends the longest: append.
    - Else: replace the first tail >= current element.
    Length of tails = length of LIS.

  TC: O(n^2) DP,  O(n log n) binary search
  SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

// O(n^2) DP — also returns the actual LIS
int lisDP(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 1);
    int maxLen = 1;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (nums[j] < nums[i])
                dp[i] = max(dp[i], dp[j] + 1);
        maxLen = max(maxLen, dp[i]);
    }
    return maxLen;
}

// O(n log n) Binary Search approach
int lisBinarySearch(vector<int>& nums) {
    vector<int> tails; // tails[i] = smallest tail of IS of length i+1
    for (int x : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else                   *it = x;
    }
    return tails.size();
}

// Reconstruct the actual LIS (O(n^2))
vector<int> reconstructLIS(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 1), parent(n, -1);
    int maxLen = 1, maxIdx = 0;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
                parent[i] = j;
            }
        }
        if (dp[i] > maxLen) { maxLen = dp[i]; maxIdx = i; }
    }
    vector<int> lis;
    for (int i = maxIdx; i != -1; i = parent[i])
        lis.push_back(nums[i]);
    reverse(lis.begin(), lis.end());
    return lis;
}

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};

    cout << "Array: [10, 9, 2, 5, 3, 7, 101, 18]\n";
    cout << "LIS length (DP):           " << lisDP(nums) << "\n";           // Expected: 4
    cout << "LIS length (Binary Search):" << lisBinarySearch(nums) << "\n"; // Expected: 4

    auto lis = reconstructLIS(nums);
    cout << "One valid LIS: ";
    for (int x : lis) cout << x << " ";
    cout << "\n"; // e.g., 2 5 7 101

    return 0;
}
