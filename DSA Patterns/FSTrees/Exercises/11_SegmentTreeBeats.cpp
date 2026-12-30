/*
=============================================================================
QUESTION:
    Implement Segment Tree Beats (Ji Driver Segmentation) that supports:
    1. Range Chmin  : For all i in [l..r], set A[i] = min(A[i], x)
    2. Range Sum    : Query sum of elements in [l..r]
    Both in amortized O(n log^2 n) total.

INTUITION:
    Standard lazy propagation cannot handle range-min (A[i] = min(A[i], x))
    because different elements in a node's range may or may not be clipped,
    making it impossible to store a single lazy tag.

    SEGMENT TREE BEATS INSIGHT:
      At each node, track:
        mx1 = maximum value in the range
        mx2 = second maximum (strictly less than mx1)
        cntMx = count of elements equal to mx1
        sum   = total sum of the range

      RANGE CHMIN(x) at a node [l..r]:
        CASE 1: x >= mx1  → nothing changes, return.
        CASE 2: mx2 < x < mx1  → ONLY the maximum elements are clipped.
          sum   -= cntMx * (mx1 - x)   (reduce sum by the clipped amount)
          mx1    = x                    (new maximum = x)
          lazy   = x                    (propagate this clip to children later)
          return (no need to recurse deeper!)
        CASE 3: x <= mx2  → this node has multiple distinct values above x,
          cannot apply lazily → RECURSE into both children, then pull up.

    PUSH DOWN:
      If node has a pending chmin-lazy value L:
        Apply chmin(L) to both children (only Case 1 or 2 for them,
        guaranteed because L was set only when L was between mx2 and mx1).

    WHY AMORTIZED O(n log^2 n)?
      The number of "hard" recursions (Case 3) is bounded because each
      recursion reduces the number of distinct maximum values.
      Rigorous proof uses a potential function argument.

TC: Range Chmin → amortized O(log^2 n) per operation
    Range Sum   → O(log n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll NEG_INF = LLONG_MIN / 2;

struct Node {
    ll  sum;
    ll  mx1;    // maximum
    ll  mx2;    // strict second maximum
    int cntMx;  // count of elements == mx1
    ll  lazy;   // pending chmin value
};

struct SegTreeBeats {
    int n;
    vector<Node> tree;

    SegTreeBeats(int n) : n(n), tree(4 * n) {}

    void pull(int v) {
        int l = 2 * v, r = 2 * v + 1;
        tree[v].sum = tree[l].sum + tree[r].sum;
        if (tree[l].mx1 == tree[r].mx1) {
            tree[v].mx1   = tree[l].mx1;
            tree[v].cntMx = tree[l].cntMx + tree[r].cntMx;
            tree[v].mx2   = max(tree[l].mx2, tree[r].mx2);
        } else if (tree[l].mx1 > tree[r].mx1) {
            tree[v].mx1   = tree[l].mx1;
            tree[v].cntMx = tree[l].cntMx;
            tree[v].mx2   = max(tree[l].mx2, tree[r].mx1);
        } else {
            tree[v].mx1   = tree[r].mx1;
            tree[v].cntMx = tree[r].cntMx;
            tree[v].mx2   = max(tree[l].mx1, tree[r].mx2);
        }
    }

    void applyChmin(int v, ll val) {
        if (val >= tree[v].mx1) return;
        tree[v].sum  -= (ll)tree[v].cntMx * (tree[v].mx1 - val);
        tree[v].mx1   = val;
        tree[v].lazy  = val;
    }

    void push(int v) {
        if (tree[v].lazy != NEG_INF) {
            applyChmin(2 * v,     tree[v].lazy);
            applyChmin(2 * v + 1, tree[v].lazy);
            tree[v].lazy = NEG_INF;
        }
    }

    void build(vector<int>& arr, int v, int l, int r) {
        tree[v].lazy = NEG_INF;
        if (l == r) {
            tree[v] = {arr[l], arr[l], NEG_INF, 1, NEG_INF};
            return;
        }
        int mid = (l + r) / 2;
        build(arr, 2 * v, l, mid);
        build(arr, 2 * v + 1, mid + 1, r);
        pull(v);
        tree[v].lazy = NEG_INF;
    }
    void build(vector<int>& arr) { build(arr, 1, 0, n - 1); }

    // Range chmin: A[i] = min(A[i], x) for i in [ql..qr]
    void updateChmin(int v, int l, int r, int ql, int qr, ll x) {
        if (qr < l || r < ql || tree[v].mx1 <= x) return;
        if (ql <= l && r <= qr && tree[v].mx2 < x) {
            applyChmin(v, x);
            return;
        }
        push(v);
        int mid = (l + r) / 2;
        updateChmin(2 * v, l, mid, ql, qr, x);
        updateChmin(2 * v + 1, mid + 1, r, ql, qr, x);
        pull(v);
    }
    void updateChmin(int l, int r, ll x) { updateChmin(1, 0, n - 1, l, r, x); }

    // Range sum [ql..qr]
    ll querySum(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0LL;
        if (ql <= l && r <= qr) return tree[v].sum;
        push(v);
        int mid = (l + r) / 2;
        return querySum(2 * v, l, mid, ql, qr)
             + querySum(2 * v + 1, mid + 1, r, ql, qr);
    }
    ll querySum(int l, int r) { return querySum(1, 0, n - 1, l, r); }

    // Range max [ql..qr]
    ll queryMax(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEG_INF;
        if (ql <= l && r <= qr) return tree[v].mx1;
        push(v);
        int mid = (l + r) / 2;
        return max(queryMax(2 * v, l, mid, ql, qr),
                   queryMax(2 * v + 1, mid + 1, r, ql, qr));
    }
    ll queryMax(int l, int r) { return queryMax(1, 0, n - 1, l, r); }
};

int main() {
    vector<int> arr = {5, 2, 6, 1, 9, 3, 8, 4};
    int n = arr.size();
    SegTreeBeats st(n);
    st.build(arr);

    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
    cout << "sum[0..7] = " << st.querySum(0, 7) << "\n"; // 38
    cout << "max[0..7] = " << st.queryMax(0, 7) << "\n"; // 9

    // Range chmin: all elements in [2..6] become min(A[i], 5)
    st.updateChmin(2, 6, 5);
    cout << "\nAfter chmin([2..6], 5):\n";
    // arr becomes {5,2,5,1,5,3,5,4}
    cout << "  sum[0..7] = " << st.querySum(0, 7) << "\n"; // 30
    cout << "  max[0..7] = " << st.queryMax(0, 7) << "\n"; // 5
    cout << "  sum[2..6] = " << st.querySum(2, 6) << "\n"; // 5+1+5+3+5=19
    cout << "  max[2..6] = " << st.queryMax(2, 6) << "\n"; // 5

    st.updateChmin(0, 7, 3);
    cout << "\nAfter chmin([0..7], 3):\n";
    cout << "  sum[0..7] = " << st.querySum(0, 7) << "\n"; // 3+2+3+1+3+3+3+3=21
    cout << "  max[0..7] = " << st.queryMax(0, 7) << "\n"; // 3
    return 0;
}
