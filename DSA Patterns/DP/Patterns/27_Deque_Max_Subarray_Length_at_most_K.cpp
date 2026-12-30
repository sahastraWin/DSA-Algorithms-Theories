#include <bits/stdc++.h>
using namespace std;

vector<int> slidingWindowDP(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> dp(n);

    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];

    // Deque holds indices j with INCREASING prefix[j], so the front is the minimum
    deque<int> monoDeque;

    for (int i = 0; i < n; i++) {
        // Add candidate start j = i (subarray starting at i)
        while (!monoDeque.empty() && prefix[monoDeque.back()] >= prefix[i]) {
            monoDeque.pop_back();
        }
        monoDeque.push_back(i);

        // Drop starts that would make the length exceed k
        while (monoDeque.front() < i - k + 1) {
            monoDeque.pop_front();
        }

        dp[i] = prefix[i + 1] - prefix[monoDeque.front()];
    }
    return dp;
}

int main() {
    vector<int> nums = {4, -1, 2, -10, 5, 3};
    vector<int> dp = slidingWindowDP(nums, 2);
    for (int value : dp) cout << value << " ";
    cout << "\n"; // 4 3 2 -8 5 8
    return 0;
}

/*
🧠 INTUITION:
To maximize prefix[i+1] - prefix[j] we want the SMALLEST prefix[j] in the
window. A monotonic deque keeps candidates sorted so the minimum is always at
the front, and each index enters and leaves at most once.

⏱️ TC / SC:
Time O(n), Space O(n)
*/
