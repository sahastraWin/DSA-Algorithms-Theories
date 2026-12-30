#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// BRIDGES & ARTICULATION POINTS — TARJAN'S
// Works on undirected graphs
// adj[u] = { {v, edgeId} }  ← edge index to handle parallel edges
// ─────────────────────────────────────────────

struct BridgesAP {
    int n, timer = 0;
    vector<vector<pair<int,int>>>& adj;  // {neighbor, edgeId}
    vector<int> disc, low;
    vector<bool> isAP;
    vector<pair<int,int>> bridges;  // {u, v}

    BridgesAP(vector<vector<pair<int,int>>>& adj, int n)
        : adj(adj), n(n), disc(n, -1), low(n, 0), isAP(n, false) {}

    void dfs(int node, int parentEdge) {
        disc[node] = low[node] = timer++;
        int children = 0;  // DFS children count (for root AP check)

        for (auto [neighbor, edgeId] : adj[node]) {
            if (edgeId == parentEdge) continue;  // don't go back on same edge

            if (disc[neighbor] == -1) {
                // Tree edge
                children++;
                dfs(neighbor, edgeId);
                low[node] = min(low[node], low[neighbor]);

                // Articulation point check (non-root)
                if (disc[node] != 0 && low[neighbor] >= disc[node])
                    isAP[node] = true;

                // Bridge check
                if (low[neighbor] > disc[node])
                    bridges.push_back({node, neighbor});
            } else {
                // Back edge — update low
                low[node] = min(low[node], disc[neighbor]);
            }
        }

        // Root articulation point check
        if (disc[node] == 0 && children >= 2)
            isAP[node] = true;
    }

    void solve() {
        for (int i = 0; i < n; i++)
            if (disc[i] == -1)
                dfs(i, -1);
    }
};

// ─────────────────────────────────────────────
// SIMPLER VERSION (without parallel edge handling)
// Use parent node instead of edge id — fine for simple graphs
// ─────────────────────────────────────────────

int disc2[100005], low2[100005], timer2 = 0;
bool isAP2[100005];
vector<pair<int,int>> bridgeList;

void dfsBridges(vector<vector<int>>& adj, int node, int parent) {
    disc2[node] = low2[node] = timer2++;
    int children = 0;

    for (int neighbor : adj[node]) {
        if (neighbor == parent) continue;  // skip parent (simple graph only)

        if (disc2[neighbor] == -1) {
            children++;
            dfsBridges(adj, neighbor, node);
            low2[node] = min(low2[node], low2[neighbor]);

            // AP check (non-root)
            if (parent != -1 && low2[neighbor] >= disc2[node])
                isAP2[node] = true;

            // Bridge check
            if (low2[neighbor] > disc2[node])
                bridgeList.push_back({node, neighbor});
        } else {
            // Back edge
            low2[node] = min(low2[node], disc2[neighbor]);
        }
    }

    // Root AP check
    if (parent == -1 && children >= 2)
        isAP2[node] = true;
}

void findBridgesAndAPs(vector<vector<int>>& adj, int n) {
    fill(disc2, disc2 + n, -1);
    fill(isAP2, isAP2 + n, false);
    timer2 = 0;
    bridgeList.clear();

    for (int i = 0; i < n; i++)
        if (disc2[i] == -1)
            dfsBridges(adj, i, -1);
}

// ─────────────────────────────────────────────
// APPLICATION: Critical Connections in Network
// (LeetCode 1192 — find all bridges)
// ─────────────────────────────────────────────

vector<vector<int>> criticalConnections(
    int numNodes, vector<vector<int>>& connections
) {
    // Build adjacency list with edge IDs (parallel edge safe)
    vector<vector<pair<int,int>>> adj(numNodes);
    for (int i = 0; i < (int)connections.size(); i++) {
        int u = connections[i][0], v = connections[i][1];
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }

    BridgesAP solver(adj, numNodes);
    solver.solve();

    vector<vector<int>> result;
    for (auto [u, v] : solver.bridges)
        result.push_back({u, v});
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    findBridgesAndAPs(adj, n);

    cout << "Bridges:\n";
    for (auto [u, v] : bridgeList)
        cout << u << " - " << v << "\n";

    cout << "Articulation Points:\n";
    for (int i = 0; i < n; i++)
        if (isAP2[i])
            cout << i << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  Bridges & Articulation Points: O(V + E)
  Single DFS pass with O(1) work per node/edge

SPACE COMPLEXITY:
  disc[], low[], isAP[]: O(V)
  bridgeList: O(E) worst case (all edges are bridges in a tree)
  DFS recursion stack: O(V)
  Total: O(V + E)
*/
