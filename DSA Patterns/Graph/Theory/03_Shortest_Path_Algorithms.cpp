#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// ─────────────────────────────────────────────
// BFS SHORTEST PATH (unweighted)
// ─────────────────────────────────────────────

vector<int> bfsShortestPath(vector<vector<int>>& graph, int src, int n) {
    vector<int> dist(n, -1);
    queue<int> q;

    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        for (int neighbor : graph[node]) {
            if (dist[neighbor] == -1) {
                dist[neighbor] = dist[node] + 1;
                q.push(neighbor);
            }
        }
    }
    return dist;  // dist[i] = -1 means unreachable
}

// ─────────────────────────────────────────────
// DIJKSTRA (single source, non-negative weights)
// adj[u] = { {v, weight}, ... }
// ─────────────────────────────────────────────

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src, int n) {
    vector<int> dist(n, INF);
    // min-heap: {distance, node}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        // Stale entry — already found shorter path
        if (d > dist[node]) continue;

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                pq.push({newDist, neighbor});
            }
        }
    }
    return dist;  // dist[i] = INF means unreachable
}

// ─────────────────────────────────────────────
// BELLMAN-FORD (handles negative weights)
// edges = { {u, v, weight}, ... }
// Returns: dist array, or detects negative cycle
// ─────────────────────────────────────────────

pair<vector<int>, bool> bellmanFord(
    vector<tuple<int,int,int>>& edges, int src, int n
) {
    vector<int> dist(n, INF);
    dist[src] = 0;

    // Relax all edges n-1 times
    for (int iter = 0; iter < n - 1; iter++) {
        bool updated = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        if (!updated) break;  // early termination
    }

    // Check for negative cycle (n-th relaxation)
    bool hasNegCycle = false;
    for (auto [u, v, w] : edges) {
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            hasNegCycle = true;
            break;
        }
    }

    return {dist, hasNegCycle};
}

// ─────────────────────────────────────────────
// FLOYD-WARSHALL (all-pairs shortest path)
// dist[i][j] = shortest path from i to j
// ─────────────────────────────────────────────

vector<vector<int>> floydWarshall(
    vector<vector<int>>& adjMatrix, int n
) {
    vector<vector<int>> dist = adjMatrix;

    // Initialize: no edge → INF, self → 0
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i == j) dist[i][j] = 0;
            else if (dist[i][j] == 0) dist[i][j] = INF; // assuming 0 = no edge

    // For each intermediate node k
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    // Negative cycle detection: dist[i][i] < 0 for some i
    return dist;
}

// ─────────────────────────────────────────────
// 0-1 BFS (edges have weight 0 or 1 only)
// Use deque: weight-0 → push_front, weight-1 → push_back
// ─────────────────────────────────────────────

vector<int> bfs01(
    vector<vector<pair<int,int>>>& adj, int src, int n
) {
    vector<int> dist(n, INF);
    deque<int> dq;

    dist[src] = 0;
    dq.push_back(src);

    while (!dq.empty()) {
        int node = dq.front();
        dq.pop_front();

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                if (weight == 0)
                    dq.push_front(neighbor);  // free move
                else
                    dq.push_back(neighbor);   // costs 1
            }
        }
    }
    return dist;
}

// ─────────────────────────────────────────────
// DIJKSTRA WITH PATH RECONSTRUCTION
// ─────────────────────────────────────────────

vector<int> dijkstraWithPath(
    vector<vector<pair<int,int>>>& adj, int src, int dst, int n
) {
    vector<int> dist(n, INF), prev(n, -1);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        if (d > dist[node]) continue;
        if (node == dst) break;  // found destination

        for (auto [neighbor, weight] : adj[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                prev[neighbor] = node;
                pq.push({newDist, neighbor});
            }
        }
    }

    // Reconstruct path src → dst
    vector<int> path;
    if (dist[dst] == INF) return path;  // unreachable

    for (int cur = dst; cur != -1; cur = prev[cur])
        path.push_back(cur);
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int,int>>> adj(n);
    vector<tuple<int,int,int>> edgeList;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        // adj[v].push_back({u, w}); // uncomment for undirected
        edgeList.push_back({u, v, w});
    }

    int src = 0;
    auto dist = dijkstra(adj, src, n);
    for (int i = 0; i < n; i++)
        cout << "dist[" << i << "] = "
             << (dist[i] == INF ? -1 : dist[i]) << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  BFS (unweighted):          O(V + E)
  Dijkstra (binary heap):    O((V + E) log V)
  Bellman-Ford:              O(V * E)
  Floyd-Warshall:            O(V^3)
  0-1 BFS (deque):           O(V + E)

SPACE COMPLEXITY:
  BFS:              O(V) for dist + queue
  Dijkstra:         O(V + E) for adj + O(V) for dist + O(E) heap entries
  Bellman-Ford:     O(V) for dist + O(E) for edge list
  Floyd-Warshall:   O(V^2) for dist matrix
  0-1 BFS:          O(V) for dist + deque
*/
