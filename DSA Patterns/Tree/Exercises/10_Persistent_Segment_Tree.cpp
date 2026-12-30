#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 10. PERSISTENT SEGMENT TREE
// ============================================================================
/*
INTUITION:
  A persistent data structure preserves ALL PREVIOUS VERSIONS after updates.
  After each update, instead of modifying the tree in place, we create NEW nodes
  only along the O(log n) path from root to the updated leaf.
  All other nodes are SHARED with the previous version.

  This is the "path copying" technique:
    When updating position i in version k → create new root[k+1].
    The new root has one new child (the updated side) and SHARES the other child
    with root[k]. Recursively, only O(log n) new nodes per version.

  APPLICATIONS:
    - K-th smallest in range [l, r]: use versions built by inserting elements
      left to right; diff of two versions answers the range query.
    - Count inversions.
    - Range frequency queries.
    - Offline range order statistics.

  Think: each update is like a new "snapshot." The snapshots SHARE most of
  their data (only the changed path differs). Like Git version control —
  each commit only stores changed files, shared files are referenced.
*/
struct PersistentSegTree {
    struct Node {
        int left, right; // indices of children in nodes array
        ll sum;
        Node() : left(0), right(0), sum(0) {}
    };

    int n;
    vector<Node> nodes;
    vector<int> roots; // roots[i] = root node index for version i

    PersistentSegTree(int n) : n(n) {
        nodes.push_back(Node()); // node 0 = empty null node
        roots.push_back(0);
    }

    int build(int lo, int hi, vector<int>& arr) {
        int idx = nodes.size(); nodes.push_back(Node());
        if (lo == hi) { nodes[idx].sum = arr[lo]; return idx; }
        int mid = (lo + hi) / 2;
        nodes[idx].left  = build(lo,    mid, arr);
        nodes[idx].right = build(mid+1, hi,  arr);
        nodes[idx].sum = nodes[nodes[idx].left].sum + nodes[nodes[idx].right].sum;
        return idx;
    }

    // Returns index of new root node after updating position pos with val
    int update(int prevNode, int lo, int hi, int pos, int val) {
        int idx = nodes.size(); nodes.push_back(nodes[prevNode]); // copy prev node
        if (lo == hi) { nodes[idx].sum = val; return idx; }
        int mid = (lo + hi) / 2;
        if (pos <= mid)
            nodes[idx].left  = update(nodes[prevNode].left,  lo,    mid, pos, val);
        else
            nodes[idx].right = update(nodes[prevNode].right, mid+1, hi,  pos, val);
        nodes[idx].sum = nodes[nodes[idx].left].sum + nodes[nodes[idx].right].sum;
        return idx;
    }

    ll query(int nodeIdx, int lo, int hi, int l, int r) {
        if (r < lo || hi < l || !nodeIdx) return 0;
        if (l <= lo && hi <= r) return nodes[nodeIdx].sum;
        int mid = (lo + hi) / 2;
        return query(nodes[nodeIdx].left,  lo,    mid, l, r)
             + query(nodes[nodeIdx].right, mid+1, hi,  l, r);
    }

    void newVersion(int pos, int val) {
        int newRoot = update(roots.back(), 0, n-1, pos, val);
        roots.push_back(newRoot);
    }

    ll query(int version, int l, int r) {
        return query(roots[version], 0, n-1, l, r);
    }
};
/*
  Build:       TC: O(n), SC: O(n)
  Update (new version): TC: O(log n), SC: O(log n) — only path nodes created
  Query:       TC: O(log n)
  Total SC:    O(n + q * log n) for q updates
*/

int main() {
    cout << "===== 10. PERSISTENT SEGMENT TREE =====\n";
    vector<int> parr = {1,2,3,4,5};
    PersistentSegTree pst(5);
    pst.roots.clear(); pst.roots.push_back(pst.build(0,4,parr));
    cout << "Version 0, sum[0..4]: " << pst.query(0, 0, 4) << "\n"; // 15
    pst.newVersion(2, 10);
    cout << "Version 1, sum[0..4]: " << pst.query(1, 0, 4) << "\n"; // 22
    cout << "Version 0, sum[0..4]: " << pst.query(0, 0, 4) << "\n"; // 15 (unchanged)
    return 0;
}
