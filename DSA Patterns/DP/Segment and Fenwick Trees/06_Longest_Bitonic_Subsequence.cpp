/*
 * Problem:
 * Given array arr[] of N integers (0-indexed),
 * find the length of the Longest Bitonic Subsequence (LBS).
 * A bitonic subsequence first strictly increases then strictly decreases.
 * (Pure increasing or pure decreasing also counts as bitonic)
 *
 * Input:
 * N = 7
 * arr = [0, 8, 4, 12, 2, 10, 6]
 *
 * Output: 5
 * LBS = [0, 4, 12, 10, 6] → increases then decreases ✓
 *
 * Intuition:
 * - LBS[i] = LIS_from_left[i] + LIS_from_right[i] - 1
 *   where:
 *   LIS_from_left[i] = LIS length ending at i (left to right)
 *   LIS_from_right[i] = LIS length ending at i (right to left)
 *                     = LDS length starting at i (left to right)
 * - Compute LIS_left[] using Fenwick MAX tree (left to right)
 * - Compute LIS_right[] using Fenwick MAX tree (right to left)
 * - Answer = max(LIS_left[i] + LIS_right[i] - 1) for all i
 *   (subtract 1 because arr[i] is counted in both)
 *
 * WHY FENWICK:
 * Same LIS computation as Problem 1, just done twice:
 * once forward (LIS ending at i) and once backward (LIS ending at i from right)
 * Both in O(N log N) → total O(N log N)
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - LIS_left[i]: longest strictly increasing subseq ending at index i
 *   Computed left→right using Fenwick MAX on value axis
 * - LIS_right[i]: longest strictly increasing subseq ending at index i
 *   when array is traversed RIGHT→LEFT (= longest decreasing subseq
 *   starting at i when traversed left→right)
 *   Computed right→left using Fenwick MAX on REVERSE value axis
 *   (for strictly decreasing: query [rank+1 .. m] = values > arr[i])
 *   Equivalently: negate values or use reverse rank
 * - LBS[i] = LIS_left[i] + LIS_right[i] - 1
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

    // Query suffix max [i..n]: use trick of querying with reversed index
    // For strictly decreasing (values > current), query [rank+1..m]:
    // Transform: query max in [1..m-r] where r is reversed rank
    int querySuffix(int i) {
        // query [i..n] = query(n) - ... not directly supported
        // Instead handle via reversed coordinate
        return query(n - i + 1);  // reversed index for suffix max
    }
};

int longestBitonicSubseq(vector<int>& arr) {
    int n = arr.size();

    // Coordinate compress
    vector<int> sorted_arr = arr;
    sort(sorted_arr.begin(), sorted_arr.end());
    sorted_arr.erase(unique(sorted_arr.begin(), sorted_arr.end()),
                     sorted_arr.end());
    int m = sorted_arr.size();

    auto getRank = [&](int val) -> int {
        return lower_bound(sorted_arr.begin(),
                           sorted_arr.end(), val)
               - sorted_arr.begin() + 1;
    };

    // Compute LIS_left: LIS length ending at each index (left → right)
    vector<int> lis_left(n);
    {
        FenwickMax bit(m);
        for (int i = 0; i < n; i++) {
            int r = getRank(arr[i]);
            int best = (r > 1) ? bit.query(r - 1) : 0;
            lis_left[i] = best + 1;
            bit.update(r, lis_left[i]);
        }
    }

    // Compute LIS_right: LIS length ending at each index (right → left)
    // = longest strictly decreasing subseq starting at each index
    // Process right→left with SAME Fenwick logic
    // For "strictly decreasing from right": arr[j] < arr[i] for j > i
    // = LIS on reversed array, so traverse right→left and query as usual
    vector<int> lis_right(n);
    {
        FenwickMax bit(m);
        for (int i = n - 1; i >= 0; i--) {
            int r = getRank(arr[i]);
            int best = (r > 1) ? bit.query(r - 1) : 0;
            lis_right[i] = best + 1;
            bit.update(r, lis_right[i]);
        }
    }

    // LBS[i] = lis_left[i] + lis_right[i] - 1
    int ans = 1;
    for (int i = 0; i < n; i++) {
        ans = max(ans, lis_left[i] + lis_right[i] - 1);
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << longestBitonicSubseq(arr) << "\n";

    /*
     * TC: O(N log N)  [two Fenwick passes, each O(N log N)]
     * SC: O(N)
     */
}
