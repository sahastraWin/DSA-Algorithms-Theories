#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 8. LAZY PROPAGATION — Range Updates on Segment Tree
// ============================================================================
/*
INTUITION:
  PROBLEM: Without lazy propagation, updating a RANGE [l, r] requires
  updating each leaf individually → O(n) for a full range update.

  LAZY IDEA: instead of immediately pushing the update all the way down,
  STORE the pending update at the highest applicable node and push it
  DOWN only when we NEED to query or update a child.

  LAZY TAG: each node stores a "pending" value that hasn't been pushed down yet.

  PUSH DOWN: before accessing children, push the parent's lazy tag to both children
  (update their values, set their lazy tags, clear parent's tag).

  This ensures that any node's stored value is correct BEFORE we read it.

  Think: imagine a manager delegating work to a team.
  Instead of updating every employee immediately (O(n)),
  the manager leaves a NOTE: "everyone in range [l,r] gets +k."
  The note is only "opened" (pushed to individuals) when you need to
  specifically deal with those employees. Until then, the manager's
  level handles the aggregate correctly.
*/
struct LazySegTree {
    int n;
    vector<ll> tree, lazy;

    LazySegTree(int n) : n(n), tree(4*n, 0), lazy(4*n, 0) {}

    void build(vector<int>& arr, int node, int lo, int hi) {
        if (lo == hi) { tree[node] = arr[lo]; return; }
        int mid = (lo + hi) / 2;
        build(arr, 2*node, lo, mid);
        build(arr, 2*node+1, mid+1, hi);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

    void pushDown(int node, int lo, int hi) {
        if (lazy[node] == 0) return;             // nothing pending
        int mid = (lo + hi) / 2;
        // Apply pending update to children
        tree[2*node]   += lazy[node] * (mid - lo + 1);
        tree[2*node+1] += lazy[node] * (hi - mid);
        lazy[2*node]   += lazy[node];            // propagate lazy tag down
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0;                          // clear this node's pending
    }

    void rangeUpdate(int node, int lo, int hi, int l, int r, ll val) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) {
            tree[node] += val * (hi - lo + 1);   // update sum for full range
            lazy[node] += val;                    // store for lazy push
            return;
        }
        pushDown(node, lo, hi);
        int mid = (lo + hi) / 2;
        rangeUpdate(2*node,   lo,    mid, l, r, val);
        rangeUpdate(2*node+1, mid+1, hi,  l, r, val);
        tree[node] = tree[2*node] + tree[2*node+1];
    }

    ll query(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return tree[node];
        pushDown(node, lo, hi);
        int mid = (lo + hi) / 2;
        return query(2*node,   lo,    mid, l, r)
             + query(2*node+1, mid+1, hi,  l, r);
    }

    void build(vector<int>& arr)                    { build(arr, 1, 0, n-1); }
    void rangeUpdate(int l, int r, ll val)          { rangeUpdate(1, 0, n-1, l, r, val); }
    ll   query(int l, int r)                        { return query(1, 0, n-1, l, r); }
};
/*
  Build: TC: O(n)
  Range Update: TC: O(log n) — lazy prevents full traversal
  Range Query:  TC: O(log n)
  SC: O(n) for tree + lazy arrays
*/

int main() {
    cout << "===== 8. LAZY PROPAGATION =====\n";
    vector<int> arr = {1,3,5,7,9,11};
    LazySegTree lst(6);
    lst.build(arr);
    lst.rangeUpdate(1, 3, 5); // add 5 to arr[1..3]
    cout << "Sum [1,3] after +5 range: " << lst.query(1,3) << "\n"; // 30
    return 0;
}
