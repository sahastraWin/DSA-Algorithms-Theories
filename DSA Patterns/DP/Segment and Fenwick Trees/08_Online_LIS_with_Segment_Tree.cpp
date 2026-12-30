/*
 * Problem:
 * Given array arr[] of N integers where values can be up to 10^9.
 * Find LIS length. Also answer Q queries:
 * Each query gives a new element to APPEND to the array.
 * After each append, report the new LIS length.
 *
 * Input:
 * N = 5
 * arr = [3, 1, 4, 1, 5]
 * Q = 3
 * Appends: 2, 6, 3
 *
 * Output:
 * Initial LIS = 3 (e.g. [1,4,5] or [1,1,5]→not strictly: [1,4,5])
 * After append 2: LIS = 3 ([1,2,5] or [1,4,5])
 * After append 6: LIS = 4 ([1,4,5,6])
 * After append 3: LIS = 4 ([1,3,5,6] or [1,4,5,6])
 *
 * Intuition:
 * - Online LIS: process elements one by one (including appended ones)
 * - Use Segment Tree on VALUE axis (coordinate compressed over all values)
 * - Need to know ALL values upfront for coordinate compression
 *   OR use dynamic segment tree / implicit segment tree
 * - For static problem + appends: compress all values together first
 * - Segment tree: point update, prefix max query (same as Fenwick)
 * - For each new element x:
 *   LIS[x] = 1 + max(LIS[y]) for all y < x seen before
 *           = 1 + seg.query(1, rank[x]-1)
 *   seg.update(rank[x], LIS[x])
 *   global LIS = max over all LIS[x]
 *
 * ADVANTAGE of Segment Tree over Fenwick here:
 * - Segment Tree supports RANGE queries [l,r] not just prefix
 * - For non-increasing LIS variants, can query suffix max
 * - More flexible for complex conditions
 *
 * TC: O((N+Q) log(N+Q))
 * SC: O(N+Q)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Offline approach: read all values (initial + appended) upfront
 * - Coordinate compress all values to [1..M]
 * - Process elements in order, maintaining segment tree for prefix max DP
 * - After each new element, print current global LIS
 * - Segment tree supports:
 *   update(pos, val): set seg[pos] = max(seg[pos], val)
 *   query(1, pos-1):  max dp value for values strictly less than current
 */

struct SegMax {
    int n;
    vector<int> tree;

    SegMax(int n) : n(n), tree(4 * n + 4, 0) {}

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
        if (r < l || r < start || end < l) return 0;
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

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    int q; cin >> q;
    vector<int> appends(q);
    for (int i = 0; i < q; i++) cin >> appends[i];

    // Collect all values for coordinate compression
    vector<int> all_vals = arr;
    for (int x : appends) all_vals.push_back(x);

    sort(all_vals.begin(), all_vals.end());
    all_vals.erase(unique(all_vals.begin(), all_vals.end()), all_vals.end());
    int m = all_vals.size();

    auto getRank = [&](int val) -> int {
        return lower_bound(all_vals.begin(), all_vals.end(), val)
               - all_vals.begin() + 1;
    };

    SegMax seg(m);
    int globalLIS = 0;

    // Process initial array
    for (int i = 0; i < n; i++) {
        int r = getRank(arr[i]);
        int best = (r > 1) ? seg.query(1, r-1) : 0;
        int dp_i = best + 1;
        seg.update(r, dp_i);
        globalLIS = max(globalLIS, dp_i);
    }
    cout << "Initial LIS = " << globalLIS << "\n";

    // Process appended elements
    for (int i = 0; i < q; i++) {
        int r = getRank(appends[i]);
        int best = (r > 1) ? seg.query(1, r-1) : 0;
        int dp_i = best + 1;
        seg.update(r, dp_i);
        globalLIS = max(globalLIS, dp_i);
        cout << "After append " << appends[i] << ": LIS = " << globalLIS << "\n";
    }

    /*
     * TC: O((N + Q) * log(N + Q))
     * SC: O(N + Q)
     */
}
