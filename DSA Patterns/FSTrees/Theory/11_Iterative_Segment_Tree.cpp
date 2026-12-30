/*
 * Iterative (Bottom-Up) Segment Tree - Fastest in Practice
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTreeIterative {
    int n;
    vector<int> tree;

    SegTreeIterative(int n) : n(n), tree(2 * n, 0) {}

    SegTreeIterative(vector<int>& arr) : n(arr.size()), tree(2 * arr.size(), 0) {
        // Load leaves (0-based arr → tree[n..2n-1])
        for (int i = 0; i < n; i++)
            tree[n + i] = arr[i];
        // Build internal nodes bottom-up
        for (int i = n - 1; i >= 1; i--)
            tree[i] = tree[2 * i] + tree[2 * i + 1];
    }

    // Point update at index i (0-based)
    void update(int i, int val) {
        tree[i + n] = val;
        for (i = (i + n) >> 1; i >= 1; i >>= 1)
            tree[i] = tree[2 * i] + tree[2 * i + 1];
    }

    // Range query [l, r] (0-based, inclusive)
    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += tree[l++];
            if (r & 1) res += tree[--r];
        }
        return res;
    }
};

int main() {
    vector<int> a = {1, 3, 5, 7, 9, 11};
    SegTreeIterative st(a);
    assert(st.query(1, 3) == 15);
    st.update(1, 10);
    assert(st.query(0, 5) == 43);
    cout << "Iterative (Bottom-Up) Segment Tree: all checks passed\n";
    return 0;
}
