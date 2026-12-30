/*
=============================================================================
  DIJKSTRA'S ALGORITHM — Single-Source Shortest Path (Non-negative Weights)
=============================================================================
  Category      : Shortest Path
  Function      : Find shortest paths from a source to all nodes.
  Algorithm Type: Greedy

  INTUITION:
  Greedily process nodes in order of increasing known distance.
  A min-heap gives us the next closest unprocessed node in O(log V).
  Once a node is settled (popped from heap), its distance is finalized.

  KEY INVARIANT: When we pop {d, u}, if d == dist[u], then dist[u] is optimal.
  LAZY DELETION: If d > dist[u], this is a stale entry → skip it.

  LIMITATION: Does NOT work with NEGATIVE edge weights (use Bellman-Ford).

  0-BASED node indexing.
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

// Basic Dijkstra — returns dist array
vector<int> dijkstra(Graph& g, int src) {
    vector<int> dist(g.n, INF);
    dist[src] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq; // min-heap {dist, node}
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;        // stale → lazy delete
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
    vector<int>  dist(g.n, INF), parent(g.n, -1);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v]   = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, parent};
}

vector<int> reconstructPath(vector<int>& parent, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// Dijkstra counting shortest paths
pair<vector<int>, vector<long long>> dijkstraCount(Graph& g, int src) {
    vector<int>       dist(g.n, INF);
    vector<long long> ways(g.n, 0);
    dist[src] = 0; ways[src] = 1;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [w, v] : g.adj[u]) {
            int nd = dist[u] + w;
            if (nd < dist[v]) {
                dist[v] = nd; ways[v] = ways[u];
                pq.push({nd, v});
            } else if (nd == dist[v]) {
                ways[v] += ways[u];
            }
        }
    }
    return {dist, ways};
}

// K-th shortest path (Yen's simplified: just Dijkstra variant)
// Simple Dijkstra with allowing revisits up to k times per node
vector<int> kthShortest(Graph& g, int src, int dst, int k) {
    vector<int>    count(g.n, 0);
    vector<int>    results;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, src});
    while (!pq.empty() && (int)results.size() < k) {
        auto [d, u] = pq.top(); pq.pop();
        count[u]++;
        if (count[u] > k) continue;
        if (u == dst) results.push_back(d);
        for (auto [w, v] : g.adj[u])
            if (count[v] < k) pq.push({d+w, v});
    }
    return results; // results[k-1] = k-th shortest
}

int main() {
    cout << "===== Dijkstra's Algorithm (0-based) =====\n";
    Graph g(6);
    g.addEdge(0,1,4); g.addEdge(0,2,1); g.addEdge(2,1,2);
    g.addEdge(1,3,1); g.addEdge(2,3,5); g.addEdge(3,4,3);
    g.addEdge(4,5,2); g.addEdge(1,5,6);

    auto dist = dijkstra(g, 0);
    cout << "Shortest distances from node 0:\n";
    for (int i = 0; i < 6; i++)
        cout << "  dist[" << i << "] = " << (dist[i]==INF?-1:dist[i]) << "\n";

    cout << "\n===== Path Reconstruction =====\n";
    auto [dist2, parent] = dijkstraPath(g, 0);
    for (int dst = 1; dst <= 5; dst++) {
        auto path = reconstructPath(parent, dst);
        cout << "0→" << dst << " (cost=" << dist2[dst] << "): ";
        for (int i=0;i<(int)path.size();i++){if(i)cout<<"→";cout<<path[i];}
        cout << "\n";
    }

    cout << "\n===== Count Shortest Paths =====\n";
    Graph g2(5);
    g2.addEdge(0,1,1); g2.addEdge(0,2,1); g2.addEdge(1,3,1);
    g2.addEdge(2,3,1); g2.addEdge(3,4,1);
    auto [dist3, ways] = dijkstraCount(g2, 0);
    cout << "From 0 — dist and #ways:\n";
    for (int i=0;i<5;i++) cout<<"  node "<<i<<": dist="<<dist3[i]<<" ways="<<ways[i]<<"\n";

    cout << "\n===== K-Shortest Paths =====\n";
    Graph g3(4);
    g3.addEdge(0,1,1,true); g3.addEdge(0,2,3,true);
    g3.addEdge(1,3,3,true); g3.addEdge(2,3,1,true); g3.addEdge(0,3,6,true);
    auto kpaths = kthShortest(g3, 0, 3, 3);
    cout << "K shortest paths 0→3: ";
    for (int i=0;i<(int)kpaths.size();i++) cout<<(i+1)<<"th="<<kpaths[i]<<" ";
    cout << "\n";

    cout << "\n===== Directed Graph =====\n";
    Graph gd(5);
    gd.addEdge(0,1,10,true); gd.addEdge(0,4,3,true);
    gd.addEdge(4,1,4,true);  gd.addEdge(4,2,8,true);
    gd.addEdge(4,3,2,true);  gd.addEdge(1,2,1,true);
    gd.addEdge(3,2,5,true);
    auto ddist = dijkstra(gd, 0);
    for (int i=0;i<5;i++) cout<<"  dist["<<i<<"]="<<ddist[i]<<"\n";

    return 0;
}
