/*
 * Problem:
 * Given array arr[] of N integers (0-indexed),
 * find the length of the Longest Increasing Subsequence (LIS).
 * Use Fenwick Tree to achieve O(N log N).
 *
 * Input:
 * N = 8
 * arr = [10, 9, 2, 5, 3, 7, 101, 18]
 *
 * Output: 4
 * LIS = [2, 3, 7, 101] or [2, 5, 7, 101]
 *
 * Intuition:
 * - dp[i] = length of LIS ending at index i
 * - Naive: dp[i] = 1 + max(dp[j]) for all j < i where arr[j] < arr[i]
 *   This is O(N^2)
 * - KEY OBSERVATION:
 *   "max dp[j] for all j < i where arr[j] < arr[i]"
 *   = max dp value among all elements with VALUE < arr[i]
 *     that have been processed so far
 * - If we MAP values to positions (coordinate compress),
 *   this becomes: prefix max query on [1, arr[i]-1]
 * - Use Fenwick MAX tree indexed by VALUE:
 *   → Query: max dp in [1, arr[i]-1]  → gives best LIS length before arr[i]
 *   → Update: set position arr[i] = dp[i]
 * - Process elements left to right (ensures j < i)
 * - Coordinate compress since values can be large
 *
 * WHY FENWICK WORKS:
 * Elements processed in ORDER i=0,1,...,N-1 (left to right)
 * Fenwick tree at time i contains dp[j] at position arr[j]
 * for all j < i already processed
 * Query prefix max [1..arr[i]-1] = max dp[j] where arr[j] < arr[i]
 * This is EXACTLY what we need!
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Coordinate compress arr[] to range [1..N]
 * - Process left to right:
 *   For arr[i], query Fenwick for max dp in [1..rank[i]-1]
 *   (max LIS length among all values STRICTLY LESS than arr[i])
 *   dp[i] = query result + 1
 *   Update Fenwick at rank[i] with dp[i]
 * - Answer = max dp[i]
 *
 * Coordinate compression:
 * - Sort unique values, assign rank 1,2,...,M
 * - rank[i] = position of arr[i] in sorted unique array
 * - This maps values to [1..M] for Fenwick indexing
 */

struct FenwickMax {
    int n;
    vector<int> tree;
    FenwickMax(int n) : n(n), tree(n + 2, 0) {}

    void update(int i, int v) {
        for (; i <= n; i += i & (-i))
            tree[i] = max(tree[i], v);
    }

    int query(int i) {
        int res = 0;
        for (; i > 0; i -= i & (-i))
            res = max(res, tree[i]);
        return res;
    }
};

int lisNlogN(vector<int>& arr) {
    int n = arr.size();

    // Step 1: Coordinate compress
    vector<int> sorted_arr = arr;
    sort(sorted_arr.begin(), sorted_arr.end());
    sorted_arr.erase(unique(sorted_arr.begin(), sorted_arr.end()),
                     sorted_arr.end());
    int m = sorted_arr.size();

    // rank[i] = 1-indexed compressed rank of arr[i]
    vector<int> rank_arr(n);
    for (int i = 0; i < n; i++) {
        rank_arr[i] = lower_bound(sorted_arr.begin(),
                                   sorted_arr.end(), arr[i])
                      - sorted_arr.begin() + 1;  // 1-indexed
    }

    // Step 2: DP with Fenwick MAX tree
    FenwickMax bit(m);
    int ans = 0;

    for (int i = 0; i < n; i++) {
        int r = rank_arr[i];

        // Query: max LIS length for values strictly less than arr[i]
        // = prefix max in [1, r-1]
        int best = (r > 1) ? bit.query(r - 1) : 0;
        int dp_i = best + 1;

        // Update: set position r to dp_i
        bit.update(r, dp_i);

        ans = max(ans, dp_i);
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << lisNlogN(arr) << "\n";

    /*
     * TC: O(N log N)  [N queries + N updates, each O(log N)]
     * SC: O(N)        [Fenwick tree + compressed ranks]
     */
}
