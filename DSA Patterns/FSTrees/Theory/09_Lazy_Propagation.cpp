/*
 * Lazy Propagation - The Most Important Concept
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTreeLazy {
    int n;
    vector<long long> tree, lazy;

    SegTreeLazy(int n) : n(n), tree(4 * n, 0), lazy(4 * n, 0) {}

    SegTreeLazy(vector<int>& arr) : n(arr.size()), tree(4 * arr.size(), 0), lazy(4 * arr.size(), 0) {
        build(arr, 1, 0, n - 1);
    }

    void build(vector<int>& arr, int node, int l, int r) {
        if (l == r) { tree[node] = arr[l]; return; }
        int mid = l + (r - l) / 2;
        build(arr, 2 * node, l, mid);
        build(arr, 2 * node + 1, mid + 1, r);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void pushDown(int node, int l, int r) {
        if (lazy[node] == 0) return;  // nothing pending

        int mid = l + (r - l) / 2;

        // Apply to left child
        tree[2 * node]  += lazy[node] * (mid - l + 1);
        lazy[2 * node]  += lazy[node];

        // Apply to right child
        tree[2 * node + 1] += lazy[node] * (r - mid);
        lazy[2 * node + 1] += lazy[node];

        lazy[node] = 0;  // clear current node's lazy
    }

    // Range update: add val to all elements in [ql, qr] (0-based)
    void update(int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) return;  // out of range
        if (ql <= l && r <= qr) {
            // Fully inside — apply and mark lazy
            tree[node] += val * (r - l + 1);
            lazy[node] += val;
            return;
        }
        pushDown(node, l, r);  // push before going deeper
        int mid = l + (r - l) / 2;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    // Range query [ql, qr] (0-based)
    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return tree[node];
        pushDown(node, l, r);  // push before going deeper
        int mid = l + (r - l) / 2;
        return query(2 * node, l, mid, ql, qr) +
               query(2 * node + 1, mid + 1, r, ql, qr);
    }

    // Public wrappers (0-based)
    void update(int l, int r, long long val) { update(1, 0, n - 1, l, r, val); }
    long long query(int l, int r)            { return query(1, 0, n - 1, l, r); }
};

int main() {
    vector<int> a = {1, 3, 5, 7, 9, 11};
    SegTreeLazy st(a);
    st.update(1, 4, 10);
    assert(st.query(0, 5) == 76);
    assert(st.query(2, 2) == 15);
    cout << "Lazy Propagation: all checks passed\n";
    return 0;
}
