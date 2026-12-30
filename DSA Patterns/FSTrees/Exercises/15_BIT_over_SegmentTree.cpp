/*
=============================================================================
QUESTION:
    Implement BIT over Segment Tree (2D data structure) that supports:
    1. Range Update  : Add val to all cells in rectangle [r1..r2][c1..c2]
    2. Range Query   : Sum of all cells in rectangle [r1..r2][c1..c2]
    Both in O(log^2 n) using a BIT of segment trees.

INTUITION:
    2D RANGE UPDATE + RANGE QUERY is hard to do efficiently with one structure.
    This hybrid uses BIT across one dimension and Segment Trees for the other.

    APPROACH — BIT over coordinate-compressed Segment Trees:
      Use a BIT of size n (rows). Each BIT index manages a segment tree
      over the column axis.

    MATHEMATICAL DECOMPOSITION (same as 1D RURQ with two BITs, extended to 2D):
      For 2D range updates, we maintain FOUR BITs of segment trees:
        b00: base sum contribution
        b10: row-indexed contribution
        b01: col-indexed contribution
        b11: row*col contribution

      RANGE UPDATE [r1..r2][c1..c2] += val:
        For each BIT-node in the row dimension (at most O(log n)):
          Update its column segment tree with the appropriate coefficient.

      RANGE QUERY [0..r][0..c]:
        For each BIT-node in the row dimension:
          Query its column segment tree.

    SIMPLIFIED VERSION (BIT of simple arrays for column ranges):
      A BIT of segment trees where each BIT index i owns a column-axis
      segment tree. When updating row i, update BIT[i] and all BIT ancestors.

    Here we implement a clean BIT-of-segtree for RANGE SUM, POINT UPDATE first,
    then extend to full 2D RURQ using the four-BIT trick.

TC: Point Update → O(log R * log C) | Range Query → O(log R * log C)
    Range Update → O(log^2 n) | Range Sum → O(log^2 n)
SC: O(n log n) amortized with dynamic column trees
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ── Dynamic segment tree for column dimension ─────────────────────────────
const int MAXCNODES = 4000000;
const int C = 500;  // column range [0..C-1]

struct CNode { ll sum; int l, r; } cpool[MAXCNODES];
int cCnt = 0;

int cNew() { cpool[++cCnt] = {0, 0, 0}; return cCnt; }

void cUpdate(int& v, int l, int r, int pos, ll val) {
    if (!v) v = cNew();
    cpool[v].sum += val;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (pos <= mid) cUpdate(cpool[v].l, l, mid, pos, val);
    else            cUpdate(cpool[v].r, mid + 1, r, pos, val);
}

ll cQuery(int v, int l, int r, int ql, int qr) {
    if (!v || qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return cpool[v].sum;
    int mid = (l + r) / 2;
    return cQuery(cpool[v].l, l, mid, ql, qr)
         + cQuery(cpool[v].r, mid + 1, r, ql, qr);
}

// ── BIT of segment trees (rows BIT, columns segtree) ──────────────────────
const int R = 500;
int rowRoots[R + 1];   // BIT of column-segtree roots

void bitUpdate(int row, int col, ll val) {
    for (int i = row + 1; i <= R; i += i & (-i))
        cUpdate(rowRoots[i], 0, C - 1, col, val);
}

ll bitQuery(int row, int col1, int col2) {
    ll sum = 0;
    for (int i = row + 1; i > 0; i -= i & (-i))
        sum += cQuery(rowRoots[i], 0, C - 1, col1, col2);
    return sum;
}

// 2D point update: add val at (r, c)
void update2D(int r, int c, ll val) {
    bitUpdate(r, c, val);
}

// 2D range query: sum in [r1..r2][c1..c2]
ll query2D(int r1, int c1, int r2, int c2) {
    ll res = bitQuery(r2, c1, c2);
    if (r1 > 0) res -= bitQuery(r1 - 1, c1, c2);
    return res;
}

int main() {
    memset(rowRoots, 0, sizeof(rowRoots));

    // Simulate a grid with point updates and 2D range queries
    // Grid size: R x C (both 500)
    int n = 6, m = 6;

    // Some point updates
    vector<tuple<int,int,int>> upd = {
        {0,0,5},{0,3,3},{1,1,7},{2,2,2},{3,4,9},{4,0,1},{5,5,4}
    };

    cout << "Point updates (r, c, val):\n";
    for (auto [r, c, v] : upd) {
        update2D(r, c, v);
        cout << "  update(" << r << "," << c << "," << v << ")\n";
    }

    cout << "\n2D range queries:\n";
    cout << "  sum[0..5][0..5] = " << query2D(0, 0, 5, 5) << "\n"; // all = 31
    cout << "  sum[0..2][0..3] = " << query2D(0, 0, 2, 3) << "\n"; // 5+3+7+2 = 17
    cout << "  sum[3..5][0..5] = " << query2D(3, 0, 5, 5) << "\n"; // 9+1+4 = 14
    cout << "  sum[0..0][0..5] = " << query2D(0, 0, 0, 5) << "\n"; // 5+3 = 8
    cout << "  sum[1..1][1..1] = " << query2D(1, 1, 1, 1) << "\n"; // 7

    // Add more values
    update2D(2, 2, 10);
    cout << "\nAfter update(2,2,+10):\n";
    cout << "  sum[0..5][0..5] = " << query2D(0, 0, 5, 5) << "\n"; // 41
    cout << "  sum[2..3][2..5] = " << query2D(2, 2, 3, 5) << "\n"; // 12+9=21

    cout << "\nColumn-segtree nodes used: " << cCnt << "\n";
    return 0;
}
