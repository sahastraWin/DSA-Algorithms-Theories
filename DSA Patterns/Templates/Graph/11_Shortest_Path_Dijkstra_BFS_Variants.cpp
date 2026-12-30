/*
===========================================================
PROBLEM:
Find shortest path from source to all other nodes in:
  1. Unweighted graph → BFS (O(V+E))
  2. Weighted graph (non-negative weights) → Dijkstra (O((V+E) log V))
  3. 0-1 weighted graph → 0-1 BFS with deque (O(V+E))
  4. Modified BFS for grid shortest path

Example (Dijkstra):
  n=5, edges: 0-1(4), 0-2(1), 2-1(2), 1-3(1), 2-4(5), 3-4(3)
  Shortest from 0: [0, 3, 1, 4, 6]

===========================================================
INTUITION (How to think):

BFS (unweighted):
- Each edge has weight 1. BFS processes nodes level by level.
- dist[v] = dist[u] + 1 when first discovered.

DIJKSTRA (non-negative weights):
- Greedy: always process the node with smallest known distance.
- Use a min-heap (priority queue) to get the next closest node.
- When we pop (dist, node), if dist > dist[node], skip (stale entry).
- Relax: if dist[u] + weight(u,v) < dist[v], update dist[v].
- Why non-negative only? Negative edge could make a "finalized"
  node's distance smaller → violates greedy assumption.

0-1 BFS (edges weight 0 or 1):
- Use deque instead of queue.
- Weight 0 edge → push to FRONT (same distance level).
- Weight 1 edge → push to BACK (next level).
- This gives O(V+E) instead of O((V+E) log V).

===========================================================
TIME  COMPLEXITY:
  BFS:       O(V + E)
  Dijkstra:  O((V + E) log V)
  0-1 BFS:   O(V + E)
SPACE COMPLEXITY: O(V + E) for all variants
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// ========== 1. BFS SHORTEST PATH (UNWEIGHTED) ==========
vector<int> bfsShortest(int src, int n, vector<vector<int>>& adj) {
    vector<int> dist(n, -1);
    queue<int> q;
    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// Reconstruct path using parent array
vector<int> getPath(int src, int dst, vector<int>& parent) {
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    if (path[0] != src) return {}; // no path
    return path;
}

// ========== 2. DIJKSTRA (WEIGHTED, NON-NEGATIVE) ==========
// adjW[u] = {v, weight}
vector<int> dijkstra(int src, int n, vector<vector<pair<int,int>>>& adjW) {
    vector<int> dist(n, INF);
    // min-heap: {distance, node}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue; // stale entry

        for (int i = 0; i < (int)adjW[u].size(); i++) {
            int v = adjW[u][i].first, w = adjW[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// Dijkstra with path reconstruction
pair<vector<int>, vector<int>> dijkstraWithPath(int src, int n, vector<vector<pair<int,int>>>& adjW) {
    vector<int> dist(n, INF), parent(n, -1);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto& [v, w] : adjW[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, parent};
}

// ========== 3. 0-1 BFS (EDGES ARE 0 OR 1 WEIGHT) ==========
// adjW01[u] = {v, 0 or 1}
vector<int> bfs01(int src, int n, vector<vector<pair<int,int>>>& adjW01) {
    vector<int> dist(n, INF);
    deque<int> dq;
    dist[src] = 0;
    dq.push_back(src);

    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();

        for (int i = 0; i < (int)adjW01[u].size(); i++) {
            int v = adjW01[u][i].first, w = adjW01[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v); // same cost → front
                else        dq.push_back(v);  // cost +1  → back
            }
        }
    }
    return dist;
}

// ========== 4. DIJKSTRA ON GRID ==========
// Grid where each cell has a cost to enter
// Find min cost path from (0,0) to (R-1,C-1)
int dijkstraGrid(vector<vector<int>>& cost) {
    int R = cost.size(), C = cost[0].size();
    vector<vector<int>> dist(R, vector<int>(C, INF));
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;

    dist[0][0] = cost[0][0];
    pq.push({cost[0][0], 0, 0});

    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};

    while (!pq.empty()) {
        auto [d, r, c] = pq.top(); pq.pop();
        if (d > dist[r][c]) continue;

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C) {
                if (dist[r][c] + cost[nr][nc] < dist[nr][nc]) {
                    dist[nr][nc] = dist[r][c] + cost[nr][nc];
                    pq.push({dist[nr][nc], nr, nc});
                }
            }
        }
    }
    return dist[R-1][C-1];
}

int main() {
    // BFS shortest path
    {
        int n = 6;
        vector<vector<int>> adj(n);
        auto add = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
        add(0,1); add(0,2); add(1,3); add(2,4); add(3,5); add(4,5);
        auto dist = bfsShortest(0, n, adj);
        cout << "BFS from 0: ";
        for (int d : dist) cout << d << " ";
        cout << "\n";
    }

    // Dijkstra
    {
        int n = 5;
        vector<vector<pair<int,int>>> adjW(n);
        auto add = [&](int u, int v, int w){
            adjW[u].push_back({v,w}); adjW[v].push_back({u,w});
        };
        add(0,1,4); add(0,2,1); add(2,1,2); add(1,3,1); add(2,4,5); add(3,4,3);
        auto dist = dijkstra(0, n, adjW);
        cout << "Dijkstra from 0: ";
        for (int d : dist) cout << d << " ";
        cout << "\n";
    }

    // 0-1 BFS
    {
        int n = 4;
        vector<vector<pair<int,int>>> adj01(n);
        adj01[0].push_back({1,0}); adj01[1].push_back({0,0});
        adj01[1].push_back({2,1}); adj01[2].push_back({1,1});
        adj01[2].push_back({3,0}); adj01[3].push_back({2,0});
        auto dist = bfs01(0, n, adj01);
        cout << "0-1 BFS from 0: ";
        for (int d : dist) cout << d << " ";
        cout << "\n";
    }

    // Grid Dijkstra
    {
        vector<vector<int>> grid = {{1,3,1},{1,5,1},{4,2,1}};
        cout << "Grid min cost: " << dijkstraGrid(grid) << "\n"; // 7
    }

    return 0;
}
