/*
===========================================================
PROBLEM:
Given n nodes (0-indexed) and m edges, use Union-Find (DSU)
to answer:
  1. How many connected components exist?
  2. Are two nodes in the same component?
  3. Detect a cycle in an undirected graph.

Example:
  Input:  n=7, edges = {0-1, 1-2, 3-4, 4-5, 6}
  Components: {0,1,2}, {3,4,5}, {6}  → 3 components

===========================================================
INTUITION (How to think):
- Each node starts as its own parent (its own set).
- Union(u, v): merge the sets containing u and v.
- Find(u): returns the root/representative of u's set.
- Two nodes are in the same set ↔ same root.
- Path Compression (Find): while finding root, make every
  node on the path point directly to root → flattens tree.
- Union by Rank/Size: always attach smaller tree under
  larger → keeps tree shallow.
- Cycle detection: if Find(u) == Find(v) before Union,
  then u and v are already connected → adding edge creates cycle.
- Components = number of nodes where parent[i] == i (roots).

===========================================================
TIME  COMPLEXITY: O(α(N)) per operation (nearly O(1) amortized)
                  α is the inverse Ackermann function
SPACE COMPLEXITY: O(N) — parent[] and rank[]/size[] arrays
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rank_, size_;
    int components;

    DSU(int n) : parent(n), rank_(n, 0), size_(n, 1), components(n) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // Find with path compression
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // path compression
        return parent[x];
    }

    // Union by rank (returns false if already in same set = cycle)
    bool unionByRank(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return false; // same component → cycle!

        if (rank_[pu] < rank_[pv]) swap(pu, pv);
        parent[pv] = pu;
        if (rank_[pu] == rank_[pv]) rank_[pu]++;
        components--;
        return true;
    }

    // Union by size
    bool unionBySize(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return false;

        if (size_[pu] < size_[pv]) swap(pu, pv);
        parent[pv] = pu;
        size_[pu] += size_[pv];
        components--;
        return true;
    }

    bool connected(int u, int v) {
        return find(u) == find(v);
    }

    int getComponents() { return components; }

    int getSize(int u) { return size_[find(u)]; }
};

// ---------- CYCLE DETECTION IN UNDIRECTED GRAPH ----------
bool hasCycle(int n, vector<pair<int,int>>& edges) {
    DSU dsu(n);
    for (auto& e : edges) {
        if (!dsu.unionByRank(e.first, e.second))
            return true; // cycle detected
    }
    return false;
}

// ---------- COUNT CONNECTED COMPONENTS ----------
int countComponents(int n, vector<pair<int,int>>& edges) {
    DSU dsu(n);
    for (auto& e : edges)
        dsu.unionByRank(e.first, e.second);
    return dsu.getComponents();
}

// ---------- MINIMUM SPANNING TREE (KRUSKAL) ----------
// Returns MST edges and total weight
pair<int, vector<pair<int,int>>> kruskal(int n, vector<tuple<int,int,int>>& weightedEdges) {
    // Sort by weight
    sort(weightedEdges.begin(), weightedEdges.end());
    DSU dsu(n);
    int totalWeight = 0;
    vector<pair<int,int>> mstEdges;

    for (auto& [w, u, v] : weightedEdges) {
        if (dsu.unionByRank(u, v)) {
            totalWeight += w;
            mstEdges.push_back({u, v});
            if ((int)mstEdges.size() == n - 1) break;
        }
    }
    return {totalWeight, mstEdges};
}

int main() {
    // Connected components
    int n = 7;
    vector<pair<int,int>> edges = {{0,1},{1,2},{3,4},{4,5}};
    cout << "Components: " << countComponents(n, edges) << "\n"; // 3

    // Cycle detection
    vector<pair<int,int>> cycleEdges = {{0,1},{1,2},{2,0}};
    cout << "Has cycle: " << (hasCycle(3, cycleEdges) ? "YES" : "NO") << "\n";

    // DSU operations
    DSU dsu(6);
    dsu.unionBySize(0,1);
    dsu.unionBySize(1,2);
    dsu.unionBySize(3,4);
    cout << "0 and 2 connected? " << (dsu.connected(0,2) ? "YES" : "NO") << "\n";
    cout << "0 and 3 connected? " << (dsu.connected(0,3) ? "YES" : "NO") << "\n";
    cout << "Size of component of 0: " << dsu.getSize(0) << "\n";

    // Kruskal MST
    vector<tuple<int,int,int>> wEdges = {{1,0,1},{2,0,2},{3,1,2},{4,1,3},{5,2,3}};
    auto [w, mst] = kruskal(4, wEdges);
    cout << "MST weight: " << w << "\n";

    return 0;
}
