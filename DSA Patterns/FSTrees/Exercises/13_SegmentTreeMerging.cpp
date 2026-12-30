/*
=============================================================================
QUESTION:
    Implement Segment Tree Merging to solve:
    Given a rooted tree of n nodes, each node has a set of values.
    For each node, find the most frequent value in the subtree
    (or sum of all values in its subtree).
    Use segment tree merging (small-to-large on dynamic segment trees).

INTUITION:
    TREE DP CHALLENGE:
      Each node must aggregate information from all subtree leaves.
      Naive merging: O(n^2) in worst case.

    SEGMENT TREE MERGING:
      Each node in the rooted tree owns a dynamic segment tree
      over the value domain [0..MAXV].
      Process post-order (leaves to root).
      To combine parent with child: MERGE their segment trees.

    MERGE OPERATION (merge trees rooted at u and v):
      If one of u, v is null: return the other (no work needed).
      If both are leaves: combine their sums/counts.
      Otherwise: recursively merge left children, then right children.
      Reuse nodes from one tree (destroy it), saving allocation.

    COMPLEXITY INSIGHT:
      Each node in the value domain is merged at most O(log n) times
      (each merge either creates one surviving node or eliminates one).
      Total merge cost: O(n log n) for the whole tree.

    CLASSIC APPLICATION:
      - Distinct values in subtree
      - k-th smallest in subtree (using frequency segment tree)
      - Mode of subtree values

TC: Build → O(n log MAXV) | Merge → O(n log MAXV) total
SC: O(n log MAXV)  node pool
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXNODES = 3000000;
const int MAXV     = 100001;

struct Node {
    int left, right;
    ll  sum;
    int cnt;    // frequency count
} pool[MAXNODES];

int poolCnt = 0;

int newNode() {
    pool[++poolCnt] = {0, 0, 0, 0};
    return poolCnt;
}

// Insert value val with frequency f into tree rooted at v
int insert(int v, int l, int r, int val, int f) {
    if (!v) v = newNode();
    pool[v].sum += f;
    pool[v].cnt += f;
    if (l == r) return v;
    int mid = (l + r) / 2;
    if (val <= mid)
        pool[v].left  = insert(pool[v].left,  l,   mid, val, f);
    else
        pool[v].right = insert(pool[v].right, mid+1, r, val, f);
    pool[v].sum = pool[pool[v].left].sum + pool[pool[v].right].sum;
    pool[v].cnt = max(pool[pool[v].left].cnt, pool[pool[v].right].cnt);
    return v;
}

// Merge tree v into tree u (destructive on v's structure but reuses nodes)
int merge(int u, int v, int l, int r) {
    if (!u) return v;
    if (!v) return u;
    if (l == r) {
        pool[u].sum += pool[v].sum;
        pool[u].cnt += pool[v].cnt;
        return u;
    }
    int mid = (l + r) / 2;
    pool[u].left  = merge(pool[u].left,  pool[v].left,  l,     mid);
    pool[u].right = merge(pool[u].right, pool[v].right, mid+1, r);
    pool[u].sum = pool[pool[u].left].sum + pool[pool[u].right].sum;
    pool[u].cnt = max(pool[pool[u].left].cnt, pool[pool[u].right].cnt);
    return u;
}

// Query: find the value with the maximum frequency in tree v
int queryMode(int v, int l, int r) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    // Go to whichever child has higher max-count
    if (pool[pool[v].left].cnt >= pool[pool[v].right].cnt)
        return queryMode(pool[v].left, l, mid);
    else
        return queryMode(pool[v].right, mid+1, r);
}

// Range sum in tree v over value range [ql..qr]
ll querySum(int v, int l, int r, int ql, int qr) {
    if (!v || qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return pool[v].sum;
    int mid = (l + r) / 2;
    return querySum(pool[v].left,  l,     mid, ql, qr)
         + querySum(pool[v].right, mid+1, r,   ql, qr);
}

int n;
vector<int> adj[100005];
int roots[100005];
vector<int> nodeVals[100005];  // values at each tree node

void dfs(int u, int par) {
    // Insert this node's values into its segment tree
    for (int v : nodeVals[u])
        roots[u] = insert(roots[u], 0, MAXV - 1, v, 1);

    for (int c : adj[u]) {
        if (c == par) continue;
        dfs(c, u);
        roots[u] = merge(roots[u], roots[c], 0, MAXV - 1);
    }
}

int main() {
    /*
      Tree structure (0-indexed nodes):
          0
         /|\
        1  2  3
           |
           4
      Node values: 0:{3,1}, 1:{2}, 2:{1,3}, 3:{2,2}, 4:{3}
    */
    n = 5;
    adj[0] = {1, 2, 3};
    adj[1] = {0};
    adj[2] = {0, 4};
    adj[3] = {0};
    adj[4] = {2};

    nodeVals[0] = {3, 1};
    nodeVals[1] = {2};
    nodeVals[2] = {1, 3};
    nodeVals[3] = {2, 2};
    nodeVals[4] = {3};

    dfs(0, -1);

    cout << "Subtree stats (node → mode value, subtree sum):\n";
    for (int i = 0; i < n; i++) {
        int mode = queryMode(roots[i], 0, MAXV - 1);
        ll total = pool[roots[i]].sum;
        cout << "  Node " << i << ": mode=" << mode
             << ", total elements=" << total << "\n";
    }

    cout << "\nSubtree frequency of value 3 at each node:\n";
    for (int i = 0; i < n; i++) {
        ll freq = querySum(roots[i], 0, MAXV - 1, 3, 3);
        cout << "  Node " << i << ": freq(3)=" << freq << "\n";
    }

    cout << "\nNodes used in pool: " << poolCnt << "\n";
    return 0;
}
