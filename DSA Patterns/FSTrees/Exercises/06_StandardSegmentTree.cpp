/*
=============================================================================
QUESTION:
    Implement a Segment Tree that supports:
    1. Build        : Construct from an array in O(n)
    2. Point Update : Set A[i] = val in O(log n)
    3. Range Query  : Sum / Min / Max over [l..r] in O(log n)

INTUITION:
    A Segment Tree is a complete binary tree where:
      Leaf v covers [i, i]        → stores A[i]
      Internal v covers [l, r]    → stores aggregate of its subtree
      Node numbering (1-indexed):
        Root  = 1, covers [0, n-1]
        Left  child of v = 2*v,   covers [l, mid]
        Right child of v = 2*v+1, covers [mid+1, r]
        mid = (l + r) / 2

    BUILD (O(n)):
      Post-order: fill leaves first, then pull up:
        tree[v] = merge(tree[2v], tree[2v+1])

    POINT UPDATE at index i:
      Go from root to the leaf for i (left if i <= mid, right otherwise).
      Update leaf, then RE-COMPUTE all ancestors on the way back up.

    RANGE QUERY [ql..qr]:
      3 cases for the current node's range [l..r]:
        Fully outside [ql..qr]: return identity (0 / INF / -INF)
        Fully inside  [ql..qr]: return tree[v] directly
        Partial overlap        : recurse both children, merge results

    KEY INSIGHT for O(log n) query:
      At each level at most 2 nodes are partially overlapping.
      All others are either fully inside (return directly) or outside (skip).
      Total nodes visited ≤ 4 * log n.

TC: Build → O(n) | Update → O(log n) | Query → O(log n)
SC: O(n)  [tree array of size 4*n]
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct SegTree {
    int n;
    vector<ll> sumT, minT, maxT;

    SegTree(int n) : n(n),
        sumT(4 * n, 0LL),
        minT(4 * n, LLONG_MAX),
        maxT(4 * n, LLONG_MIN) {}

    void build(vector<int>& arr, int v, int l, int r) {
        if (l == r) {
            sumT[v] = minT[v] = maxT[v] = arr[l];
            return;
        }
        int mid = (l + r) / 2;
        build(arr, 2 * v, l, mid);
        build(arr, 2 * v + 1, mid + 1, r);
        sumT[v] = sumT[2 * v] + sumT[2 * v + 1];
        minT[v] = min(minT[2 * v], minT[2 * v + 1]);
        maxT[v] = max(maxT[2 * v], maxT[2 * v + 1]);
    }
    void build(vector<int>& arr) { build(arr, 1, 0, n - 1); }

    // Point update: set A[i] = val (0-indexed)
    void update(int v, int l, int r, int i, ll val) {
        if (l == r) { sumT[v] = minT[v] = maxT[v] = val; return; }
        int mid = (l + r) / 2;
        if (i <= mid) update(2 * v, l, mid, i, val);
        else          update(2 * v + 1, mid + 1, r, i, val);
        sumT[v] = sumT[2 * v] + sumT[2 * v + 1];
        minT[v] = min(minT[2 * v], minT[2 * v + 1]);
        maxT[v] = max(maxT[2 * v], maxT[2 * v + 1]);
    }
    void update(int i, ll val) { update(1, 0, n - 1, i, val); }

    // Range sum [ql..qr] (0-indexed)
    ll querySum(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0LL;
        if (ql <= l && r <= qr) return sumT[v];
        int mid = (l + r) / 2;
        return querySum(2 * v, l, mid, ql, qr)
             + querySum(2 * v + 1, mid + 1, r, ql, qr);
    }
    ll querySum(int l, int r) { return querySum(1, 0, n - 1, l, r); }

    // Range min [ql..qr] (0-indexed)
    ll queryMin(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return LLONG_MAX;
        if (ql <= l && r <= qr) return minT[v];
        int mid = (l + r) / 2;
        return min(queryMin(2 * v, l, mid, ql, qr),
                   queryMin(2 * v + 1, mid + 1, r, ql, qr));
    }
    ll queryMin(int l, int r) { return queryMin(1, 0, n - 1, l, r); }

    // Range max [ql..qr] (0-indexed)
    ll queryMax(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return LLONG_MIN;
        if (ql <= l && r <= qr) return maxT[v];
        int mid = (l + r) / 2;
        return max(queryMax(2 * v, l, mid, ql, qr),
                   queryMax(2 * v + 1, mid + 1, r, ql, qr));
    }
    ll queryMax(int l, int r) { return queryMax(1, 0, n - 1, l, r); }
};

int main() {
    vector<int> arr = {1, 3, -2, 8, -7, 5, 4, 9};
    int n = arr.size();
    SegTree st(n);
    st.build(arr);

    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    cout << "\n--- SUM queries ---\n";
    cout << "  sum[0..7] = " << st.querySum(0, 7) << "\n"; // 21
    cout << "  sum[2..5] = " << st.querySum(2, 5) << "\n"; // -2+8-7+5=4
    cout << "  sum[1..3] = " << st.querySum(1, 3) << "\n"; // 9

    cout << "\n--- MIN queries ---\n";
    cout << "  min[0..7] = " << st.queryMin(0, 7) << "\n"; // -7
    cout << "  min[0..3] = " << st.queryMin(0, 3) << "\n"; // -2
    cout << "  min[4..7] = " << st.queryMin(4, 7) << "\n"; // -7

    cout << "\n--- MAX queries ---\n";
    cout << "  max[0..7] = " << st.queryMax(0, 7) << "\n"; // 9
    cout << "  max[0..4] = " << st.queryMax(0, 4) << "\n"; // 8

    st.update(4, 10);
    cout << "\n--- After update A[4]=10 ---\n";
    cout << "  sum[0..7] = " << st.querySum(0, 7) << "\n"; // 38
    cout << "  min[0..7] = " << st.queryMin(0, 7) << "\n"; // -2
    cout << "  max[0..7] = " << st.queryMax(0, 7) << "\n"; // 10
    return 0;
}
