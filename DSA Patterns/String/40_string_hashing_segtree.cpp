/*
 * QUESTION:
 * String Hashing + Segment Tree
 * Combine polynomial hashing with a segment tree to support:
 *   1. Point update: change s[i] to a new character.
 *   2. Range hash query: compute hash of s[l..r] in O(log n).
 * This allows O(log n) substring comparison even after updates.
 * Input: String s, updates and hash queries
 * Output: Hash of queried substrings
 *
 * INTUITION:
 * Static rolling hash supports O(1) range queries but breaks on updates
 * (because all prefix hashes downstream of the changed index shift).
 *
 * Solution: store the hash of each individual character in a segment tree.
 * Each leaf node i holds hash of s[i] = (s[i]-'a'+1) * BASE^0 = val(s[i]).
 * Each internal node stores the COMBINED hash of its range.
 *
 * Merge two child hashes:
 *   hash(left range of length L) + hash(right range) =
 *   hash_left * BASE^(right_len) + hash_right
 * (We shift the left hash by right_len positions and add the right hash.)
 *
 * This is the same as concatenation of polynomial hashes:
 *   hash("ab") = hash("a") * BASE + hash("b")
 *
 * Point update: update leaf and propagate up → O(log n).
 * Range query: combine segment hashes bottom-up → O(log n).
 *
 * Use case: palindrome check after updates, pattern matching with updates.
 *
 * TC: O(n) build, O(log n) per update or query
 * SC: O(n) — segment tree of size 4n
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7, BASE = 31;

long long pw[100005];

void precompute(int n) {
    pw[0] = 1;
    for (int i = 1; i <= n; i++) pw[i] = pw[i-1] * BASE % MOD;
}

struct Node {
    long long hash_;
    int len;
};

Node combine(Node L, Node R) {
    return {(L.hash_ * pw[R.len] + R.hash_) % MOD, L.len + R.len};
}

struct SegTree {
    int n;
    vector<Node> tree;

    SegTree(const string &s) : n(s.size()), tree(4*s.size()) {
        build(s, 1, 0, n-1);
    }

    void build(const string &s, int node, int l, int r) {
        if (l == r) { tree[node] = {(s[l]-'a'+1), 1}; return; }
        int mid = (l+r)/2;
        build(s, 2*node, l, mid);
        build(s, 2*node+1, mid+1, r);
        tree[node] = combine(tree[2*node], tree[2*node+1]);
    }

    void update(int node, int l, int r, int pos, char c) {
        if (l == r) { tree[node] = {(c-'a'+1), 1}; return; }
        int mid = (l+r)/2;
        if (pos <= mid) update(2*node, l, mid, pos, c);
        else update(2*node+1, mid+1, r, pos, c);
        tree[node] = combine(tree[2*node], tree[2*node+1]);
    }

    Node query(int node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return tree[node];
        int mid = (l+r)/2;
        if (qr <= mid) return query(2*node, l, mid, ql, qr);
        if (ql > mid) return query(2*node+1, mid+1, r, ql, qr);
        return combine(query(2*node, l, mid, ql, qr),
                       query(2*node+1, mid+1, r, ql, qr));
    }

    void update(int pos, char c) { update(1, 0, n-1, pos, c); }
    long long query(int l, int r) { return query(1, 0, n-1, l, r).hash_; }
};

int main() {
    precompute(100000);
    string s = "abcabc";
    SegTree st(s);
    cout << st.query(0, 2) << "\n"; // hash of "abc"
    cout << st.query(3, 5) << "\n"; // hash of "abc" — should match
    cout << (st.query(0,2) == st.query(3,5) ? "Equal" : "Not Equal") << "\n"; // Equal

    st.update(3, 'x'); // s becomes "abcxbc"
    cout << (st.query(0,2) == st.query(3,5) ? "Equal" : "Not Equal") << "\n"; // Not Equal
    return 0;
}
