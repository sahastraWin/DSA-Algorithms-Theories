/*
 * DP with Monotonic Deque - Sliding Window DP
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Max sum subarray of length at most k — sliding window DP
int maxSumAtMostK(vector<int>& arr, int k) {
    int n = arr.size();
    // prefix[i] = arr[0] + arr[1] + ... + arr[i-1]
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];

    // dp[i] = max prefix[i] - prefix[j] for j in [i-k, i]
    deque<int> dq;  // monotone increasing deque of prefix values (indices)
    long long ans = LLONG_MIN;

    for (int i = 1; i <= n; i++) {
        // Remove indices out of window
        while (!dq.empty() && dq.front() < i - k) dq.pop_front();

        // Best answer using front of deque
        if (!dq.empty())
            ans = max(ans, prefix[i] - prefix[dq.front()]);

        // Maintain increasing deque of prefix values
        while (!dq.empty() && prefix[dq.back()] >= prefix[i]) dq.pop_back();
        dq.push_back(i);
    }
    return (int)ans;
}

int main() {
    vector<int> a = {1, -2, 3, 4, -1, 5};
    assert(maxSumAtMostK(a, 2) == 7);
    cout << "DP with Monotonic Deque: all checks passed\n";
    return 0;
}
