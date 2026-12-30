#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// DSU (reused from Pattern 2)
// ─────────────────────────────────────────────

struct DSU {
    vector<int> parent, rank_;
    DSU(int n) : parent(n), rank_(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (rank_[rx] < rank_[ry]) swap(rx, ry);
        parent[ry] = rx;
        if (rank_[rx] == rank_[ry]) rank_[rx]++;
        return true;
    }
};

// ─────────────────────────────────────────────
// KRUSKAL'S MST
// edges = { {weight, u, v} }
// Returns {mstCost, edgesInMST}
// ─────────────────────────────────────────────

pair<long long, vector<pair<int,int>>> kruskal(
    vector<tuple<int,int,int>>& edges, int n
) {
    // Sort edges by weight
    sort(edges.begin(), edges.end());

    DSU dsu(n);
    long long mstCost = 0;
    int edgesAdded = 0;
    vector<pair<int,int>> mstEdges;

    for (auto [weight, u, v] : edges) {
        if (dsu.unite(u, v)) {
            mstCost += weight;
            mstEdges.push_back({u, v});
            edgesAdded++;
            if (edgesAdded == n - 1) break;  // MST complete
        }
    }

    // If edgesAdded < n-1, graph is disconnected → no MST
    if (edgesAdded < n - 1) {
        return {-1, {}};  // spanning forest, not spanning tree
    }

    return {mstCost, mstEdges};
}

// ─────────────────────────────────────────────
// PRIM'S MST
// adj[u] = { {v, weight} }
// Better for dense graphs
// ─────────────────────────────────────────────

long long prim(vector<vector<pair<int,int>>>& adj, int n) {
    vector<int> minCost(n, INT_MAX); // min edge cost to add node to MST
    vector<bool> inMST(n, false);
    // min-heap: {cost, node}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;

    minCost[0] = 0;
    pq.push({0, 0});  // start from node 0

    long long mstCost = 0;
    int nodesAdded = 0;

    while (!pq.empty() && nodesAdded < n) {
        auto [cost, node] = pq.top();
        pq.pop();

        if (inMST[node]) continue;  // stale entry

        inMST[node] = true;
        mstCost += cost;
        nodesAdded++;

        for (auto [neighbor, weight] : adj[node]) {
            if (!inMST[neighbor] && weight < minCost[neighbor]) {
                minCost[neighbor] = weight;
                pq.push({weight, neighbor});
            }
        }
    }

    // If nodesAdded < n → disconnected graph
    return (nodesAdded == n) ? mstCost : -1;
}

// ─────────────────────────────────────────────
// MST APPLICATION: Maximum Spanning Tree
// Just negate all weights and run Kruskal/Prim
// OR sort edges in DESCENDING order in Kruskal
// ─────────────────────────────────────────────

long long maximumSpanningTree(
    vector<tuple<int,int,int>>& edges, int n
) {
    // Sort descending by weight
    sort(edges.begin(), edges.end(), greater<>());

    DSU dsu(n);
    long long mstCost = 0;
    int edgesAdded = 0;

    for (auto [weight, u, v] : edges) {
        if (dsu.unite(u, v)) {
            mstCost += weight;
            edgesAdded++;
            if (edgesAdded == n - 1) break;
        }
    }
    return (edgesAdded == n - 1) ? mstCost : -1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<tuple<int,int,int>> edges;  // {weight, u, v}
    vector<vector<pair<int,int>>> adj(n);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({w, u, v});
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});  // undirected
    }

    auto [kruskalCost, mstEdges] = kruskal(edges, n);
    cout << "Kruskal MST cost: " << kruskalCost << "\n";

    long long primCost = prim(adj, n);
    cout << "Prim MST cost: " << primCost << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  Kruskal:
    Sorting edges: O(E log E)
    DSU operations: O(E * α(n)) ≈ O(E)
    Total: O(E log E)

  Prim (with priority queue):
    Each node added once: O(V log V)
    Each edge relaxed once: O(E log V)
    Total: O((V + E) log V)

  Prim (with adjacency matrix, dense graphs):
    Total: O(V^2)

SPACE COMPLEXITY:
  Kruskal: O(V) for DSU + O(E) for edge list
  Prim: O(V + E) for adj + O(V) for minCost/inMST + O(E) heap
*/
