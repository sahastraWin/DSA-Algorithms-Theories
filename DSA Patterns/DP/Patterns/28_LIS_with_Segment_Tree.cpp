#include <bits/stdc++.h>
using namespace std;

vector<int> seg;

int query(int node, int low, int high, int left, int right) {
    if (right < low || high < left) return 0;
    if (left <= low && high <= right) return seg[node];
    int mid = (low + high) / 2;
    return max(query(2 * node, low, mid, left, right),
               query(2 * node + 1, mid + 1, high, left, right));
}

void update(int node, int low, int high, int position, int newValue) {
    if (low == high) {
        seg[node] = max(seg[node], newValue);
        return;
    }
    int mid = (low + high) / 2;
    if (position <= mid) update(2 * node, low, mid, position, newValue);
    else update(2 * node + 1, mid + 1, high, position, newValue);
    seg[node] = max(seg[2 * node], seg[2 * node + 1]);
}

int lisSegTree(vector<int>& nums) {
    int n = nums.size();

    // Coordinate compression
    vector<int> sortedValues = nums;
    sort(sortedValues.begin(), sortedValues.end());
    sortedValues.erase(unique(sortedValues.begin(), sortedValues.end()), sortedValues.end());
    int distinctCount = sortedValues.size();

    seg.assign(4 * distinctCount, 0);

    int answer = 0;
    for (int i = 0; i < n; i++) {
        int position = lower_bound(sortedValues.begin(), sortedValues.end(), nums[i])
                       - sortedValues.begin();

        // dp[i] = 1 + max dp[j] over all earlier values strictly smaller than nums[i]
        int best = (position > 0) ? query(1, 0, distinctCount - 1, 0, position - 1) : 0;
        int dpValue = best + 1;

        answer = max(answer, dpValue);
        update(1, 0, distinctCount - 1, position, dpValue);
    }
    return answer;
}

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << lisSegTree(nums) << "\n"; // 4
    return 0;
}

/*
🧠 INTUITION:
The condition nums[j] < nums[i] picks a prefix of the value axis. Store at each
value the best LIS ending there, then a range-max query over smaller values
answers the transition in O(log n).

⏱️ TC / SC:
Time O(n log n), Space O(n)
*/
