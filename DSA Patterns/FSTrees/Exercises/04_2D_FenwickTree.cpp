/*
=============================================================================
QUESTION:
    Implement a 2D Fenwick Tree (BIT) on an R x C grid that supports:
    1. Point Update    : Add val to cell (r, c)
    2. 2D Prefix Sum   : Sum of all cells in [0..r][0..c]
    3. Rectangle Query : Sum of cells in sub-rectangle [r1..r2][c1..c2]
    All in O(log R * log C).

INTUITION:
    Extend the 1D BIT idea across two dimensions.

    1D BIT recap:
      update(i): walk UP via i += i & (-i)
      query(i):  walk DOWN via i -= i & (-i)

    2D BIT:
      Treat each row as a 1D BIT, and those row-BITs are themselves
      organised as a BIT across rows.

      UPDATE (r, c):
        Outer loop: i = r+1; while i <= R → i += i & (-i)   [row dimension]
          Inner loop: j = c+1; while j <= C → j += j & (-j) [col dimension]
            tree[i][j] += val

      QUERY prefix [0..r][0..c]:
        Outer loop: i = r+1; while i > 0 → i -= i & (-i)
          Inner loop: j = c+1; while j > 0 → j -= j & (-j)
            sum += tree[i][j]

    RECTANGLE SUM [r1..r2][c1..c2] (inclusion-exclusion on 2D prefix):
      = prefix(r2,c2) - prefix(r1-1,c2) - prefix(r2,c1-1) + prefix(r1-1,c1-1)

    0-INDEXED EXTERNALLY, 1-INDEXED INTERNALLY (shift by +1 inside loops).

TC: Update        → O(log R * log C)
    Prefix Sum    → O(log R * log C)
    Rectangle Sum → O(log R * log C)
SC: O(R * C)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct BIT2D {
    int R, C;
    vector<vector<ll>> tree;

    BIT2D(int R, int C) : R(R), C(C), tree(R + 1, vector<ll>(C + 1, 0LL)) {}

    // Point update at (r, c) — 0-indexed
    void update(int r, int c, ll val) {
        for (int i = r + 1; i <= R; i += i & (-i))
            for (int j = c + 1; j <= C; j += j & (-j))
                tree[i][j] += val;
    }

    // Prefix sum [0..r][0..c] — 0-indexed
    ll query(int r, int c) {
        ll sum = 0;
        for (int i = r + 1; i > 0; i -= i & (-i))
            for (int j = c + 1; j > 0; j -= j & (-j))
                sum += tree[i][j];
        return sum;
    }

    // Rectangle sum [r1..r2][c1..c2] — 0-indexed
    ll query(int r1, int c1, int r2, int c2) {
        ll res = query(r2, c2);
        if (r1 > 0) res -= query(r1 - 1, c2);
        if (c1 > 0) res -= query(r2, c1 - 1);
        if (r1 > 0 && c1 > 0) res += query(r1 - 1, c1 - 1);
        return res;
    }
};

int main() {
    /*
     Grid (0-indexed):
      1  2  3  4
      5  6  7  8
      9 10 11 12
     13 14 15 16
    */
    int R = 4, C = 4;
    vector<vector<int>> grid = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    BIT2D bit(R, C);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            bit.update(i, j, grid[i][j]);

    cout << "Prefix sums:\n";
    cout << "  prefix[0][0] = " << bit.query(0, 0) << "\n";    // 1
    cout << "  prefix[1][1] = " << bit.query(1, 1) << "\n";    // 1+2+5+6=14
    cout << "  prefix[3][3] = " << bit.query(3, 3) << "\n";    // 136

    cout << "\nRectangle sums:\n";
    cout << "  rect[1..2][1..2] = " << bit.query(1, 1, 2, 2) << "\n"; // 6+7+10+11=34
    cout << "  rect[0..1][0..3] = " << bit.query(0, 0, 1, 3) << "\n"; // rows 0-1 total=36
    cout << "  rect[2..3][2..3] = " << bit.query(2, 2, 3, 3) << "\n"; // 11+12+15+16=54

    bit.update(2, 2, 100);
    cout << "\nAfter update(2,2,+100):\n";
    cout << "  rect[2..3][2..3] = " << bit.query(2, 2, 3, 3) << "\n"; // 54+100=154
    cout << "  prefix[3][3]     = " << bit.query(3, 3) << "\n";        // 136+100=236
    return 0;
}
