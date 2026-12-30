/*
=============================================================================
QUESTION:
    Implement a Dynamic Segment Tree over the range [0, 10^9) that supports:
    1. Point Update : Add val to position i (i can be up to 10^9)
    2. Range Query  : Sum of elements in [l..r]
    Without allocating a 4*10^9 array.

INTUITION:
    PROBLEM WITH STATIC TREE for huge ranges:
      N = 10^9 → 4*N nodes → ~16 GB memory. Impossible.

    DYNAMIC SEGMENT TREE:
      Only CREATE nodes when they are actually touched (lazily).
      The root always exists; children are created on first access.

    NODE STRUCTURE (pool-based, avoid dynamic allocation overhead):
      Each node stores: sum, leftChild-index, rightChild-index.
      Index 0 = null sentinel (empty subtree, contributes 0 to sum).
      Index 1 = root.
      Remaining slots allocated from a pool on demand.

    UPDATE at position i in range [l..r]:
      If l == r: update leaf's sum.
      Else:
        If needed child doesn't exist: allocate it from pool.
        Recurse into the correct child.
        Pull up: tree[v].sum = leftSum + rightSum.

    QUERY [ql..qr] in range [l..r]:
      If node index == 0 (null): return 0 (subtree is implicitly all zeros).
      Fully outside: return 0.
      Fully inside: return tree[v].sum.
      Partial: recurse both children (null children safely return 0).

    MEMORY:
      Each update creates at most O(log MAX) nodes.
      Q updates → O(Q * log MAX) nodes total.
      For MAX = 10^9, log MAX ≈ 30. Q = 10^5 → 3*10^6 nodes → feasible.

TC: Update → O(log MAX) | Query → O(log MAX)
SC: O(Q * log MAX)  where Q = number of updates
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXNODES = 6000000;
const int MAXVAL   = 1000000000;

struct Node {
    ll  sum;
    int left, right;   // 0 = null
};

Node pool[MAXNODES];
int  poolCnt = 1;   // 1 = root (pre-allocated)

int newNode() {
    pool[++poolCnt] = {0, 0, 0};
    return poolCnt;
}

void update(int v, int l, int r, int i, ll val) {
    if (l == r) { pool[v].sum += val; return; }
    int mid = (l + r) / 2;
    if (i <= mid) {
        if (!pool[v].left) pool[v].left = newNode();
        update(pool[v].left, l, mid, i, val);
    } else {
        if (!pool[v].right) pool[v].right = newNode();
        update(pool[v].right, mid + 1, r, i, val);
    }
    ll ls = pool[v].left  ? pool[pool[v].left].sum  : 0LL;
    ll rs = pool[v].right ? pool[pool[v].right].sum : 0LL;
    pool[v].sum = ls + rs;
}

ll query(int v, int l, int r, int ql, int qr) {
    if (!v || qr < l || r < ql) return 0LL;
    if (ql <= l && r <= qr) return pool[v].sum;
    int mid = (l + r) / 2;
    return query(pool[v].left,  l,      mid, ql, qr)
         + query(pool[v].right, mid + 1, r,  ql, qr);
}

int main() {
    // Root = node 1
    pool[1] = {0, 0, 0};

    vector<pair<int,int>> updates = {
        {0,          5},
        {500000000, 10},
        {999999999,  7},
        {1,          3},
        {500000001,  2},
        {100,        8}
    };

    cout << "Updates (index, val):\n";
    for (auto [idx, val] : updates) {
        update(1, 0, MAXVAL - 1, idx, val);
        cout << "  update(" << idx << ", " << val << ")\n";
    }

    cout << "\nNodes allocated: " << poolCnt
         << "  (vs static 4*10^9)\n";

    cout << "\nQueries:\n";
    cout << "  sum[0..999999999]       = " << query(1, 0, MAXVAL-1, 0, MAXVAL-1)  << "\n"; // 35
    cout << "  sum[0..0]               = " << query(1, 0, MAXVAL-1, 0, 0)         << "\n"; // 5
    cout << "  sum[499999999..500000001] = "
         << query(1, 0, MAXVAL-1, 499999999, 500000001) << "\n"; // 10+2=12
    cout << "  sum[0..99]              = " << query(1, 0, MAXVAL-1, 0, 99)        << "\n"; // 5+3=8
    cout << "  sum[100..200]           = " << query(1, 0, MAXVAL-1, 100, 200)     << "\n"; // 8

    update(1, 0, MAXVAL - 1, 500000000, 100);
    cout << "\nAfter update(500000000, +100):\n";
    cout << "  sum[499999999..500000001] = "
         << query(1, 0, MAXVAL-1, 499999999, 500000001) << "\n"; // 110+2=112
    return 0;
}
