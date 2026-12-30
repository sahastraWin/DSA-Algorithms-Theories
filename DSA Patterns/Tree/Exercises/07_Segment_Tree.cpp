#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 7. SEGMENT TREE — Range Queries & Point Updates
// ============================================================================
/*
INTUITION:
  A Segment Tree stores AGGREGATE information about array INTERVALS in a
  tree structure, enabling O(log n) range queries and point updates.

  STRUCTURE: a complete binary tree where:
    Leaf node i stores arr[i].
    Internal node stores combined info about its range (sum, min, max, etc.).
    Node at index 1 = root = info about [0, n-1].
    Left child of node i = 2*i, Right child = 2*i+1. (1-indexed internally)

  BUILD: recursively split the range in half, combine children's values.
  QUERY [l, r]: if current range is fully inside [l,r] → return stored value.
                if fully outside → return identity (0 for sum, INF for min).
                else → split and combine answers from both children.
  UPDATE: update the leaf, then recompute all ancestors bottom-up.

  Think: the tree is like a "summary hierarchy." The root knows the total,
  its children know left-half and right-half totals, etc.
  For a range query, you only visit O(log n) nodes — the "summary pieces"
  that perfectly tile the query range without overlap.
*/
struct SegTree {
    int n;
    vector<ll> tree;

    SegTree(int n) : n(n), tree(4 * n, 0) {}

    void build(vector<int>& arr, int node, int lo, int hi) {
        if (lo == hi) { tree[node] = arr[lo]; return; }
        int mid = (lo + hi) / 2;
        build(arr, 2*node,   lo,    mid);
        build(arr, 2*node+1, mid+1, hi);
        tree[node] = tree[2*node] + tree[2*node+1]; // combine: sum
    }

    void update(int node, int lo, int hi, int idx, int val) {
        if (lo == hi) { tree[node] = val; return; }
        int mid = (lo + hi) / 2;
        if (idx <= mid) update(2*node,   lo,    mid, idx, val);
        else            update(2*node+1, mid+1, hi,  idx, val);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

    ll query(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;           // completely outside
        if (l <= lo && hi <= r) return tree[node]; // completely inside
        int mid = (lo + hi) / 2;
        return query(2*node,   lo,    mid, l, r)
             + query(2*node+1, mid+1, hi,  l, r);
    }

    void build(vector<int>& arr)            { build(arr, 1, 0, n-1); }
    void update(int idx, int val)           { update(1, 0, n-1, idx, val); }
    ll   query(int l, int r)                { return query(1, 0, n-1, l, r); }
};
/*
  Build: TC: O(n), SC: O(n)
  Query: TC: O(log n), SC: O(log n) recursion
  Update: TC: O(log n), SC: O(log n) recursion
*/

int main() {
    cout << "===== 7. SEGMENT TREE =====\n";
    vector<int> arr = {1,3,5,7,9,11};
    SegTree st(6);
    st.build(arr);
    cout << "Sum [1,3]: " << st.query(1,3) << "\n"; // 15
    st.update(1, 10);
    cout << "Sum [1,3] after update arr[1]=10: " << st.query(1,3) << "\n"; // 22
    return 0;
}
