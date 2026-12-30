/*
 * Problem:
 * Given array arr[] of N integers (0-indexed).
 * Support two operations:
 * 1. UPDATE i v: set arr[i] = v
 * 2. QUERY l r: find maximum subarray sum in arr[l..r]
 *    (Kadane's on subarray [l..r], answer at least 0 if all negative
 *     means we can take empty subarray)
 *
 * Input:
 * N = 5
 * arr = [-2, 1, -3, 4, -1]
 * QUERY 0 4 → Output: 4  (subarray [4])
 * UPDATE 2 5
 * arr = [-2, 1, 5, 4, -1]
 * QUERY 0 4 → Output: 10 (subarray [1,5,4])
 *
 * Intuition:
 * - For a STATIC array, Kadane's finds max subarray in O(N)
 * - For DYNAMIC array with updates, we need a faster structure
 * - KEY INSIGHT: Segment tree where each node stores 4 values:
 *   total  = sum of entire segment
 *   prefix = maximum prefix sum of segment
 *   suffix = maximum suffix sum of segment
 *   best   = maximum subarray sum within segment
 * - MERGE of two segments (left L, right R):
 *   total  = L.total + R.total
 *   prefix = max(L.prefix, L.total + R.prefix)
 *   suffix = max(R.suffix, R.total + L.suffix)
 *   best   = max(L.best, R.best, L.suffix + R.prefix)
 * - This DP propagation happens at each merge step in the segment tree
 * - Update: O(log N), Query: O(log N)
 *
 * TC: O(N + Q log N) where Q = number of operations
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Each segment tree node stores 4 DP values for its range:
 *   best   = max subarray sum in this range (Kadane's answer)
 *   prefix = max sum of contiguous subarray starting at left end
 *   suffix = max sum of contiguous subarray ending at right end
 *   total  = sum of entire range
 * - These values allow O(1) merge of two child nodes
 * - Merge formula (L = left child, R = right child):
 *   total  = L.total + R.total
 *   prefix = max(L.prefix, L.total + R.prefix)
 *            [either best prefix is in L, or extends through all of L into R]
 *   suffix = max(R.suffix, R.total + L.suffix)
 *            [symmetric]
 *   best   = max(L.best, R.best, L.suffix + R.prefix)
 *            [best is in L, in R, or crosses the middle boundary]
 * - For a single element x: total = prefix = suffix = best = x
 *   (the subarray must be non-empty, so an all-negative range answers its maximum;
 *    use max(x,0) in the leaf only if the empty subarray is allowed)
 */

struct Node {
    long long best, prefix, suffix, total;
};

Node combine(Node L, Node R) {
    Node res;
    res.total  = L.total + R.total;
    res.prefix = max(L.prefix, L.total + R.prefix);
    res.suffix = max(R.suffix, R.total + L.suffix);
    res.best   = max({L.best, R.best, L.suffix + R.prefix});
    return res;
}

Node makeLeaf(long long v) {
    Node res;
    res.total  = v;
    res.prefix = v;
    res.suffix = v;
    res.best   = v;
    return res;
}

const int MAXN = 100005;
Node tree[4 * MAXN];
int n;

void build(vector<int>& arr, int node, int start, int end) {
    if (start == end) {
        tree[node] = makeLeaf(arr[start]);
        return;
    }
    int mid = (start + end) / 2;
    build(arr, 2*node, start, mid);
    build(arr, 2*node+1, mid+1, end);
    tree[node] = combine(tree[2*node], tree[2*node+1]);
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        tree[node] = makeLeaf(val);
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid) update(2*node, start, mid, idx, val);
    else update(2*node+1, mid+1, end, idx, val);
    tree[node] = combine(tree[2*node], tree[2*node+1]);
}

Node query(int node, int start, int end, int l, int r) {
    if (l <= start && end <= r) return tree[node];
    int mid = (start + end) / 2;
    // go only into children that overlap, so no "empty" node is ever combined
    if (r <= mid) return query(2*node, start, mid, l, r);
    if (l > mid)  return query(2*node+1, mid+1, end, l, r);
    return combine(query(2*node, start, mid, l, r),
                   query(2*node+1, mid+1, end, l, r));
}

int main() {
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    build(arr, 1, 0, n-1);

    int q; cin >> q;
    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int i, v; cin >> i >> v;
            update(1, 0, n-1, i, v);
        } else {
            int l, r; cin >> l >> r;
            cout << query(1, 0, n-1, l, r).best << "\n";
        }
    }

    /*
     * TC: O(N + Q * log N)
     * SC: O(N)
     */
}
