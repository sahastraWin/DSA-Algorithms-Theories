/*
 * QUESTION:
 * Heavy-Light Decomposition on Trie
 * Apply heavy-light decomposition (HLD) on a trie to efficiently
 * support path updates and queries between any two nodes in O(log^2 n).
 * Useful when each trie node has a value and we need sum/min/max on
 * root-to-node paths (e.g., XOR of all values on the path).
 * Input: Set of strings to insert; path queries between two string endpoints
 * Output: Aggregate (e.g. sum) on the path from root to query node
 *
 * INTUITION:
 * HLD on trees: decompose the tree into "heavy chains" (always follow
 * the child with the largest subtree). This guarantees at most O(log n)
 * chain switches on any root-to-node path.
 *
 * Applied to Trie:
 * 1. Build the trie normally (insert all strings).
 * 2. For each node, compute subtree_size (number of nodes in subtree).
 * 3. Identify the heavy child: child with the largest subtree_size.
 * 4. DFS to assign positions: heavy child gets pos+1 (consecutive),
 *    light children get new positions (chain break).
 * 5. Build a segment tree over the position array.
 * 6. Any root-to-node path query: walk up via HLD, query segment tree
 *    on each chain segment. At most O(log n) segment tree queries.
 *
 * Combined: O(log^2 n) per query (O(log n) chains × O(log n) per seg tree query).
 * With sparse table on chains: O(log n) per query.
 *
 * TC: O(n log^2 n) per query where n = total chars inserted
 * SC: O(n) — trie + HLD arrays + segment tree
 */

#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;

struct TrieNode {
    int children[ALPHA];
    int parent, sz, heavy, pos, val;
    TrieNode() : parent(-1), sz(1), heavy(-1), pos(-1), val(0) {
        fill(children, children+ALPHA, -1);
    }
};

struct HLDTrie {
    vector<TrieNode> nodes;
    vector<int> seg; // segment tree for sum queries
    int timer_ = 0;
    int root = 0;

    HLDTrie() { nodes.emplace_back(); }

    void insert(const string &s, int nodeVal) {
        int cur = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i]-'a';
            if (nodes[cur].children[c] == -1) {
                nodes[cur].children[c] = nodes.size();
                nodes.emplace_back();
                nodes.back().parent = cur;
            }
            cur = nodes[cur].children[c];
        }
        nodes[cur].val = nodeVal;
    }

    void dfs_size(int u) {
        nodes[u].sz = 1;
        int maxSz = 0;
        for (int c = 0; c < ALPHA; c++) {
            int v = nodes[u].children[c];
            if (v == -1) continue;
            dfs_size(v);
            nodes[u].sz += nodes[v].sz;
            if (nodes[v].sz > maxSz) { maxSz = nodes[v].sz; nodes[u].heavy = v; }
        }
    }

    void dfs_hld(int u) {
        nodes[u].pos = timer_++;
        // heavy child first (same chain)
        if (nodes[u].heavy != -1) dfs_hld(nodes[u].heavy);
        for (int c = 0; c < ALPHA; c++) {
            int v = nodes[u].children[c];
            if (v == -1 || v == nodes[u].heavy) continue;
            dfs_hld(v); // light child starts new chain
        }
    }

    void build() {
        int n = nodes.size();
        dfs_size(0); dfs_hld(0);
        seg.assign(4*n, 0);
        for (int i = 0; i < n; i++) seg_update(1, 0, n-1, nodes[i].pos, nodes[i].val);
    }

    void seg_update(int node, int l, int r, int pos, int v) {
        if (l == r) { seg[node] = v; return; }
        int mid = (l+r)/2;
        if (pos <= mid) seg_update(2*node, l, mid, pos, v);
        else seg_update(2*node+1, mid+1, r, pos, v);
        seg[node] = seg[2*node] + seg[2*node+1];
    }

    int seg_query(int node, int l, int r, int ql, int qr) {
        if (ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return seg[node];
        int mid = (l+r)/2;
        return seg_query(2*node,l,mid,ql,qr) + seg_query(2*node+1,mid+1,r,ql,qr);
    }

    // sum of values on path from root to node u
    int pathQuery(int u) {
        int n = nodes.size(), res = 0;
        // walk up to root via HLD chains
        while (u != -1) {
            // find chain top
            int top = u;
            while (nodes[top].parent != -1 && nodes[nodes[top].parent].heavy == top)
                top = nodes[top].parent;
            res += seg_query(1, 0, n-1, nodes[top].pos, nodes[u].pos);
            u = nodes[top].parent;
        }
        return res;
    }
};

int main() {
    HLDTrie ht;
    ht.insert("abc", 1);
    ht.insert("abd", 2);
    ht.insert("ab",  3);
    ht.build();
    // find node id for "abc" manually
    int cur = 0;
    for (char c : string("abc")) cur = ht.nodes[cur].children[c-'a'];
    cout << "Path sum root to 'abc' node: " << ht.pathQuery(cur) << "\n";
    return 0;
}
