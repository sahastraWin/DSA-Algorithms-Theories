/*
=============================================================================
  DIJKSTRA'S & PRIM'S — Using a Heap for Shortest Path / MST
=============================================================================
  Category      : Graph / Greedy
  Function      : Use a min-heap to pick the next closest node/cheapest edge.
  Algorithm Type: Graph Algorithm

  ---- DIJKSTRA'S ALGORITHM ----
  Shortest path from source to all nodes in a weighted graph (non-negative weights).
  HEAP ROLE: always process the unvisited node with the smallest known distance.
    {dist, node} in a min-heap → extract-min gives next best node.

  ---- PRIM'S ALGORITHM ----
  Minimum Spanning Tree: greedy edge selection.
  HEAP ROLE: always pick the cheapest edge connecting MST to a new node.
    {edge_weight, node, parent} in a min-heap.

  BOTH use the same "greedy via min-heap" pattern.
  LAZY DELETION: when a shorter path is found, push new entry; old entry
  becomes stale and is skipped when it surfaces (dist[node] != d).

  0-BASED INDEXING for nodes.

  TC: O((V + E) log V)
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
    void addEdge(int u, int v, int w, bool directed = false) {
        adj[u].push_back({w, v});
        if (!directed) adj[v].push_back({w, u});
    }
};

// ---- DIJKSTRA (0-based) ----
vector<int> dijkstra(Graph& g, int src) {
    vector<int> dist(g.n, INF);
    dist[src] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq; // min-heap {dist, node}
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue; // stale entry — lazy delete
        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// Dijkstra with path reconstruction
pair<vector<int>, vector<int>> dijkstraPath(Graph& g, int src) {
    vector<int> dist(g.n, INF), parent(g.n, -1);
    dist[src] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, parent};
}

vector<int> getPath(vector<int>& parent, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// ---- PRIM'S MST (0-based) ----
pair<int, vector<pair<int,int>>> primMST(Graph& g) {
    vector<bool> inMST(g.n, false);
    vector<int>  key(g.n, INF); // cheapest edge to connect each node
    vector<int>  parent(g.n, -1);
    key[0] = 0;
    int totalWeight = 0;
    // {key, node}
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [k, u] = pq.top(); pq.pop();
        if (inMST[u]) continue; // already in MST
        inMST[u] = true;
        totalWeight += k;

        for (auto [w, v] : g.adj[u]) {
            if (!inMST[v] && w < key[v]) {
                key[v]    = w;
                parent[v] = u;
                pq.push({w, v});
            }
        }
    }

    vector<pair<int,int>> edges;
    for (int v = 1; v < g.n; v++)
        if (parent[v] != -1) edges.push_back({parent[v], v});
    return {totalWeight, edges};
}

int main() {
    cout << "===== Dijkstra's Shortest Path (0-based) =====\n";
    Graph g(6);
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 1);
    g.addEdge(2, 1, 2);
    g.addEdge(1, 3, 1);
    g.addEdge(2, 3, 5);
    g.addEdge(3, 4, 3);
    g.addEdge(4, 5, 2);
    g.addEdge(1, 5, 6);

    auto dist = dijkstra(g, 0);
    cout << "Shortest distances from node 0:\n";
    for (int i = 0; i < 6; i++)
        cout << "  dist[" << i << "] = " << (dist[i] == INF ? -1 : dist[i]) << "\n";

    cout << "\n===== Path Reconstruction =====\n";
    auto [dist2, parent] = dijkstraPath(g, 0);
    for (int dst = 1; dst < 6; dst++) {
        auto path = getPath(parent, dst);
        cout << "0 → " << dst << " (dist=" << dist2[dst] << "): ";
        for (int i = 0; i < (int)path.size(); i++) {
            if (i) cout << " → ";
            cout << path[i];
        }
        cout << "\n";
    }

    cout << "\n===== Prim's MST (0-based) =====\n";
    Graph g2(5);
    g2.addEdge(0, 1, 2);
    g2.addEdge(0, 3, 6);
    g2.addEdge(1, 2, 3);
    g2.addEdge(1, 3, 8);
    g2.addEdge(1, 4, 5);
    g2.addEdge(2, 4, 7);
    g2.addEdge(3, 4, 9);

    auto [mstWeight, mstEdges] = primMST(g2);
    cout << "MST edges:\n";
    for (auto [u, v] : mstEdges) cout << "  " << u << " -- " << v << "\n";
    cout << "Total MST weight = " << mstWeight << "\n";

    cout << "\n===== Dijkstra on Directed Graph =====\n";
    Graph gd(5);
    gd.addEdge(0, 1, 10, true);
    gd.addEdge(0, 4, 3, true);
    gd.addEdge(4, 1, 4, true);
    gd.addEdge(4, 2, 8, true);
    gd.addEdge(4, 3, 2, true);
    gd.addEdge(1, 2, 1, true);
    gd.addEdge(3, 2, 5, true);
    gd.addEdge(2, 3, 7, true);

    auto ddist = dijkstra(gd, 0);
    cout << "Directed graph, source=0:\n";
    for (int i = 0; i < 5; i++)
        cout << "  dist[" << i << "] = " << ddist[i] << "\n";

    return 0;
}
