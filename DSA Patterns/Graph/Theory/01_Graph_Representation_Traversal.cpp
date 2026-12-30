#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// GRAPH REPRESENTATION
// ─────────────────────────────────────────────

// Adjacency List (weighted)
// adj[u] = { {v, weight}, {v, weight}, ... }
vector<pair<int,int>> adj[100005];

void addEdge_weighted(int u, int v, int w, bool directed = false) {
    adj[u].push_back({v, w});
    if (!directed) adj[v].push_back({u, w});
}

// Adjacency List (unweighted)
vector<int> graph[100005];

void addEdge(int u, int v, bool directed = false) {
    graph[u].push_back(v);
    if (!directed) graph[v].push_back(u);
}

// Adjacency Matrix
int mat[1005][1005];  // use only when n <= 1000

// Edge List (for Kruskal)
// vector<tuple<int,int,int>> edges;  // {weight, u, v}

// ─────────────────────────────────────────────
// DFS — RECURSIVE
// ─────────────────────────────────────────────
// visited[node] = true once we enter the node
// Works on 0-indexed nodes

bool visited[100005];

void dfs_recursive(int node) {
    visited[node] = true;
    // Process node here (e.g., print, count, etc.)

    for (int neighbor : graph[node]) {
        if (!visited[neighbor]) {
            dfs_recursive(neighbor);
        }
    }
}

// ─────────────────────────────────────────────
// DFS — ITERATIVE (avoids stack overflow for n > 1e5)
// ─────────────────────────────────────────────

void dfs_iterative(int start) {
    stack<int> stk;
    stk.push(start);
    visited[start] = true;

    while (!stk.empty()) {
        int node = stk.top();
        stk.pop();

        // Process node here

        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                stk.push(neighbor);
            }
        }
    }
}

// ─────────────────────────────────────────────
// BFS — ITERATIVE
// ─────────────────────────────────────────────
// dist[node] = shortest distance from source (unweighted)

int dist[100005];

void bfs(int start) {
    queue<int> q;
    fill(dist, dist + 100005, -1);  // -1 = unvisited

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        // Process node here

        for (int neighbor : graph[node]) {
            if (dist[neighbor] == -1) {  // not visited
                dist[neighbor] = dist[node] + 1;
                q.push(neighbor);
            }
        }
    }
}

// ─────────────────────────────────────────────
// CONNECTED COMPONENTS (handles disconnected graph)
// ─────────────────────────────────────────────

int countComponents(int n) {
    fill(visited, visited + n, false);
    int components = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            components++;
            dfs_recursive(i);   // or bfs(i)
        }
    }
    return components;
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;  // n = nodes (0-indexed), m = edges
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v, false);  // undirected
    }

    // DFS from node 0
    fill(visited, visited + n, false);
    dfs_recursive(0);

    // BFS from node 0
    bfs(0);

    // Count components
    cout << countComponents(n) << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  DFS / BFS: O(V + E)
    - Each vertex visited once: O(V)
    - Each edge traversed once (twice for undirected): O(E)

SPACE COMPLEXITY:
  Adjacency List: O(V + E)
  Adjacency Matrix: O(V^2)
  DFS call stack (recursive): O(V) in worst case (chain graph)
  BFS queue: O(V) in worst case (star graph)
  visited[] / dist[]: O(V)
*/
