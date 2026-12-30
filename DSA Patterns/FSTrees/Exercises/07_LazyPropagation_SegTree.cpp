/*
=============================================================================
QUESTION:
    Implement a Segment Tree with Lazy Propagation that supports:
    1. Range Update : Add val to every element in [l..r]
    2. Range Query  : Sum of elements in [l..r]
    Both in O(log n).

INTUITION:
    Without lazy, a range update visits every leaf in [l..r] → O(n) worst case.

    LAZY PROPAGATION — "defer and accumulate":
      Instead of immediately pushing updates to children, STORE the pending
      update in a lazy[] array at the current node.
      Apply it to children only when we MUST go deeper (pushDown).

    lazy[v] = amount still to be added to every element in v's subtree.

    RANGE UPDATE [ql..qr] += val:
      Fully outside  → skip
      Fully inside   → apply directly:
                        tree[v] += (len) * val    (aggregate stays correct)
                        lazy[v] += val            (record for children)
      Partial overlap → PUSH DOWN first, then recurse, then pull up

    PUSH DOWN (spread lazy[v] to children):
      For each child c covering len_c elements:
        tree[c]  += len_c * lazy[v]
        lazy[c]  += lazy[v]
      lazy[v] = 0                              (parent's job done)

    RANGE QUERY [ql..qr]:
      Same three cases as standard tree, but call pushDown before
      going into children so they have correct aggregates.

    WHY O(log n)?
      Range update/query each visit O(log n) nodes at boundaries.
      Lazy defers child-work; no node is visited twice unnecessarily.

TC: Range Update → O(log n) | Range Query → O(log n) | Build → O(n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct LazySegTree {
    int n;
    vector<ll> tree, lazy;

    LazySegTree(int n) : n(n), tree(4 * n, 0LL), lazy(4 * n, 0LL) {}

    void build(vector<int>& arr, int v, int l, int r) {
        if (l == r) { tree[v] = arr[l]; return; }
        int mid = (l + r) / 2;
        build(arr, 2 * v, l, mid);
        build(arr, 2 * v + 1, mid + 1, r);
        tree[v] = tree[2 * v] + tree[2 * v + 1];
    }
    void build(vector<int>& arr) { build(arr, 1, 0, n - 1); }

    // Push pending lazy from v to its two children
    void pushDown(int v, int l, int r) {
        if (lazy[v] == 0) return;
        int mid = (l + r) / 2;
        int lLen = mid - l + 1, rLen = r - mid;

        tree[2 * v]     += lazy[v] * lLen;
        lazy[2 * v]     += lazy[v];

        tree[2 * v + 1] += lazy[v] * rLen;
        lazy[2 * v + 1] += lazy[v];

        lazy[v] = 0;
    }

    // Range update: add val to A[ql..qr] (0-indexed)
    void update(int v, int l, int r, int ql, int qr, ll val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            tree[v] += (ll)(r - l + 1) * val;
            lazy[v] += val;
            return;
        }
        pushDown(v, l, r);
        int mid = (l + r) / 2;
        update(2 * v, l, mid, ql, qr, val);
        update(2 * v + 1, mid + 1, r, ql, qr, val);
        tree[v] = tree[2 * v] + tree[2 * v + 1];
    }
    void update(int l, int r, ll val) { update(1, 0, n - 1, l, r, val); }

    // Range sum [ql..qr] (0-indexed)
    ll query(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0LL;
        if (ql <= l && r <= qr) return tree[v];
        pushDown(v, l, r);
        int mid = (l + r) / 2;
        return query(2 * v, l, mid, ql, qr)
             + query(2 * v + 1, mid + 1, r, ql, qr);
    }
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }
};

int main() {
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8};
    int n = arr.size();
    LazySegTree st(n);
    st.build(arr);

    cout << "Initial sum[0..7] = " << st.query(0, 7) << "\n"; // 36
    cout << "Initial sum[2..5] = " << st.query(2, 5) << "\n"; // 18

    st.update(1, 4, 10);
    cout << "\nAfter rangeUpdate([1..4], +10):\n";
    cout << "  sum[0..7] = " << st.query(0, 7) << "\n"; // 76
    cout << "  sum[1..4] = " << st.query(1, 4) << "\n"; // 54
    cout << "  sum[0..0] = " << st.query(0, 0) << "\n"; // 1 unchanged
    cout << "  sum[5..7] = " << st.query(5, 7) << "\n"; // 21 unchanged

    st.update(3, 7, 5);
    cout << "\nAfter rangeUpdate([3..7], +5):\n";
    cout << "  sum[0..7] = " << st.query(0, 7) << "\n";
    cout << "  sum[3..7] = " << st.query(3, 7) << "\n";
    cout << "  sum[0..2] = " << st.query(0, 2) << "\n";

    st.update(0, 7, -3);
    cout << "\nAfter global -= 3:\n";
    cout << "  sum[0..7] = " << st.query(0, 7) << "\n";
    return 0;
}
