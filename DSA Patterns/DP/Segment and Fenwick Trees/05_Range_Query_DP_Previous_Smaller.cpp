/*
 * Problem:
 * Given array arr[] of N integers (0-indexed) and Q queries.
 * Each query: given range [l, r], find the maximum value of:
 * dp[i] = arr[i] + max(arr[j]) for all j in [l, i-1] where arr[j] <= arr[i]
 * for all i in [l, r].
 *
 * A cleaner formulation:
 * Given array arr[] of N integers.
 * Compute for each index i:
 * f(i) = arr[i] * (max element in arr[0..i-1] that is < arr[i])
 * If no such element exists, f(i) = 0.
 * Find sum of f(i) for all i.
 *
 * CLEANER PROBLEM (standard interview problem):
 * Given array arr[] of N integers.
 * For each i, find the maximum arr[j] such that j < i and arr[j] < arr[i].
 * This is the "previous smaller maximum" problem.
 *
 * Use a Segment Tree to answer:
 * "maximum value in arr[0..i-1] that is strictly less than arr[i]"
 * by querying the segment tree on the VALUE axis (coordinate compressed).
 *
 * Input:
 * N = 5
 * arr = [3, 1, 4, 1, 5]
 *
 * Output: prevSmaller = [-1, -1, 3, -1, 4]
 * (for each i, max arr[j] < arr[i] and j < i)
 *
 * Intuition:
 * - Segment tree indexed by VALUE (coordinate compressed)
 * - Stores: maximum index seen so far for each value
 *   OR just the value itself (for "max value less than X")
 * - For arr[i], query max value in range [1, rank[i]-1]
 *   = max element seen so far with value < arr[i]
 * - Update: insert arr[i] at its rank position
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - We want: for each arr[i], find max(arr[j]) for j<i and arr[j]<arr[i]
 * - Map values to positions using coordinate compression
 * - Segment tree on VALUE axis stores: "has this value been seen?"
 *   and supports range max query
 * - For arr[i] with compressed rank r:
 *   query max in [1..r-1] = max element seen before i with value < arr[i]
 * - Then insert arr[i]: update position r with value arr[i]
 */

struct SegTreeMax {
    int n;
    vector<int> tree;

    SegTreeMax(int n) : n(n), tree(4 * n, 0) {}

    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            tree[node] = max(tree[node], val);
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid) update(2*node, start, mid, idx, val);
        else update(2*node+1, mid+1, end, idx, val);
        tree[node] = max(tree[2*node], tree[2*node+1]);
    }

    int query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return max(query(2*node, start, mid, l, r),
                   query(2*node+1, mid+1, end, l, r));
    }

    void update(int idx, int val) { update(1, 1, n, idx, val); }
    int query(int l, int r) {
        if (l > r) return 0;
        return query(1, 1, n, l, r);
    }
};

vector<int> prevSmallerMax(vector<int>& arr) {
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

    SegTreeMax seg(m);
    vector<int> result(n);

    for (int i = 0; i < n; i++) {
        int r = rank_arr[i];

        // Query max value seen so far with value < arr[i]
        int maxPrev = (r > 1) ? seg.query(1, r - 1) : 0;
        result[i] = (maxPrev == 0) ? -1 : maxPrev;

        // Insert arr[i]
        seg.update(r, arr[i]);
    }
    return result;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    auto res = prevSmallerMax(arr);
    for (int i = 0; i < n; i++) cout << res[i] << " \n"[i==n-1];

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
