/*
=============================================================================
  BELLMAN-FORD ALGORITHM — Single-Source Shortest Path (Negative Weights)
=============================================================================
  Category      : Shortest Path
  Function      : Shortest paths allowing negative edge weights.
  Algorithm Type: Dynamic Programming

  INTUITION:
  Relax ALL edges V-1 times. After k iterations, dist[v] = shortest path
  using at most k edges. Since any shortest path (without negative cycles)
  uses at most V-1 edges, V-1 iterations suffice.

  NEGATIVE CYCLE DETECTION:
  Run a V-th relaxation. If any dist still decreases → negative cycle exists
  (the "path" could be made shorter indefinitely by looping).

  ALGORITHM:
    dist[src] = 0, all others = INF
    repeat V-1 times:
      for each edge (u,v,w):
        if dist[u] + w < dist[v]: dist[v] = dist[u] + w
    Check V-th iteration for negative cycles.

  ADVANTAGE over Dijkstra: handles negative weights.
  DISADVANTAGE: O(VE) vs Dijkstra's O((V+E) log V).

  0-BASED indexing.
  TC: O(V * E)
  SC: O(V)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

struct Edge {
    int u, v, w;
};

struct Graph {
    int n;
    vector<Edge> edges;
    Graph(int n) : n(n) {}
    void addEdge(int u, int v, int w, bool directed = false) {
        edges.push_back({u, v, w});
        if (!directed) edges.push_back({v, u, w});
    }
};

// Basic Bellman-Ford — returns {dist, hasNegCycle}
pair<vector<int>, bool> bellmanFord(Graph& g, int src) {
    vector<int> dist(g.n, INF);
    dist[src] = 0;

    // Relax V-1 times
    for (int iter = 0; iter < g.n - 1; iter++) {
        bool updated = false;
        for (auto& [u, v, w] : g.edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v]  = dist[u] + w;
                updated  = true;
            }
        }
        if (!updated) break; // Early termination
    }

    // V-th iteration to detect negative cycles
    bool negCycle = false;
    for (auto& [u, v, w] : g.edges)
        if (dist[u] != INF && dist[u] + w < dist[v])
            negCycle = true;

    return {dist, negCycle};
}

// Bellman-Ford with path reconstruction
struct BFResult {
    vector<int>  dist, parent;
    bool         negCycle;
};

BFResult bellmanFordPath(Graph& g, int src) {
    vector<int> dist(g.n, INF), parent(g.n, -1);
    dist[src] = 0;
    for (int iter = 0; iter < g.n - 1; iter++)
        for (auto& [u, v, w] : g.edges)
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v]   = dist[u] + w;
                parent[v] = u;
            }
    bool neg = false;
    for (auto& [u, v, w] : g.edges)
        if (dist[u] != INF && dist[u] + w < dist[v]) neg = true;
    return {dist, parent, neg};
}

vector<int> getPath(vector<int>& parent, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// Find nodes reachable through a negative cycle
vector<bool> nodesInNegCycle(Graph& g, int src) {
    vector<int>  dist(g.n, INF);
    vector<bool> onNegCycle(g.n, false);
    dist[src] = 0;
    for (int i = 0; i < g.n - 1; i++)
        for (auto& [u, v, w] : g.edges)
            if (dist[u] != INF && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
    // Nodes that still update on V-th+ iteration are in/reachable via neg cycle
    for (int i = 0; i < g.n; i++)
        for (auto& [u, v, w] : g.edges)
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                onNegCycle[v] = true;
            }
    return onNegCycle;
}

int main() {
    cout << "===== Bellman-Ford (0-based) =====\n";
    Graph g(5);
    g.addEdge(0,1,6,true); g.addEdge(0,2,7,true);
    g.addEdge(1,2,8,true); g.addEdge(1,3,-4,true);
    g.addEdge(1,4,5,true); g.addEdge(2,3,9,true);
    g.addEdge(2,4,-3,true); g.addEdge(3,0,2,true);
    g.addEdge(3,5,-6,true); // intentionally add node 5 comment: use n=6 below

    Graph g2(6);
    g2.addEdge(0,1,6,true); g2.addEdge(0,2,7,true);
    g2.addEdge(1,2,8,true); g2.addEdge(1,3,-4,true);
    g2.addEdge(1,4,5,true); g2.addEdge(2,3,9,true);
    g2.addEdge(2,4,-3,true); g2.addEdge(3,0,2,true);
    g2.addEdge(3,5,-6,true); g2.addEdge(4,3,7,true); g2.addEdge(4,5,-1,true);

    auto [dist, neg] = bellmanFord(g2, 0);
    cout << "Distances from 0 (with negative weights):\n";
    for (int i=0;i<6;i++) cout << "  dist["<<i<<"] = " << (dist[i]==INF?INT_MIN:dist[i]) << "\n";
    cout << "Negative cycle: " << (neg ? "YES" : "NO") << "\n";

    cout << "\n===== Negative Edge Weights =====\n";
    Graph gn(4);
    gn.addEdge(0,1,1,true); gn.addEdge(1,2,-3,true);
    gn.addEdge(2,3,2,true); gn.addEdge(0,2,4,true);
    auto [dn, nn] = bellmanFord(gn, 0);
    cout << "Graph with negative edges (0→1=1, 1→2=-3, 2→3=2, 0→2=4):\n";
    for (int i=0;i<4;i++) cout<<"  dist["<<i<<"] = "<<dn[i]<<"\n";

    cout << "\n===== Negative Cycle Detection =====\n";
    Graph gcycle(3);
    gcycle.addEdge(0,1,1,true); gcycle.addEdge(1,2,-3,true); gcycle.addEdge(2,0,1,true); // cycle sum=-1
    auto [dc, nc] = bellmanFord(gcycle, 0);
    cout << "Graph with negative cycle (0→1=1, 1→2=-3, 2→0=1, sum=-1):\n";
    cout << "Negative cycle detected: " << (nc ? "YES ✓" : "NO") << "\n";

    cout << "\n===== Path Reconstruction =====\n";
    Graph gp(5);
    gp.addEdge(0,1,3,true); gp.addEdge(0,2,5,true);
    gp.addEdge(1,3,2,true); gp.addEdge(2,3,-2,true); gp.addEdge(3,4,1,true);
    auto res = bellmanFordPath(gp, 0);
    for (int dst=1;dst<=4;dst++) {
        auto path = getPath(res.parent, dst);
        cout << "0→"<<dst<<" (cost="<<res.dist[dst]<<"): ";
        for (int i=0;i<(int)path.size();i++){if(i)cout<<"→";cout<<path[i];}
        cout<<"\n";
    }

    return 0;
}
