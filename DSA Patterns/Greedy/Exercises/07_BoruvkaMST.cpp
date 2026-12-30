/*
=============================================================================
        GREEDY PATTERN 7: BORŮVKA'S ALGORITHM — MST
=============================================================================
INTUITION:
  Borůvka's builds the MST in PARALLEL: in each phase, every component
  simultaneously finds and adds its cheapest outgoing edge.

  ALGORITHM:
    1. Start: each vertex is its own component.
    2. Each phase:
         For each component, find the minimum weight edge going to a DIFFERENT component.
         Add all such edges to the MST (minimum crossing edges — safe by cut property).
         Merge components using DSU.
    3. Repeat until only one component remains.

  Each phase HALVES the number of components -> O(log V) phases.
  Each phase takes O(E). Total: O(E log V).

  TC: O(E log V)
  SC: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int INF = 1e9;

struct DSU {
    vector<int> par, rnk;
    DSU(int n) : par(n), rnk(n, 0) { iota(par.begin(), par.end(), 0); }
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        if (rnk[px] < rnk[py]) swap(px, py);
        par[py] = px;
        if (rnk[px] == rnk[py]) rnk[px]++;
        return true;
    }
};

// edges: vector of (weight, u, v)
ll boruvka(int n, vector<tuple<int,int,int>>& edges) {
    DSU dsu(n);
    ll mstWeight = 0;
    int components = n;

    while (components > 1) {
        vector<tuple<int,int,int>> cheapest(n, {INF, -1, -1});

        for (auto& [w, u, v] : edges) {
            int pu = dsu.find(u), pv = dsu.find(v);
            if (pu == pv) continue;
            if (w < get<0>(cheapest[pu])) cheapest[pu] = {w, u, v};
            if (w < get<0>(cheapest[pv])) cheapest[pv] = {w, u, v};
        }
        for (int i = 0; i < n; i++) {
            auto& [w, u, v] = cheapest[i];
            if (u == -1) continue;
            if (dsu.unite(u, v)) {
                mstWeight += w;
                components--;
            }
        }
    }
    return mstWeight;
}

int main() {
    vector<tuple<int,int,int>> edges = {{1,0,1},{2,0,2},{3,1,2},{4,1,3},{5,2,3}};
    cout << "MST weight (Boruvka): " << boruvka(4, edges) << "\n"; // Expected: 7

    return 0;
}
