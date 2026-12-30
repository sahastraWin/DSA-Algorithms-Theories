/*
 * Advanced - Fenwick Tree for Range Update + Range Query
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct FenwickRangeRange {
    int n;
    vector<long long> bit1, bit2;

    FenwickRangeRange(int n) : n(n), bit1(n + 2, 0), bit2(n + 2, 0) {}

    void add(vector<long long>& bit, int i, long long v) {
        for (i++; i <= n; i += i & (-i)) bit[i] += v;
    }

    long long sum(vector<long long>& bit, int i) {
        long long s = 0;
        for (i++; i > 0; i -= i & (-i)) s += bit[i];
        return s;
    }

    // Range update: add val to [l, r] (0-based)
    void rangeUpdate(int l, int r, long long val) {
        add(bit1, l, val);
        add(bit1, r + 1, -val);
        add(bit2, l, val * (l - 1));
        add(bit2, r + 1, -val * r);
    }

    long long prefixSum(int i) {
        return sum(bit1, i) * i - sum(bit2, i);
    }

    // Range query [l, r] (0-based)
    long long rangeQuery(int l, int r) {
        return prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0);
    }
};

int main() {
    FenwickRangeRange ft(6);
    ft.rangeUpdate(1, 4, 5);
    ft.rangeUpdate(3, 5, 2);
    assert(ft.rangeQuery(0, 5) == 26);
    assert(ft.rangeQuery(3, 4) == 14);
    cout << "Advanced: all checks passed\n";
    return 0;
}
