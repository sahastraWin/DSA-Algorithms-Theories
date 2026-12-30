/*
===========================================================
PROBLEM:
Problems where a graph is "almost a tree" or has tree-like
structure. Key patterns:

1. Graph with n nodes and n edges → exactly one cycle
   (a tree + 1 extra edge). Find the redundant edge.
2. Convert graph to tree: minimum edges to remove.
3. Graph where special nodes form a tree structure.
4. Find cycle in undirected graph and identify the redundant edge.

REDUNDANT CONNECTION (LeetCode 684):
  Given n nodes and n edges (undirected), find the edge that
  when removed makes the graph a tree (acyclic, connected).
  If multiple answers, return the one appearing LAST.

===========================================================
INTUITION (How to think):

REDUNDANT CONNECTION:
- A tree with n nodes has exactly n-1 edges.
- Given n edges for n nodes: exactly ONE edge is redundant.
- Process edges in order; use DSU.
- When you try to union two nodes already in the same component
  → this edge creates a cycle → it's the redundant edge.
- Since we process in order and return first cycle-creating edge,
  it's automatically the LAST possible redundant edge.

GRAPH WITH ONE CYCLE (find cycle nodes):
- In a graph with n nodes and n edges, exactly one cycle exists.
- DFS to find the cycle: when we see a visited node in current
  DFS path → backtrack to find all nodes in the cycle.

TREE CHECK:
- A graph is a tree ↔ connected AND has exactly n-1 edges
  AND acyclic.

===========================================================
TIME  COMPLEXITY: O(N * α(N)) — DSU with path compression
SPACE COMPLEXITY: O(N) — DSU arrays
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== DSU ==========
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
    bool connected(int u, int v) { return find(u) == find(v); }
};

// ========== 1. REDUNDANT CONNECTION (UNDIRECTED) ==========
pair<int,int> findRedundantConnection(vector<pair<int,int>>& edges) {
    int n = edges.size();
    DSU dsu(n + 1); // nodes are 1-indexed in typical problem

    for (auto& [u, v] : edges) {
        if (!dsu.unite(u, v)) {
            return {u, v}; // this edge creates a cycle
        }
    }
    return {-1, -1};
}

// ========== 2. REDUNDANT CONNECTION (DIRECTED) ==========
// In a directed graph (rooted tree + 1 extra edge), find redundant edge
// This is more complex: two cases
//   Case 1: A node has 2 in-degrees → one incoming edge is redundant.
//   Case 2: No node has 2 in-degrees → the edge forming the cycle is redundant.
pair<int,int> findRedundantDirectedConnection(vector<pair<int,int>>& edges) {
    int n = edges.size();
    vector<int> inDeg(n + 1, 0);

    // Find if any node has 2 incoming edges
    pair<int,int> cand1 = {-1,-1}, cand2 = {-1,-1};
    for (auto& [u, v] : edges) {
        inDeg[v]++;
        if (inDeg[v] == 2) {
            // Find both edges going to v
            for (auto& [a, b] : edges) {
                if (b == v) {
                    if (cand1.first == -1) cand1 = {a, b};
                    else cand2 = {a, b};
                }
            }
        }
    }

    // Try removing cand2 first (last appearing)
    DSU dsu(n + 1);
    for (int i = 0; i < n; i++) {
        auto [u, v] = edges[i];
        if (cand2.first != -1 && edges[i] == cand2) continue; // skip cand2
        if (!dsu.unite(u, v)) {
            if (cand1.first == -1) return edges[i]; // case 2: no double in-degree
            return cand1; // removing cand2 still has cycle → cand1 is answer
        }
    }
    return cand2; // removing cand2 fixed the tree
}

// ========== 3. FIND CYCLE IN GRAPH (get cycle nodes) ==========
// For undirected graph with n nodes and n edges (one cycle)
vector<int> findCycleNodes(int n, vector<pair<int,int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto& [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> color(n, 0); // 0=white, 1=gray, 2=black
    vector<int> parent(n, -1);
    int cycleStart = -1, cycleEnd = -1;

    // DFS to find back edge
    function<bool(int, int)> dfs = [&](int u, int par) -> bool {
        color[u] = 1;
        for (int v : adj[u]) {
            if (v == par) continue;
            if (color[v] == 1) { // back edge found
                cycleStart = v;
                cycleEnd = u;
                return true;
            }
            if (color[v] == 0) {
                parent[v] = u;
                if (dfs(v, u)) return true;
            }
        }
        color[u] = 2;
        return false;
    };

    for (int i = 0; i < n; i++)
        if (color[i] == 0 && dfs(i, -1)) break;

    // Reconstruct cycle from cycleEnd back to cycleStart
    vector<int> cycle;
    cycle.push_back(cycleStart);
    for (int v = cycleEnd; v != cycleStart; v = parent[v])
        cycle.push_back(v);
    cycle.push_back(cycleStart);
    reverse(cycle.begin(), cycle.end());
    return cycle;
}

// ========== 4. IS VALID TREE? ==========
bool isValidTree(int n, vector<pair<int,int>>& edges) {
    if ((int)edges.size() != n - 1) return false;
    DSU dsu(n);
    for (auto& [u, v] : edges)
        if (!dsu.unite(u, v)) return false;
    return true; // connected + no cycle + n-1 edges
}

int main() {
    // Redundant connection (undirected)
    {
        vector<pair<int,int>> edges = {{1,2},{1,3},{2,3}};
        auto [u, v] = findRedundantConnection(edges);
        cout << "Redundant edge: " << u << "-" << v << "\n";
    }

    // Find cycle nodes
    {
        int n = 5;
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,3},{3,4},{4,2}};
        auto cycle = findCycleNodes(n, edges);
        cout << "Cycle nodes: ";
        for (int x : cycle) cout << x << " ";
        cout << "\n";
    }

    // Is valid tree
    {
        vector<pair<int,int>> e1 = {{0,1},{0,2},{0,3},{1,4}};
        cout << "Valid tree (5 nodes, 4 edges): " << (isValidTree(5, e1) ? "YES" : "NO") << "\n";
        vector<pair<int,int>> e2 = {{0,1},{1,2},{2,0}};
        cout << "Valid tree (3 nodes, 3 edges): " << (isValidTree(3, e2) ? "YES" : "NO") << "\n";
    }

    return 0;
}
