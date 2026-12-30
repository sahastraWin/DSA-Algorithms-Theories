/*
=============================================================================
        GREEDY PATTERN 4: KRUSKAL'S ALGORITHM — MST
=============================================================================
INTUITION:
  Build the MST by greedily adding the cheapest edge that doesn't form a cycle.
  Sort ALL edges by weight, then process cheapest first.
  Use DSU (Disjoint Set Union) to check/prevent cycles efficiently.

  GREEDY CHOICE: among all edges not yet in the MST that don't create a cycle,
  pick the cheapest one.

  ALGORITHM:
    1. Sort all edges by weight.
    2. For each edge (cheapest first): if endpoints are in different components,
       add it to MST and merge the components.
    3. Stop when n-1 edges are added.

  TC: O(E log E) — sorting; DSU ops nearly O(1)
  SC: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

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
ll kruskal(int n, vector<tuple<int,int,int>>& edges) {
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    ll mstWeight = 0;
    int edgesUsed = 0;
    for (auto& [w, u, v] : edges) {
        if (dsu.unite(u, v)) {
            mstWeight += w;
            if (++edgesUsed == n - 1) break;
        }
    }
    return mstWeight;
}

int main() {
    // edges: (weight, u, v)
    vector<tuple<int,int,int>> edges = {{1,0,1},{2,0,2},{3,1,2},{4,1,3},{5,2,3}};
    cout << "MST weight (Kruskal): " << kruskal(4, edges) << "\n"; // Expected: 7

    return 0;
}
