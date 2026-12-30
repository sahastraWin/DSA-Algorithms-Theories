#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 13. HEAVY-LIGHT DECOMPOSITION (HLD)
// ============================================================================
/*
INTUITION:
  HLD decomposes a tree into CHAINS such that any root-to-leaf path
  passes through at most O(log n) chains. This lets us answer
  PATH QUERIES in O(log² n) using a segment tree on each chain.

  HEAVY EDGE: for each node u, the child with the LARGEST subtree is the
  "heavy child." The edge to it is a "heavy edge."
  LIGHT EDGE: all other edges.

  HEAVY PATH: start from a node, always follow the heavy edge downward.
  Each light edge "jump" at least DOUBLES the subtree size → O(log n) jumps.

  STEP 1 (DFS1): compute subtree sizes, identify heavy children.
  STEP 2 (DFS2): assign positions to nodes (heavy path nodes are contiguous).
                 Each heavy chain is a contiguous segment in the position array.

  PATH QUERY (u, v):
    While u and v are on different chains: process the chain containing the
    shallower chain-top using a segment tree, then jump to the parent of the chain.
    Once on the same chain: process the remaining segment.

  Think: HLD turns a tree path into a sequence of O(log n) contiguous
  array segments. A segment tree handles each segment in O(log n).
  Total: O(log² n) per path query. Like cutting a long winding path into
  a few straight highway segments that a car (segment tree) can drive quickly.
*/
struct HLD {
    int n, timer_;
    vector<int> parent, depth, heavy, head, pos, sz;
    vector<vector<int>> adj;
    vector<ll> segtree;

    HLD(int n) : n(n), timer_(0), parent(n,-1), depth(n,0),
                 heavy(n,-1), head(n,0), pos(n,0), sz(n,1),
                 adj(n), segtree(4*n, 0) {}

    void addEdge(int u, int v){ adj[u].push_back(v); adj[v].push_back(u); }

    // DFS1: compute subtree sizes and heavy children
    int dfs1(int u, int par, int dep) {
        parent[u] = par; depth[u] = dep; sz[u] = 1;
        int maxSz = 0;
        for (int v : adj[u]) {
            if (v == par) continue;
            sz[u] += dfs1(v, u, dep + 1);
            if (sz[v] > maxSz) { maxSz = sz[v]; heavy[u] = v; }
        }
        return sz[u];
    }

    // DFS2: assign positions; heavy children stay in same chain
    void dfs2(int u, int h) {
        head[u] = h; pos[u] = timer_++;
        if (heavy[u] != -1) dfs2(heavy[u], h);  // continue same chain
        for (int v : adj[u])
            if (v != parent[u] && v != heavy[u])
                dfs2(v, v); // light edge: v starts a new chain
    }

    void build(int root) { dfs1(root, -1, 0); dfs2(root, root); }

    // Segment tree operations (sum)
    void segUpdate(int node, int lo, int hi, int idx, ll val) {
        if (lo == hi) { segtree[node] = val; return; }
        int mid = (lo+hi)/2;
        if (idx <= mid) segUpdate(2*node, lo, mid, idx, val);
        else            segUpdate(2*node+1, mid+1, hi, idx, val);
        segtree[node] = segtree[2*node] + segtree[2*node+1];
    }
    ll segQuery(int node, int lo, int hi, int l, int r) {
        if (r<lo||hi<l) return 0;
        if (l<=lo&&hi<=r) return segtree[node];
        int mid=(lo+hi)/2;
        return segQuery(2*node,lo,mid,l,r)+segQuery(2*node+1,mid+1,hi,l,r);
    }
    void update(int u, ll val) { segUpdate(1, 0, n-1, pos[u], val); }

    // Path sum query from u to v
    ll pathQuery(int u, int v) {
        ll res = 0;
        while (head[u] != head[v]) {             // while on different chains
            if (depth[head[u]] < depth[head[v]]) swap(u, v); // u deeper chain
            res += segQuery(1, 0, n-1, pos[head[u]], pos[u]); // query this chain
            u = parent[head[u]];                 // jump to parent of chain-top
        }
        if (depth[u] > depth[v]) swap(u, v);
        res += segQuery(1, 0, n-1, pos[u], pos[v]); // same chain: query segment
        return res;
    }
};
/*
  Build: TC: O(n), SC: O(n)
  Update: TC: O(log n)
  Path Query: TC: O(log² n)  — O(log n) chains × O(log n) seg tree
  SC: O(n)
*/

int main() {
    cout << "===== 13. HEAVY-LIGHT DECOMPOSITION =====\n";
    HLD hld(7);
    auto addHLD=[&](int u,int v){hld.addEdge(u,v);};
    addHLD(0,1);addHLD(0,2);addHLD(1,3);addHLD(1,4);addHLD(2,5);addHLD(2,6);
    hld.build(0);
    hld.update(0,3); hld.update(1,2); hld.update(3,5);
    cout << "Path sum 3->0: " << hld.pathQuery(3,0) << "\n"; // 5+2+3=10
    return 0;
}
