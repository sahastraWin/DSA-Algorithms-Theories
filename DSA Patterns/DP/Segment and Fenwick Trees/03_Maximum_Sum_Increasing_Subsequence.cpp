/*
 * Problem:
 * Given array arr[] of N integers (0-indexed),
 * find the maximum sum of a strictly increasing subsequence.
 *
 * Input:
 * N = 6
 * arr = [1, 101, 2, 3, 100, 4]
 *
 * Output: 106
 * Subsequence [1, 2, 3, 100] → sum = 106
 *
 * Intuition:
 * - dp[i] = maximum sum of increasing subsequence ENDING at arr[i]
 * - dp[i] = arr[i] + max(dp[j]) for all j < i where arr[j] < arr[i]
 *   (arr[i] contributes its own value, extend best previous IS)
 * - Naive: O(N^2) — find max dp[j] for arr[j] < arr[i]
 * - With Fenwick MAX tree on VALUE axis:
 *   query prefix max [1, rank[i]-1] = max dp[j] where arr[j] < arr[i]
 *   dp[i] = query_result + arr[i]
 *   update position rank[i] with dp[i]
 * - Answer = max dp[i] over all i
 *
 * KEY DIFFERENCE from LIS:
 * LIS: dp[i] = max count → update with count value
 * MSIS: dp[i] = max sum → update with sum value
 * Same Fenwick MAX structure, different dp meaning
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i] = max sum of strictly increasing subseq ending at arr[i]
 * - dp[i] = arr[i] + max(dp[j]) for j < i, arr[j] < arr[i]
 *   base: if no valid j exists, dp[i] = arr[i]
 * - Fenwick MAX tree: stores dp values indexed by compressed arr value
 * - For arr[i], query max in [1..rank[i]-1]:
 *   returns max dp[j] for all previously processed j with arr[j] < arr[i]
 * - Can handle negative values too (use -INF as "not found" sentinel)
 */

struct FenwickMax {
    int n;
    vector<long long> tree;
    FenwickMax(int n) : n(n), tree(n + 2, LLONG_MIN / 2) {}

    void update(int i, long long v) {
        for (; i <= n; i += i & (-i))
            tree[i] = max(tree[i], v);
    }

    long long query(int i) {
        long long res = LLONG_MIN / 2;
        for (; i > 0; i -= i & (-i))
            res = max(res, tree[i]);
        return res;
    }
};

long long maxSumIS(vector<int>& arr) {
    int n = arr.size();

    // Coordinate compress
    vector<int> sorted_arr = arr;
    sort(sorted_arr.begin(), sorted_arr.end());
    sorted_arr.erase(unique(sorted_arr.begin(), sorted_arr.end()),
                     sorted_arr.end());
    int m = sorted_arr.size();

    vector<int> rank_arr(n);
    for (int i = 0; i < n; i++) {
        rank_arr[i] = lower_bound(sorted_arr.begin(),
                                   sorted_arr.end(), arr[i])
                      - sorted_arr.begin() + 1;
    }

    FenwickMax bit(m);
    long long ans = LLONG_MIN;

    for (int i = 0; i < n; i++) {
        int r = rank_arr[i];

        // Max dp[j] for arr[j] strictly less than arr[i]
        long long prev = (r > 1) ? bit.query(r - 1) : LLONG_MIN / 2;

        // dp[i]: extend best previous IS, or start fresh
        long long dp_i = arr[i];
        if (prev != LLONG_MIN / 2) dp_i = max(dp_i, prev + arr[i]);

        bit.update(r, dp_i);
        ans = max(ans, dp_i);
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << maxSumIS(arr) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
