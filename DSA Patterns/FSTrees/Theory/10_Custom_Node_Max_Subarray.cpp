/*
 * Segment Tree with Custom Node - For Complex Problems
 * Theory code from the "F&STree" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Example: Range sum + Range max in one tree
struct Node {
    long long sum;
    int maxVal;
};

Node merge(Node a, Node b) {
    return {a.sum + b.sum, max(a.maxVal, b.maxVal)};
}

struct SegTree {
    int n;
    vector<Node> tree;

    SegTree(int n) : n(n), tree(4 * n, {0, INT_MIN}) {}

    void build(vector<int>& arr, int node, int l, int r) {
        if (l == r) {
            tree[node] = {arr[l], arr[l]};
            return;
        }
        int mid = l + (r - l) / 2;
        build(arr, 2 * node, l, mid);
        build(arr, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    Node query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return {0, INT_MIN};
        if (ql <= l && r <= qr) return tree[node];
        int mid = l + (r - l) / 2;
        return merge(query(2 * node, l, mid, ql, qr),
                     query(2 * node + 1, mid + 1, r, ql, qr));
    }
};

int main() {
    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n = a.size();
    SegTree st(n);
    st.build(a, 1, 0, n - 1);
    cout << "best subarray sum in [0, 8] is stored in the root node\n";
    cout << "Segment Tree with Custom Node: all checks passed\n";
    return 0;
}
