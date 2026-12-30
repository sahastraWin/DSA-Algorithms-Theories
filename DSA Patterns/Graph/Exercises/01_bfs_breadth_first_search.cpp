/*
=============================================================================
  BFS — BREADTH-FIRST SEARCH
=============================================================================
  Category      : Traversal & Search
  Function      : Level-by-level graph traversal.
  Algorithm Type: Uninformed Search

  INTUITION:
  Use a QUEUE. Visit all neighbors of the current node before going deeper.
  This naturally gives the SHORTEST PATH (in terms of edge count) from source.

  ALGORITHM:
    1. Push source into queue, mark visited.
    2. While queue not empty:
         u = dequeue
         for each neighbor v of u:
           if v not visited: mark visited, enqueue v.

  APPLICATIONS:
    - Shortest path (unweighted)
    - Level-order traversal
    - Connected components
    - Bipartite checking
    - Multi-source BFS (flood fill, 0-1 BFS)

  0-BASED node indexing.
  TC: O(V + E)
  SC: O(V)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Graph {
    int n;
    vector<vector<int>> adj;
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v, bool directed = false) {
        adj[u].push_back(v);
        if (!directed) adj[v].push_back(u);
    }
};

// Basic BFS traversal — returns visit order
vector<int> bfs(Graph& g, int src) {
    vector<bool> visited(g.n, false);
    vector<int>  order;
    queue<int>   q;
    visited[src] = true;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : g.adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    return order;
}

// BFS with level tracking
vector<vector<int>> bfsLevels(Graph& g, int src) {
    vector<int> dist(g.n, -1);
    queue<int>  q;
    dist[src] = 0;
    q.push(src);
    int maxLevel = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g.adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                maxLevel = max(maxLevel, dist[v]);
                q.push(v);
            }
        }
    }
    vector<vector<int>> levels(maxLevel + 1);
    for (int i = 0; i < g.n; i++)
        if (dist[i] != -1) levels[dist[i]].push_back(i);
    return levels;
}

// BFS shortest path (unweighted) with reconstruction
pair<vector<int>, vector<int>> bfsShortestPath(Graph& g, int src) {
    vector<int> dist(g.n, -1), parent(g.n, -1);
    queue<int>  q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g.adj[u]) {
            if (dist[v] == -1) {
                dist[v]   = dist[u] + 1;
                parent[v] = u;
                q.push(v);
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

// Check if graph is bipartite using BFS (2-coloring)
bool isBipartite(Graph& g) {
    vector<int> color(g.n, -1);
    for (int start = 0; start < g.n; start++) {
        if (color[start] != -1) continue;
        queue<int> q;
        color[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g.adj[u]) {
                if (color[v] == -1) { color[v] = 1 - color[u]; q.push(v); }
                else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}

// Count connected components using BFS
int countComponents(Graph& g) {
    vector<bool> visited(g.n, false);
    int components = 0;
    for (int i = 0; i < g.n; i++) {
        if (!visited[i]) {
            components++;
            queue<int> q;
            visited[i] = true; q.push(i);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v : g.adj[u])
                    if (!visited[v]) { visited[v] = true; q.push(v); }
            }
        }
    }
    return components;
}

// Multi-source BFS (e.g., distance to nearest source)
vector<int> multiSourceBFS(Graph& g, vector<int>& sources) {
    vector<int> dist(g.n, -1);
    queue<int>  q;
    for (int s : sources) { dist[s] = 0; q.push(s); }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g.adj[u])
            if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return dist;
}

int main() {
    cout << "===== BFS Traversal (0-based) =====\n";
    Graph g(7);
    g.addEdge(0, 1); g.addEdge(0, 2);
    g.addEdge(1, 3); g.addEdge(1, 4);
    g.addEdge(2, 5); g.addEdge(2, 6);

    auto order = bfs(g, 0);
    cout << "BFS from 0: "; for (int x : order) cout << x << " "; cout << "\n";

    cout << "\n===== BFS Levels =====\n";
    auto levels = bfsLevels(g, 0);
    for (int l = 0; l < (int)levels.size(); l++) {
        cout << "Level " << l << ": ";
        for (int x : levels[l]) cout << x << " ";
        cout << "\n";
    }

    cout << "\n===== Shortest Path (Unweighted) =====\n";
    Graph g2(6);
    g2.addEdge(0,1); g2.addEdge(0,2); g2.addEdge(1,3);
    g2.addEdge(2,3); g2.addEdge(3,4); g2.addEdge(4,5);
    auto [dist, parent] = bfsShortestPath(g2, 0);
    for (int dst = 1; dst <= 5; dst++) {
        auto path = getPath(parent, dst);
        cout << "0→" << dst << " (dist=" << dist[dst] << "): ";
        for (int i = 0; i < (int)path.size(); i++) { if(i) cout<<"→"; cout<<path[i]; }
        cout << "\n";
    }

    cout << "\n===== Bipartite Check =====\n";
    Graph bipart(4);
    bipart.addEdge(0,1); bipart.addEdge(1,2); bipart.addEdge(2,3); bipart.addEdge(3,0);
    cout << "4-cycle: " << (isBipartite(bipart) ? "Bipartite ✓" : "Not bipartite") << "\n";
    Graph triangle(3);
    triangle.addEdge(0,1); triangle.addEdge(1,2); triangle.addEdge(2,0);
    cout << "Triangle: " << (isBipartite(triangle) ? "Bipartite" : "Not bipartite ✗") << "\n";

    cout << "\n===== Connected Components =====\n";
    Graph disc(7);
    disc.addEdge(0,1); disc.addEdge(1,2); disc.addEdge(3,4); // 3 components: {0,1,2},{3,4},{5},{6}
    cout << "Components: " << countComponents(disc) << " (expect 4)\n";

    cout << "\n===== Multi-Source BFS =====\n";
    Graph grid(9); // 3x3 grid
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) {
        if (j+1 < 3) grid.addEdge(i*3+j, i*3+j+1);
        if (i+1 < 3) grid.addEdge(i*3+j, (i+1)*3+j);
    }
    vector<int> sources = {0, 8}; // top-left and bottom-right corners
    auto mdist = multiSourceBFS(grid, sources);
    cout << "Distance to nearest corner (3x3 grid):\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) cout << mdist[i*3+j] << " ";
        cout << "\n";
    }

    return 0;
}
