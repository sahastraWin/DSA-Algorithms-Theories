/*
 * 2D Fenwick Tree
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct FenwickTree2D {
    int n, m;
    vector<vector<int>> bit;

    FenwickTree2D(int n, int m) : n(n), m(m), bit(n + 1, vector<int>(m + 1, 0)) {}

    // Point update at (r, c) with delta (0-based)
    void update(int r, int c, int delta) {
        for (int i = r + 1; i <= n; i += i & (-i))
            for (int j = c + 1; j <= m; j += j & (-j))
                bit[i][j] += delta;
    }

    // Prefix sum [0,0] to [r, c] (0-based)
    int query(int r, int c) {
        int sum = 0;
        for (int i = r + 1; i > 0; i -= i & (-i))
            for (int j = c + 1; j > 0; j -= j & (-j))
                sum += bit[i][j];
        return sum;
    }

    // Rectangle sum [r1,c1] to [r2,c2] (0-based)
    int query(int r1, int c1, int r2, int c2) {
        int res = query(r2, c2);
        if (r1 > 0) res -= query(r1 - 1, c2);
        if (c1 > 0) res -= query(r2, c1 - 1);
        if (r1 > 0 && c1 > 0) res += query(r1 - 1, c1 - 1);
        return res;
    }
};

int main() {
    FenwickTree2D ft(3, 3);
    ft.update(0, 0, 1); ft.update(1, 1, 5); ft.update(2, 2, 7);
    assert(ft.query(0, 0, 2, 2) == 13);
    assert(ft.query(1, 1, 2, 2) == 12);
    cout << "2D Fenwick Tree: all checks passed\n";
    return 0;
}
