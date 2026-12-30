#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 16. MO'S ALGORITHM ON TREES
// ============================================================================
/*
INTUITION:
  Mo's algorithm processes offline range queries on an ARRAY in O((n+q)√n).
  For TREE PATH queries, we first flatten the tree using an EULER TOUR,
  then apply Mo's algorithm on the resulting array.

  EULER TOUR FLATTENING:
    Record every node TWICE: once on entry (in[u]) and once on exit (out[u]).
    For a path from u to v (u is an ancestor of v or via LCA):
      Nodes on the path appear in the range [in[u], in[v]] in the euler tour.
      But we also need to handle the case where LCA(u,v) is neither u nor v.

  MO'S ORDERING: sort queries by (in[l] / √n, in[r]) for cache efficiency.
  Maintain a frequency array and a counter for distinct values.
  For each query, expand/contract the window by adding/removing nodes.

  LCA TRICK: for path queries from u to v:
    If in[u] > in[v], swap u and v.
    If LCA(u,v) == u: query euler_tour[in[u] .. in[v]].
    Else: query euler_tour[out[u] .. in[v]], then add LCA(u,v).

  Think: Mo's + Euler Tour is like creating a "1D projection" of all
  tree paths. Once projected, Mo's sliding window handles all queries
  in O((n+q)√n) time with O(√n) block-size optimization.
*/
struct MoOnTrees {
    int n, LOG;
    vector<int> eulerArr, in_, out_;  // Euler tour arrays
    vector<vector<int>> adj, up;      // adjacency + binary lifting
    vector<int> depth_;
    int timerMo;

    MoOnTrees(int n) : n(n), LOG(17), eulerArr(2*n), in_(n), out_(n),
                       adj(n), up(n, vector<int>(17, 0)), depth_(n, 0),
                       timerMo(0) {}

    void addEdge(int u, int v){ adj[u].push_back(v); adj[v].push_back(u); }

    void dfs(int u, int par, int dep) {
        depth_[u] = dep;
        up[u][0] = (par == -1) ? u : par;
        for (int j = 1; j < LOG; j++) up[u][j] = up[up[u][j-1]][j-1];
        in_[u] = timerMo; eulerArr[timerMo++] = u;
        for (int v : adj[u]) if (v != par) dfs(v, u, dep + 1);
        out_[u] = timerMo; eulerArr[timerMo++] = u;
    }

    int lca(int u, int v) {
        if (depth_[u] < depth_[v]) swap(u, v);
        int diff = depth_[u] - depth_[v];
        for (int j = 0; j < LOG; j++) if ((diff>>j)&1) u = up[u][j];
        if (u == v) return u;
        for (int j = LOG-1; j >= 0; j--) if (up[u][j] != up[v][j]) { u=up[u][j]; v=up[v][j]; }
        return up[u][0];
    }

    struct Query { int l, r, lca, idx; };

    // Process queries: count distinct values on each path
    vector<int> processQueries(vector<int>& nodeVal,
                               vector<pair<int,int>>& queries) {
        int q = queries.size();
        int block = max(1, (int)sqrt(2*n));

        vector<Query> qs(q);
        for (int i = 0; i < q; i++) {
            int u = queries[i].first, v = queries[i].second;
            if (in_[u] > in_[v]) swap(u, v);
            int l = lca(u, v);
            if (l == u) qs[i] = {in_[u], in_[v], -1, i};
            else        qs[i] = {out_[u], in_[v], l, i};
        }

        sort(qs.begin(), qs.end(), [&](const Query& a, const Query& b) {
            if (a.l/block != b.l/block) return a.l/block < b.l/block;
            return (a.l/block % 2 == 0) ? a.r < b.r : a.r > b.r;
        });

        vector<int> freq(n, 0), ans(q), onPath(2*n, 0);
        int distinct = 0;
        auto add = [&](int node) {
            if (onPath[node]++ == 0 && ++freq[nodeVal[node]] == 1) distinct++;
        };
        auto rem = [&](int node) {
            if (--onPath[node] == 0 && --freq[nodeVal[node]] == 0) distinct--;
        };

        int curL = qs[0].l, curR = qs[0].l - 1;
        for (auto& q : qs) {
            while (curR < q.r) add(eulerArr[++curR]);
            while (curL > q.l) add(eulerArr[--curL]);
            while (curR > q.r) rem(eulerArr[curR--]);
            while (curL < q.l) rem(eulerArr[curL++]);
            int res = distinct;
            if (q.lca != -1) { add(q.lca); res = distinct; rem(q.lca); }
            ans[q.idx] = res;
        }
        return ans;
    }
};
/*
  Build:   TC: O(n log n)
  Queries: TC: O((n + q) * sqrt(n))
  SC:      O(n + q)
*/

int main() {
    cout << "===== 16. MO'S ON TREES =====\n";
    MoOnTrees mot(5);
    mot.addEdge(0,1);mot.addEdge(0,2);mot.addEdge(1,3);mot.addEdge(1,4);
    mot.dfs(0,-1,0);
    vector<int> nodeVal={1,2,1,3,2};
    vector<pair<int,int>> queries={{0,3},{1,4},{0,4}};
    auto moRes = mot.processQueries(nodeVal, queries);
    cout << "Distinct on path 0-3: " << moRes[0] << "\n"; // 2 (1,2,3)
    cout << "Distinct on path 1-4: " << moRes[1] << "\n"; // 2 (2,3)
    return 0;
}
