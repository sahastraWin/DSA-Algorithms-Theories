/*
=============================================================================
QUESTION:
    Implement an Iterative (Bottom-Up) Segment Tree that supports:
    1. Point Update : Set A[i] = val in O(log n) without recursion
    2. Range Query  : Sum / Min / Max over [l..r] in O(log n)

INTUITION:
    The recursive segment tree carries function-call overhead.
    An iterative version uses the same 2*n tree array but uses
    index arithmetic instead of recursion.

    STRUCTURE (1-indexed, size exactly 2*n):
      Leaves : tree[n + i] = arr[i]  for i in [0..n-1]
      Parents: tree[v]     = tree[2v] + tree[2v+1]
      Parent of v: v / 2 (integer division)
      Children of v: 2*v  and  2*v+1

    BUILD (bottom-up, O(n)):
      1. Fill leaves: tree[n..2n-1] = arr[0..n-1]
      2. Fill parents from i = n-1 down to 1:
           tree[i] = tree[2i] + tree[2i+1]

    POINT UPDATE at index i (0-indexed):
      1. Set leaf: tree[n + i] = val
      2. Walk up: p = (n+i)/2; recompute tree[p] = tree[2p]+tree[2p+1]
         Repeat until p reaches 1 (root).

    RANGE QUERY [l..r] (0-indexed, half-open [l, r+1)):
      l += n; r += n + 1  (convert to internal half-open range)
      While l < r:
        if l is odd (right child): take tree[l], l++
        if r is odd (right child): r--, take tree[r]
        l >>= 1; r >>= 1
      Odd index means the node is a right child whose sibling is
      NOT in our range, so we take it separately.

    ADVANTAGE over recursive:
      No recursion stack, smaller constant factor, 2n vs 4n space.

TC: Build → O(n) | Update → O(log n) | Query → O(log n)
SC: O(n)  [exactly 2n nodes]
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct IterSegSum {
    int n;
    vector<ll> tree;
    IterSegSum(int n) : n(n), tree(2 * n, 0LL) {}

    void build(vector<int>& arr) {
        for (int i = 0; i < n; i++) tree[n + i] = arr[i];
        for (int i = n - 1; i >= 1; i--) tree[i] = tree[2*i] + tree[2*i+1];
    }
    void update(int i, ll val) {
        tree[n + i] = val;
        for (int p = (n + i) / 2; p >= 1; p /= 2)
            tree[p] = tree[2*p] + tree[2*p+1];
    }
    ll query(int l, int r) {           // [l..r] 0-indexed
        ll res = 0;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) res += tree[l++];
            if (r & 1) res += tree[--r];
        }
        return res;
    }
};

struct IterSegMin {
    int n;
    vector<ll> tree;
    IterSegMin(int n) : n(n), tree(2 * n, LLONG_MAX) {}

    void build(vector<int>& arr) {
        for (int i = 0; i < n; i++) tree[n + i] = arr[i];
        for (int i = n - 1; i >= 1; i--) tree[i] = min(tree[2*i], tree[2*i+1]);
    }
    void update(int i, ll val) {
        tree[n + i] = val;
        for (int p = (n + i) / 2; p >= 1; p /= 2)
            tree[p] = min(tree[2*p], tree[2*p+1]);
    }
    ll query(int l, int r) {
        ll res = LLONG_MAX;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) res = min(res, tree[l++]);
            if (r & 1) res = min(res, tree[--r]);
        }
        return res;
    }
};

struct IterSegMax {
    int n;
    vector<ll> tree;
    IterSegMax(int n) : n(n), tree(2 * n, LLONG_MIN) {}

    void build(vector<int>& arr) {
        for (int i = 0; i < n; i++) tree[n + i] = arr[i];
        for (int i = n - 1; i >= 1; i--) tree[i] = max(tree[2*i], tree[2*i+1]);
    }
    void update(int i, ll val) {
        tree[n + i] = val;
        for (int p = (n + i) / 2; p >= 1; p /= 2)
            tree[p] = max(tree[2*p], tree[2*p+1]);
    }
    ll query(int l, int r) {
        ll res = LLONG_MIN;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) res = max(res, tree[l++]);
            if (r & 1) res = max(res, tree[--r]);
        }
        return res;
    }
};

int main() {
    vector<int> arr = {1, 3, -2, 8, -7, 5, 4, 9};
    int n = arr.size();

    IterSegSum  stS(n); stS.build(arr);
    IterSegMin  stMn(n); stMn.build(arr);
    IterSegMax  stMx(n); stMx.build(arr);

    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    cout << "\n--- SUM ---\n";
    cout << "  sum[0..7] = " << stS.query(0, 7) << "\n"; // 21
    cout << "  sum[2..5] = " << stS.query(2, 5) << "\n"; // 4
    cout << "  sum[0..0] = " << stS.query(0, 0) << "\n"; // 1

    cout << "\n--- MIN ---\n";
    cout << "  min[0..7] = " << stMn.query(0, 7) << "\n"; // -7
    cout << "  min[0..3] = " << stMn.query(0, 3) << "\n"; // -2
    cout << "  min[5..7] = " << stMn.query(5, 7) << "\n"; // 4

    cout << "\n--- MAX ---\n";
    cout << "  max[0..7] = " << stMx.query(0, 7) << "\n"; // 9
    cout << "  max[0..4] = " << stMx.query(0, 4) << "\n"; // 8

    stS.update(4, 10); stMn.update(4, 10); stMx.update(4, 10);
    cout << "\n--- After update A[4]=10 ---\n";
    cout << "  sum[0..7] = " << stS.query(0, 7) << "\n";  // 38
    cout << "  min[0..7] = " << stMn.query(0, 7) << "\n"; // -2
    cout << "  max[0..7] = " << stMx.query(0, 7) << "\n"; // 10
    return 0;
}
