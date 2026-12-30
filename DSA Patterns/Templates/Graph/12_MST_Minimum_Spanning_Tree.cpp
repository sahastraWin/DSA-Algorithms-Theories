/*
===========================================================
PROBLEM:
Given a connected undirected weighted graph with n nodes
(0-indexed) and m edges, find the Minimum Spanning Tree (MST).
MST: a subset of edges that connects all nodes with minimum
total weight, containing exactly n-1 edges.

Example:
  n=4, edges: 0-1(10), 0-2(6), 0-3(5), 1-3(15), 2-3(4)
  MST edges: 2-3(4), 0-3(5), 0-1(10)  Total: 19

===========================================================
INTUITION (How to think):

KRUSKAL'S ALGORITHM:
- Sort all edges by weight ascending.
- Greedily add an edge if it connects two DIFFERENT components
  (use DSU to check/merge components).
- Skip edges that connect nodes already in the same component
  (would form a cycle).
- Stop when we have n-1 edges.
- Works well when E << V² (sparse graphs).

PRIM'S ALGORITHM:
- Start with any node; grow MST one edge at a time.
- Maintain a min-heap of edges from current MST to outside nodes.
- Always pick the minimum weight edge that adds a new node.
- Similar to Dijkstra but tracks edge weight, not path distance.
- Works well for dense graphs.

KEY DIFFERENCE:
- Kruskal: edge-centric, sorts all edges globally.
- Prim: node-centric, grows from a starting node.
- Both give same MST weight (might differ in structure for ties).

===========================================================
TIME  COMPLEXITY:
  Kruskal: O(E log E) — dominated by sorting
  Prim:    O((V + E) log V) — using priority queue
SPACE COMPLEXITY: O(V + E) for both
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// DSU for Kruskal
struct DSU {
    vector<int> parent, rank_;
    DSU(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return false;
        if (rank_[pu] < rank_[pv]) swap(pu, pv);
        parent[pv] = pu;
        if (rank_[pu] == rank_[pv]) rank_[pu]++;
        return true;
    }
};

// ========== KRUSKAL'S MST ==========
// edges: {weight, u, v}
pair<int, vector<pair<int,int>>> kruskalMST(int n, vector<tuple<int,int,int>>& edges) {
    sort(edges.begin(), edges.end()); // sort by weight
    DSU dsu(n);
    int totalWeight = 0;
    vector<pair<int,int>> mstEdges;

    for (int i = 0; i < (int)edges.size(); i++) {
        auto [w, u, v] = edges[i];
        if (dsu.unite(u, v)) {
            totalWeight += w;
            mstEdges.push_back({u, v});
            if ((int)mstEdges.size() == n - 1) break; // MST complete
        }
    }
    return {totalWeight, mstEdges};
}

// ========== PRIM'S MST ==========
// adjW[u] = {v, weight}
pair<int, vector<pair<int,int>>> primMST(int n, vector<vector<pair<int,int>>>& adjW) {
    vector<bool> inMST(n, false);
    // min-heap: {weight, to, from}
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;

    int totalWeight = 0;
    vector<pair<int,int>> mstEdges;

    // Start from node 0
    pq.push({0, 0, -1}); // weight=0, node=0, parent=-1

    while (!pq.empty() && (int)mstEdges.size() < n - 1) {
        auto [w, u, parent] = pq.top();
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += w;
        if (parent != -1) mstEdges.push_back({parent, u});

        for (int i = 0; i < (int)adjW[u].size(); i++) {
            int v = adjW[u][i].first, wt = adjW[u][i].second;
            if (!inMST[v]) {
                pq.push({wt, v, u});
            }
        }
    }
    return {totalWeight, mstEdges};
}

// ========== PRIM'S O(V²) FOR DENSE GRAPHS ==========
// Better when E ≈ V²; uses simple array instead of heap
pair<int, vector<int>> primDense(int n, vector<vector<int>>& costMatrix) {
    // costMatrix[u][v] = weight (INF if no edge)
    vector<int> key(n, INT_MAX), parent(n, -1);
    vector<bool> inMST(n, false);
    key[0] = 0;

    for (int iter = 0; iter < n; iter++) {
        // Find min-key vertex not in MST
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!inMST[i] && (u == -1 || key[i] < key[u])) u = i;

        inMST[u] = true;

        for (int v = 0; v < n; v++) {
            if (!inMST[v] && costMatrix[u][v] != INT_MAX && costMatrix[u][v] < key[v]) {
                key[v] = costMatrix[u][v];
                parent[v] = u;
            }
        }
    }

    int total = 0;
    for (int i = 1; i < n; i++) total += key[i];
    return {total, parent};
}

int main() {
    int n = 4;

    // Kruskal
    {
        vector<tuple<int,int,int>> edges = {
            {10,0,1},{6,0,2},{5,0,3},{15,1,3},{4,2,3}
        };
        auto [w, mst] = kruskalMST(n, edges);
        cout << "Kruskal MST weight: " << w << "\n";
        cout << "Edges: ";
        for (auto [u,v] : mst) cout << u << "-" << v << " ";
        cout << "\n";
    }

    // Prim
    {
        vector<vector<pair<int,int>>> adjW(n);
        auto add = [&](int u, int v, int w) {
            adjW[u].push_back({v,w}); adjW[v].push_back({u,w});
        };
        add(0,1,10); add(0,2,6); add(0,3,5); add(1,3,15); add(2,3,4);
        auto [w, mst] = primMST(n, adjW);
        cout << "Prim MST weight: " << w << "\n";
        cout << "Edges: ";
        for (auto [u,v] : mst) cout << u << "-" << v << " ";
        cout << "\n";
    }

    return 0;
}
