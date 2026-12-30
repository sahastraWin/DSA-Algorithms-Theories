#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// EULER PATH / CIRCUIT — HIERHOLZER'S ALGORITHM
// Undirected graph version
// adj stored with edge indices to handle parallel edges
// ─────────────────────────────────────────────

struct EulerPath {
    int n;
    vector<vector<pair<int,int>>> adj;  // {neighbor, edgeId}
    vector<bool> usedEdge;
    vector<int> degree;

    EulerPath(int n, int m) : n(n), adj(n), usedEdge(m, false), degree(n, 0) {}

    void addEdge(int u, int v, int edgeId) {
        adj[u].push_back({v, edgeId});
        adj[v].push_back({u, edgeId});
        degree[u]++;
        degree[v]++;
    }

    // Returns Euler path/circuit, or empty if impossible
    vector<int> getEulerPath(int totalEdges) {
        // Find start node
        int start = 0;
        int oddCount = 0;
        for (int i = 0; i < n; i++) {
            if (degree[i] % 2 == 1) {
                oddCount++;
                start = i;  // start from an odd-degree node
            }
        }

        // Euler circuit: oddCount = 0
        // Euler path: oddCount = 2
        // Otherwise: no Euler path
        if (oddCount != 0 && oddCount != 2) return {};

        // Check connectivity (only considering nodes with edges)
        // (omitted for brevity — add DSU/BFS check if needed)

        // Hierholzer's using iterative DFS
        vector<int> path;
        stack<int> stk;
        vector<int> edgePtr(n, 0);  // next edge to try for each node

        stk.push(start);

        while (!stk.empty()) {
            int node = stk.top();
            bool found = false;

            while (edgePtr[node] < (int)adj[node].size()) {
                auto [neighbor, edgeId] = adj[node][edgePtr[node]];
                edgePtr[node]++;

                if (!usedEdge[edgeId]) {
                    usedEdge[edgeId] = true;
                    stk.push(neighbor);
                    found = true;
                    break;
                }
            }

            if (!found) {
                path.push_back(node);
                stk.pop();
            }
        }

        if ((int)path.size() != totalEdges + 1) return {};  // disconnected

        reverse(path.begin(), path.end());
        return path;
    }
};

// ─────────────────────────────────────────────
// EULER PATH — DIRECTED GRAPH
// (Reconstruct Itinerary style — lexicographic order)
// ─────────────────────────────────────────────

vector<string> reconstructItinerary(vector<vector<string>>& tickets) {
    // Build adjacency: sorted for lexicographic order
    map<string, multiset<string>> adj;
    for (auto& ticket : tickets)
        adj[ticket[0]].insert(ticket[1]);

    vector<string> result;
    stack<string> stk;
    stk.push("JFK");

    while (!stk.empty()) {
        string airport = stk.top();

        if (adj[airport].empty()) {
            result.push_back(airport);
            stk.pop();
        } else {
            // Take the lexicographically smallest next destination
            string next = *adj[airport].begin();
            adj[airport].erase(adj[airport].begin());
            stk.push(next);
        }
    }

    reverse(result.begin(), result.end());
    return result;
}

// ─────────────────────────────────────────────
// NETWORK FLOW — FORD-FULKERSON / BFS (Edmonds-Karp)
// Find maximum flow from src to dst
// capacity[u][v] = capacity of edge u→v
// ─────────────────────────────────────────────

struct MaxFlow {
    int n;
    vector<vector<int>> capacity;

    MaxFlow(int n) : n(n), capacity(n, vector<int>(n, 0)) {}

    void addEdge(int u, int v, int cap) {
        capacity[u][v] += cap;  // += handles parallel edges
    }

    // BFS to find augmenting path (Edmonds-Karp = BFS Fulkerson)
    bool bfsAugment(int src, int dst, vector<int>& parent) {
        fill(parent.begin(), parent.end(), -1);
        parent[src] = src;
        queue<int> q;
        q.push(src);

        while (!q.empty() && parent[dst] == -1) {
            int node = q.front(); q.pop();
            for (int next = 0; next < n; next++) {
                if (parent[next] == -1 && capacity[node][next] > 0) {
                    parent[next] = node;
                    q.push(next);
                }
            }
        }
        return parent[dst] != -1;
    }

    int maxflow(int src, int dst) {
        int flow = 0;
        vector<int> parent(n);

        while (bfsAugment(src, dst, parent)) {
            // Find min capacity along augmenting path
            int pathFlow = INT_MAX;
            for (int node = dst; node != src; node = parent[node]) {
                int prev = parent[node];
                pathFlow = min(pathFlow, capacity[prev][node]);
            }

            // Update capacities (forward - pathFlow, backward + pathFlow)
            for (int node = dst; node != src; node = parent[node]) {
                int prev = parent[node];
                capacity[prev][node] -= pathFlow;
                capacity[node][prev] += pathFlow;  // reverse edge
            }

            flow += pathFlow;
        }
        return flow;
    }
};

// ─────────────────────────────────────────────
// BIPARTITE MATCHING — Hopcroft-Karp (O(E√V))
// ─────────────────────────────────────────────

struct BipartiteMatching {
    int n, m;  // left: 0..n-1, right: 0..m-1
    vector<vector<int>> adj;  // adj[left] = {right nodes}
    vector<int> matchL, matchR;  // matchL[l] = matched right, matchR[r] = matched left
    vector<int> dist;

    BipartiteMatching(int n, int m)
        : n(n), m(m), adj(n), matchL(n, -1), matchR(m, -1), dist(n) {}

    void addEdge(int l, int r) {
        adj[l].push_back(r);
    }

    bool bfs() {
        queue<int> q;
        for (int l = 0; l < n; l++) {
            if (matchL[l] == -1) {
                dist[l] = 0;
                q.push(l);
            } else {
                dist[l] = INF;
            }
        }
        bool found = false;
        while (!q.empty()) {
            int l = q.front(); q.pop();
            for (int r : adj[l]) {
                int nl = matchR[r];
                if (nl == -1) {
                    found = true;
                } else if (dist[nl] == INF) {
                    dist[nl] = dist[l] + 1;
                    q.push(nl);
                }
            }
        }
        return found;
    }

    bool dfs(int l) {
        for (int r : adj[l]) {
            int nl = matchR[r];
            if (nl == -1 || (dist[nl] == dist[l] + 1 && dfs(nl))) {
                matchL[l] = r;
                matchR[r] = l;
                return true;
            }
        }
        dist[l] = INF;
        return false;
    }

    int maxMatching() {
        int matching = 0;
        while (bfs()) {
            for (int l = 0; l < n; l++) {
                if (matchL[l] == -1 && dfs(l))
                    matching++;
            }
        }
        return matching;
    }

    static const int INF = 1e9;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Network Flow example
    int n, m;
    cin >> n >> m;

    MaxFlow mf(n);
    for (int i = 0; i < m; i++) {
        int u, v, cap;
        cin >> u >> v >> cap;
        mf.addEdge(u, v, cap);
    }

    int src, dst;
    cin >> src >> dst;
    cout << "Max flow: " << mf.maxflow(src, dst) << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  Hierholzer's Euler Path: O(E)
  Reconstruct Itinerary: O(E log E) due to sorted multiset

  Edmonds-Karp Max Flow: O(V * E^2)
  (BFS finds augmenting path in O(E), at most O(V*E) augmentations)

  Hopcroft-Karp Bipartite Matching: O(E * sqrt(V))
  (sqrt(V) phases, each phase O(E))

SPACE COMPLEXITY:
  Euler Path: O(V + E) adj + O(E) usedEdge + O(V) stack
  Max Flow: O(V^2) for capacity matrix
  Bipartite Matching: O(V + E) adj + O(V) match arrays
*/
