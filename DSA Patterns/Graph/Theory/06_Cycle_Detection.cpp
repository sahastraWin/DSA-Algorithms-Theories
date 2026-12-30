#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// CYCLE DETECTION — UNDIRECTED GRAPH (DFS)
// ─────────────────────────────────────────────

bool dfsUndirectedCycle(
    vector<vector<int>>& adj,
    vector<bool>& visited,
    int node, int parent
) {
    visited[node] = true;

    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            if (dfsUndirectedCycle(adj, visited, neighbor, node))
                return true;
        } else if (neighbor != parent) {
            return true;  // visited AND not parent → cycle
        }
    }
    return false;
}

bool hasCycleUndirected(vector<vector<int>>& adj, int n) {
    vector<bool> visited(n, false);
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            if (dfsUndirectedCycle(adj, visited, i, -1))
                return true;
        }
    }
    return false;
}

// ─────────────────────────────────────────────
// CYCLE DETECTION — UNDIRECTED (DSU) — cleaner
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

bool hasCycleUndirectedDSU(
    vector<tuple<int,int>>& edges, int n
) {
    DSU dsu(n);
    for (auto [u, v] : edges) {
        if (!dsu.unite(u, v))
            return true;  // same component → adding edge creates cycle
    }
    return false;
}

// ─────────────────────────────────────────────
// CYCLE DETECTION — DIRECTED GRAPH (DFS coloring)
// 0 = white, 1 = gray (in stack), 2 = black (done)
// ─────────────────────────────────────────────

bool dfsDirectedCycle(
    vector<vector<int>>& adj,
    vector<int>& color,
    int node
) {
    color[node] = 1;  // gray: in current path

    for (int neighbor : adj[node]) {
        if (color[neighbor] == 1)
            return true;  // back edge → cycle
        if (color[neighbor] == 0) {
            if (dfsDirectedCycle(adj, color, neighbor))
                return true;
        }
        // color[neighbor] == 2 → already fully processed, safe
    }

    color[node] = 2;  // black: done
    return false;
}

bool hasCycleDirected(vector<vector<int>>& adj, int n) {
    vector<int> color(n, 0);
    for (int i = 0; i < n; i++) {
        if (color[i] == 0) {
            if (dfsDirectedCycle(adj, color, i))
                return true;
        }
    }
    return false;
}

// ─────────────────────────────────────────────
// FIND ACTUAL CYCLE (directed) — return cycle nodes
// ─────────────────────────────────────────────

vector<int> findCycleDirected(vector<vector<int>>& adj, int n) {
    vector<int> color(n, 0), parent(n, -1);
    int cycleStart = -1, cycleEnd = -1;

    function<bool(int)> dfs = [&](int node) -> bool {
        color[node] = 1;
        for (int neighbor : adj[node]) {
            if (color[neighbor] == 1) {
                cycleStart = neighbor;
                cycleEnd = node;
                return true;
            }
            if (color[neighbor] == 0) {
                parent[neighbor] = node;
                if (dfs(neighbor)) return true;
            }
        }
        color[node] = 2;
        return false;
    };

    for (int i = 0; i < n; i++)
        if (color[i] == 0 && dfs(i))
            break;

    if (cycleStart == -1) return {};  // no cycle

    vector<int> cycle;
    cycle.push_back(cycleStart);
    for (int node = cycleEnd; node != cycleStart; node = parent[node])
        cycle.push_back(node);
    cycle.push_back(cycleStart);
    reverse(cycle.begin(), cycle.end());
    return cycle;
}

// ─────────────────────────────────────────────
// PARALLEL EDGE SAFE — store parent edge index
// For multigraphs (multiple edges between same pair)
// ─────────────────────────────────────────────

bool dfsParallelEdgeSafe(
    vector<vector<pair<int,int>>>& adj,  // {neighbor, edgeId}
    vector<bool>& visited,
    int node, int parentEdge
) {
    visited[node] = true;
    for (auto [neighbor, edgeId] : adj[node]) {
        if (!visited[neighbor]) {
            if (dfsParallelEdgeSafe(adj, visited, neighbor, edgeId))
                return true;
        } else if (edgeId != parentEdge) {
            return true;  // different edge back to visited → cycle
        }
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adjDir(n), adjUndir(n);
    vector<tuple<int,int>> edges;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adjDir[u].push_back(v);
        adjUndir[u].push_back(v);
        adjUndir[v].push_back(u);
        edges.push_back({u, v});
    }

    cout << "Directed cycle: "
         << (hasCycleDirected(adjDir, n) ? "YES" : "NO") << "\n";
    cout << "Undirected cycle (DFS): "
         << (hasCycleUndirected(adjUndir, n) ? "YES" : "NO") << "\n";
    cout << "Undirected cycle (DSU): "
         << (hasCycleUndirectedDSU(edges, n) ? "YES" : "NO") << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  All cycle detection variants (DFS-based): O(V + E)
  Undirected DSU-based: O(E * α(V)) ≈ O(E)

SPACE COMPLEXITY:
  DFS variants: O(V) for color/visited + O(V) recursion stack
  DSU variant: O(V) for parent/rank
  Find actual cycle: O(V) for parent tracking array
*/
