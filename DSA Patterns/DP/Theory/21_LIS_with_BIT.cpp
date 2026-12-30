/*
 * Longest Increasing Subsequence - Optimised with BIT/Segment Tree
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Count total number of LIS
// Uses BIT to query max dp value in range [0, arr[i]-1]
int lisWithBIT(vector<int>& arr) {
    int n = arr.size();
    // Coordinate compress arr
    vector<int> sorted = arr;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    int m = sorted.size();

    auto compress = [&](int x) {
        return lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin() + 1;
    };

    // BIT for range max queries
    vector<int> bit(m + 1, 0);
    auto update = [&](int i, int val) {
        for (; i <= m; i += i & (-i)) bit[i] = max(bit[i], val);
    };
    auto query = [&](int i) {
        int res = 0;
        for (; i > 0; i -= i & (-i)) res = max(res, bit[i]);
        return res;
    };

    int ans = 0;
    for (int x : arr) {
        int cx = compress(x);
        int best = query(cx - 1) + 1;  // max LIS ending before x
        ans = max(ans, best);
        update(cx, best);
    }
    return ans;
}

int main() {
    vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};
    assert(lisWithBIT(a) == 4);
    cout << "Longest Increasing Subsequence: all checks passed\n";
    return 0;
}
