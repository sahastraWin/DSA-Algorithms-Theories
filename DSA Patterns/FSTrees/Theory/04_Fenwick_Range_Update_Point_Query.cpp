/*
 * Advanced - Fenwick Tree for Range Update + Point Query
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct FenwickRangeUpdate {
    int n;
    vector<long long> bit;

    FenwickRangeUpdate(int n) : n(n), bit(n + 2, 0) {}

    void update(int i, long long delta) {
        for (i++; i <= n; i += i & (-i))
            bit[i] += delta;
    }

    // Range update: add val to all elements in [l, r] (0-based)
    void rangeUpdate(int l, int r, long long val) {
        update(l, val);
        if (r + 1 < n) update(r + 1, -val);
    }

    // Point query: value at index i after all updates (0-based)
    long long pointQuery(int i) {
        long long sum = 0;
        for (i++; i > 0; i -= i & (-i))
            sum += bit[i];
        return sum;
    }
};

int main() {
    FenwickRangeUpdate ft(6);
    ft.rangeUpdate(1, 4, 5);
    ft.rangeUpdate(3, 5, 2);
    assert(ft.pointQuery(0) == 0 && ft.pointQuery(1) == 5 && ft.pointQuery(3) == 7 && ft.pointQuery(5) == 2);
    cout << "Advanced: all checks passed\n";
    return 0;
}
