/*
 * Full Working Template - Fenwick Tree Class
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct FenwickTree {
    int n;
    vector<int> bit;

    FenwickTree(int n) : n(n), bit(n + 1, 0) {}

    FenwickTree(vector<int>& arr) : n(arr.size()), bit(arr.size() + 1, 0) {
        for (int i = 0; i < n; i++) bit[i + 1] = arr[i];
        for (int i = 1; i <= n; i++) {
            int j = i + (i & (-i));
            if (j <= n) bit[j] += bit[i];
        }
    }

    // Add delta to index i (0-based)
    void update(int i, int delta) {
        for (i++; i <= n; i += i & (-i))
            bit[i] += delta;
    }

    // Prefix sum [0, i] (0-based)
    int query(int i) {
        int sum = 0;
        for (i++; i > 0; i -= i & (-i))
            sum += bit[i];
        return sum;
    }

    // Range sum [l, r] (0-based)
    int query(int l, int r) {
        return query(r) - (l > 0 ? query(l - 1) : 0);
    }

    // Point value at index i (0-based)
    int pointQuery(int i) {
        return query(i, i);
    }
};

int main() {
    vector<int> a = {3, 2, 5, 1, 4};
    FenwickTree ft(a);
    assert(ft.query(0, 4) == 15 && ft.query(1, 3) == 8);
    ft.update(2, 10);
    assert(ft.query(1, 3) == 18 && ft.pointQuery(2) == 15);
    cout << "Full Working Template: all checks passed\n";
    return 0;
}
