/*
=============================================================================
  KRUSKAL'S ALGORITHM — Minimum Spanning Tree (Uses DSU/Union-Find)
=============================================================================
  Category      : Minimum Spanning Tree
  Function      : Find minimum cost tree connecting all vertices.
  Algorithm Type: Greedy (Uses DSU)

  INTUITION:
  Sort all edges by weight. Greedily add each edge if it doesn't form a CYCLE.
  Use DSU (Disjoint Set Union) to check/detect cycles in O(α(n)) ≈ O(1).

  ALGORITHM:
    Sort edges by weight ascending.
    For each edge (u, v, w) in sorted order:
      if find(u) != find(v):  // u and v are in different components
        union(u, v)           // merge components
        add edge to MST
        if MST has V-1 edges: done

  DSU OPTIMIZATIONS:
    Path compression: flatten the tree during find()
    Union by rank/size: always attach smaller tree under larger

  ADVANTAGE over Prim:
    Better for sparse graphs O(E log E), simpler to implement.
    Works naturally for edges given as a list.

  0-BASED indexing.
  TC: O(E log E) = O(E log V)
  SC: O(V)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rank_;
    int components;

    DSU(int n) : parent(n), rank_(n, 0), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]); // path compression
        return parent[x];
    }

    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false; // same component → would create cycle
        if (rank_[px] < rank_[py]) swap(px, py);
        parent[py] = px;
        if (rank_[px] == rank_[py]) rank_[px]++;
        components--;
        return true;
    }

    bool connected(int x, int y) { return find(x) == find(y); }
};

struct Edge {
    int u, v, w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

// Kruskal's MST — returns {total weight, MST edges}
pair<int, vector<Edge>> kruskalMST(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end()); // sort by weight
    DSU dsu(n);
    int totalWeight = 0;
    vector<Edge> mst;

    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mst.push_back(e);
            totalWeight += e.w;
            if ((int)mst.size() == n - 1) break; // MST complete
        }
    }

    return {totalWeight, mst};
}

// Kruskal's Maximum Spanning Tree (reverse sort)
pair<int, vector<Edge>> kruskalMaxST(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b){ return a.w > b.w; });
    DSU dsu(n);
    int totalWeight = 0;
    vector<Edge> mst;
    for (auto& e : edges)
        if (dsu.unite(e.u, e.v)) { mst.push_back(e); totalWeight += e.w; }
    return {totalWeight, mst};
}

// Check if graph has a spanning tree (connected)
bool hasSpanningTree(int n, vector<Edge>& edges) {
    DSU dsu(n);
    for (auto& e : edges) dsu.unite(e.u, e.v);
    return dsu.components == 1;
}

// Second Minimum Spanning Tree (find MST, then try replacing each edge)
int secondMST(int n, vector<Edge>& edges) {
    auto [minW, mst] = kruskalMST(n, edges);
    int secondMin = INT_MAX;
    // For each non-MST edge, try adding it and removing the maximum MST edge on the path
    // Simplified: for each non-MST edge (u,v,w), the second MST candidate
    // = minW - maxEdgeOnPath(u,v) + w
    // (Full implementation requires LCA + sparse table on MST)
    // Here we show the concept with brute force
    set<pair<int,int>> mstEdgeSet;
    for (auto& e : mst) { mstEdgeSet.insert({e.u,e.v}); mstEdgeSet.insert({e.v,e.u}); }
    for (auto& skip : mst) {
        // Build MST without this edge
        DSU dsu2(n);
        int weight = 0;
        int cnt = 0;
        for (auto& e : edges) {
            if (e.u==skip.u && e.v==skip.v && e.w==skip.w) continue;
            if (e.u==skip.v && e.v==skip.u && e.w==skip.w) continue;
            if (dsu2.unite(e.u, e.v)) { weight += e.w; cnt++; }
        }
        if (cnt == n-1) secondMin = min(secondMin, weight);
    }
    return secondMin;
}

int main() {
    cout << "===== Kruskal's MST (0-based) =====\n";
    int n = 6;
    vector<Edge> edges = {
        {0,1,4},{0,2,3},{1,2,1},{1,3,2},{2,3,4},{3,4,2},{4,5,6},{2,5,5}
    };
    cout << "Edges: ";
    for (auto& e : edges) cout << e.u<<"-"<<e.v<<"("<<e.w<<") "; cout << "\n";

    auto [w, mst] = kruskalMST(n, edges);
    cout << "\nMST:\n";
    for (auto& e : mst) cout << "  " << e.u << " -- " << e.v << " (w=" << e.w << ")\n";
    cout << "Total weight = " << w << "\n";
    cout << "Edges in MST = " << mst.size() << " (expect " << n-1 << ")\n";

    cout << "\n===== Maximum Spanning Tree =====\n";
    auto [maxW, maxMst] = kruskalMaxST(n, edges);
    cout << "Max ST total weight = " << maxW << "\n";
    cout << "Max ST edges: ";
    for (auto& e : maxMst) cout << e.u<<"-"<<e.v<<"("<<e.w<<") "; cout << "\n";

    cout << "\n===== DSU Operations =====\n";
    DSU dsu(6);
    cout << "Initial: 6 components\n";
    dsu.unite(0,1); cout << "After unite(0,1): " << dsu.components << " components\n";
    dsu.unite(2,3); cout << "After unite(2,3): " << dsu.components << " components\n";
    dsu.unite(0,3); cout << "After unite(0,3): " << dsu.components << " components\n";
    cout << "find(1)=" << dsu.find(1) << " find(2)=" << dsu.find(2) << " (same root)\n";
    cout << "connected(1,2): " << (dsu.connected(1,2) ? "YES" : "NO") << "\n";
    cout << "connected(1,4): " << (dsu.connected(1,4) ? "YES" : "NO") << "\n";

    cout << "\n===== Second Minimum Spanning Tree =====\n";
    int second = secondMST(n, edges);
    cout << "Min MST weight  = " << w << "\n";
    cout << "Second MST weight = " << second << "\n";

    return 0;
}
