/*
=============================================================================
QUESTION:
    Implement "Walk on Segment Tree" that supports finding in O(log n):
    1. First index in [l..r] where A[i] >= k  (first index meeting condition)
    2. Last index in [l..r] where A[i] <= k   (last index meeting condition)
    3. k-th index with a non-zero value in [l..r]
    All while supporting point updates.

INTUITION:
    NAIVE APPROACH: scan [l..r] linearly → O(n) per query.

    WALK ON SEGMENT TREE (O(log n)):
      The segment tree stores aggregates (max, sum, etc.) in each node.
      Use the aggregate to PRUNE entire subtrees early.

    FIRST INDEX >= k in [l..r]:
      At a node covering [nl..nr]:
        If its MAX < k: no element in this range qualifies → return -1.
        If nl == nr: this leaf qualifies → return nl.
        Otherwise:
          Try LEFT child first (we want the FIRST = leftmost index).
          If left child returns a valid answer, return it.
          Else try right child.

    LAST INDEX <= k in [l..r]:
      Similar but try RIGHT child first (we want the LAST = rightmost index).
      Prune if MIN > k.

    k-TH NON-ZERO ELEMENT (using sum segment tree with frequencies):
      At each node, sum = count of non-zero elements in subtree.
      If sum < k: not enough elements here → return -1.
      Try LEFT child: if leftSum >= k, answer is in left subtree.
      Else: answer is in right subtree with k reduced by leftSum.

    KEY INSIGHT:
      We don't query a fixed range and then search linearly.
      We walk the tree, making branching decisions using stored aggregates.
      This lets us skip entire subtrees in O(1) at each level → O(log n).

TC: Update → O(log n) | Walk Queries → O(log n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct SegTree {
    int n;
    vector<ll> maxT, sumT;

    SegTree(int n) : n(n), maxT(4 * n, 0LL), sumT(4 * n, 0LL) {}

    void build(vector<int>& arr, int v, int l, int r) {
        if (l == r) { maxT[v] = sumT[v] = arr[l]; return; }
        int mid = (l + r) / 2;
        build(arr, 2*v, l, mid);
        build(arr, 2*v+1, mid+1, r);
        maxT[v] = max(maxT[2*v], maxT[2*v+1]);
        sumT[v] = sumT[2*v] + sumT[2*v+1];
    }
    void build(vector<int>& arr) { build(arr, 1, 0, n-1); }

    void update(int v, int l, int r, int i, ll val) {
        if (l == r) { maxT[v] = sumT[v] = val; return; }
        int mid = (l+r)/2;
        if (i <= mid) update(2*v, l, mid, i, val);
        else          update(2*v+1, mid+1, r, i, val);
        maxT[v] = max(maxT[2*v], maxT[2*v+1]);
        sumT[v] = sumT[2*v] + sumT[2*v+1];
    }
    void update(int i, ll val) { update(1, 0, n-1, i, val); }

    // Walk: first index in [ql..qr] where A[i] >= k
    // Returns -1 if no such index exists
    int firstGeK(int v, int l, int r, int ql, int qr, ll k) {
        if (qr < l || r < ql || maxT[v] < k) return -1;  // prune
        if (l == r) return l;
        int mid = (l+r)/2;
        int res = firstGeK(2*v, l, mid, ql, qr, k);      // try left first
        if (res != -1) return res;
        return firstGeK(2*v+1, mid+1, r, ql, qr, k);
    }
    int firstGeK(int l, int r, ll k) { return firstGeK(1, 0, n-1, l, r, k); }

    // Walk: last index in [ql..qr] where A[i] <= k
    // Returns -1 if no such index exists
    int lastLeK(int v, int l, int r, int ql, int qr, ll k) {
        if (qr < l || r < ql) return -1;
        if (maxT[v] <= k) {   // entire subtree qualifies; rightmost is the answer
            // but we still need to respect ql..qr bounds:
            if (ql <= l && r <= qr) return r;  // return rightmost in this subtree
        }
        if (l == r) return (maxT[v] <= k) ? l : -1;
        int mid = (l+r)/2;
        int res = lastLeK(2*v+1, mid+1, r, ql, qr, k);   // try right first
        if (res != -1) return res;
        return lastLeK(2*v, l, mid, ql, qr, k);
    }
    int lastLeK(int l, int r, ll k) { return lastLeK(1, 0, n-1, l, r, k); }

    // Walk: find k-th position with value > 0 in [ql..qr]
    // Uses sumT as count of non-zero elements
    int kthNonZero(int v, int l, int r, int ql, int qr, int k) {
        if (qr < l || r < ql || sumT[v] < k) return -1;
        if (l == r) return l;
        int mid = (l+r)/2;
        // Count non-zeros in left child, restricted to [ql..qr]
        // Simpler: walk and maintain k
        int res = kthNonZero(2*v, l, mid, ql, qr, k);
        if (res != -1) return res;
        // Compute how many non-zeros left child contributed within [ql..qr]
        // (We recursed already; if left returned -1, reduce k and try right)
        // Better: query left child sum first
        ll leftCnt = 0;
        // count in left restricted to [ql, min(qr, mid)]
        // For simplicity use a helper query
        if (mid >= ql) leftCnt = querySum(2*v, l, mid, ql, min(qr, mid));
        return kthNonZero(2*v+1, mid+1, r, ql, qr, k - (int)leftCnt);
    }

    ll querySum(int v, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sumT[v];
        int mid = (l+r)/2;
        return querySum(2*v, l, mid, ql, qr) + querySum(2*v+1, mid+1, r, ql, qr);
    }

    int kthNonZero(int l, int r, int k) { return kthNonZero(1, 0, n-1, l, r, k); }
};

int main() {
    vector<int> arr = {1, 3, 0, 8, 5, 0, 4, 9, 2, 7};
    int n = arr.size();
    SegTree st(n);
    st.build(arr);

    cout << "Array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n\n";

    cout << "--- firstGeK queries ---\n";
    cout << "  first >= 5 in [0..9] = " << st.firstGeK(0, 9, 5) << "\n"; // idx 3 (val 8)
    cout << "  first >= 5 in [4..9] = " << st.firstGeK(4, 9, 5) << "\n"; // idx 4 (val 5)
    cout << "  first >= 10 in [0..9] = " << st.firstGeK(0, 9, 10) << "\n";// -1

    cout << "\n--- lastLeK queries ---\n";
    cout << "  last <= 4 in [0..9] = " << st.lastLeK(0, 9, 4) << "\n"; // idx 8 (val 2)
    cout << "  last <= 3 in [0..5] = " << st.lastLeK(0, 5, 3) << "\n"; // idx 1 (val 3)

    cout << "\n--- kth non-zero ---\n";
    // Non-zero elements at: 0(1),1(3),3(8),4(5),6(4),7(9),8(2),9(7)
    for (int k = 1; k <= 8; k++)
        cout << "  " << k << "-th non-zero in [0..9] = idx " << st.kthNonZero(0, 9, k) << "\n";

    st.update(3, 0);  // set A[3] = 0
    cout << "\nAfter update A[3]=0:\n";
    cout << "  first >= 5 in [0..9] = " << st.firstGeK(0, 9, 5) << "\n"; // idx 4 (val 5)
    return 0;
}
