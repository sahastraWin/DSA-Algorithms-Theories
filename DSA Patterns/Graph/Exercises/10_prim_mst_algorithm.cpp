/*
=============================================================================
  PRIM'S ALGORITHM — Minimum Spanning Tree
=============================================================================
  Category      : Minimum Spanning Tree
  Function      : Find the minimum cost tree connecting all vertices.
  Algorithm Type: Greedy

  INTUITION:
  Grow the MST one edge at a time. Always pick the CHEAPEST edge that
  connects a node already in the MST to a node NOT yet in the MST.

  Use a MIN-HEAP to efficiently find the cheapest crossing edge.
  key[v] = minimum edge weight to connect v to the MST.

  ALGORITHM:
    key[src] = 0, all others = INF
    priority queue with {key[v], v}
    while PQ not empty:
      u = extract min
      if u already in MST: skip (lazy deletion)
      mark u in MST, add key[u] to total weight
      for each neighbor v of u:
        if v not in MST and edge weight < key[v]:
          key[v] = edge weight, parent[v] = u, push to PQ

  DIFFERENCE from Kruskal:
    Prim: grows a single tree, vertex-based (better for dense graphs O(E log V))
    Kruskal: adds cheapest global edge, edge-based (better for sparse graphs O(E log E))

  0-BASED indexing.
  TC: O((V + E) log V) with binary heap
  SC: O(V + E)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
const int INF = 1e9;

struct Graph {
    int n;
    vector<vector<pii>> adj; // adj[u] = {weight, v}
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v, int w) { // undirected
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }
};

// Prim's MST — returns {total weight, MST edges}
pair<int, vector<pair<int,int>>> primMST(Graph& g, int src = 0) {
    vector<int>  key(g.n, INF), parent(g.n, -1);
    vector<bool> inMST(g.n, false);
    key[src] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq; // {key, node}
    pq.push({0, src});

    int totalWeight = 0;
    while (!pq.empty()) {
        auto [k, u] = pq.top(); pq.pop();
        if (inMST[u]) continue; // already in MST (lazy delete)
        inMST[u]    = true;
        totalWeight += k;

        for (auto [w, v] : g.adj[u]) {
            if (!inMST[v] && w < key[v]) {
                key[v]    = w;
                parent[v] = u;
                pq.push({w, v});
            }
        }
    }

    vector<pair<int,int>> mstEdges;
    for (int v = 0; v < g.n; v++)
        if (parent[v] != -1) mstEdges.push_back({parent[v], v});
    return {totalWeight, mstEdges};
}

// Prim's for dense graphs: O(V²) with adjacency matrix (faster for dense)
pair<int, vector<pair<int,int>>> primDense(vector<vector<int>>& mat, int n) {
    vector<int>  key(n, INF), parent(n, -1);
    vector<bool> inMST(n, false);
    key[0] = 0;
    int total = 0;

    for (int iter = 0; iter < n; iter++) {
        // Find min-key vertex not in MST (linear scan for dense)
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!inMST[v] && (u == -1 || key[v] < key[u])) u = v;

        inMST[u] = true;
        total   += key[u];

        for (int v = 0; v < n; v++) {
            if (!inMST[v] && mat[u][v] != INF && mat[u][v] < key[v]) {
                key[v]    = mat[u][v];
                parent[v] = u;
            }
        }
    }

    vector<pair<int,int>> edges;
    for (int v = 1; v < n; v++) if (parent[v] != -1) edges.push_back({parent[v], v});
    return {total, edges};
}

// Check if graph is connected
bool isConnected(Graph& g) {
    vector<bool> vis(g.n, false);
    queue<int> q; q.push(0); vis[0] = true;
    int cnt = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [w,v] : g.adj[u]) if (!vis[v]) { vis[v]=true; q.push(v); cnt++; }
    }
    return cnt == g.n;
}

int main() {
    cout << "===== Prim's MST (0-based) =====\n";
    Graph g(6);
    g.addEdge(0,1,4); g.addEdge(0,2,3); g.addEdge(1,2,1);
    g.addEdge(1,3,2); g.addEdge(2,3,4); g.addEdge(3,4,2);
    g.addEdge(4,5,6);

    auto [w, edges] = primMST(g);
    cout << "MST total weight = " << w << "\n";
    cout << "MST edges:\n";
    for (auto& [u,v] : edges) cout << "  " << u << " -- " << v << "\n";

    cout << "\n===== Prim Starting from Different Sources =====\n";
    for (int src = 0; src < 6; src++) {
        auto [wt, _] = primMST(g, src);
        cout << "  src=" << src << " → MST weight=" << wt << "\n";
    }
    cout << "(All should give same MST weight for connected graph)\n";

    cout << "\n===== Dense Graph with Adjacency Matrix =====\n";
    int n = 4;
    vector<vector<int>> mat(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) mat[i][i] = 0;
    auto addE = [&](int u, int v, int w){ mat[u][v]=mat[v][u]=w; };
    addE(0,1,10); addE(0,2,6); addE(0,3,5);
    addE(1,3,15); addE(2,3,4);

    auto [dw, dedges] = primDense(mat, n);
    cout << "Dense MST weight = " << dw << " (expect 19)\n";
    cout << "MST edges: ";
    for (auto& [u,v] : dedges) cout << u << "-" << v << " ";
    cout << "\n";

    cout << "\n===== Verify MST is a Tree =====\n";
    cout << "Nodes: " << g.n << ", MST edges: " << edges.size()
         << " (should be " << g.n-1 << ")\n";
    cout << "MST is a spanning tree: " << (edges.size()==(size_t)g.n-1 ? "YES ✓" : "NO ✗") << "\n";

    return 0;
}
