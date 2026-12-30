/*
===========================================================
PROBLEM:
Advanced shortest path variants where standard BFS/Dijkstra
needs modification:

1. Shortest path with at most k edges (Bellman-Ford / BFS layers)
2. Cheapest flights within k stops (LC 787)
3. Shortest path with obstacles elimination (LC 1293)
4. Minimum effort path (LC 1631) — minimize max edge weight
5. Path with minimum effort — binary search + BFS/DFS

===========================================================
INTUITION (How to think):

K-STOP FLIGHTS (Bellman-Ford variant):
- State = (node, stops_used).
- Run at most k+1 relaxation rounds of Bellman-Ford.
- dist[v] = min cost to reach v using at most (round) edges.
- Copy array before each round to prevent using more than 1 edge/round.

OBSTACLES ELIMINATION (BFS with state):
- State = (row, col, obstacles_eliminated).
- BFS where state includes how many walls we've removed.
- dist[r][c][k] = min steps to reach (r,c) using ≤k eliminations.

MIN EFFORT PATH:
- Effort = max absolute difference along path.
- Binary search on answer (effort value) + BFS/DFS to check feasibility.
- Or: Dijkstra where dist[r][c] = min possible max-diff to reach (r,c).

GENERAL PATTERN for modified shortest path:
- When state has extra dimensions (stops, keys, health) →
  expand the state space: dist[node][extra] instead of dist[node].
- Use priority queue (Dijkstra) or BFS depending on edge weights.

===========================================================
TIME  COMPLEXITY:
  K-stop: O(K * E)
  Obstacles: O(R * C * K) with BFS
  Min Effort: O(R * C * log(maxVal)) binary search
             or O(R * C * log(R*C)) Dijkstra
SPACE COMPLEXITY: O(state space size)
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// ========== 1. CHEAPEST FLIGHTS WITH K STOPS ==========
// n cities, flights={from,to,price}, src→dst in at most k stops
int findCheapestPrice(int n, vector<tuple<int,int,int>>& flights, int src, int dst, int k) {
    vector<int> dist(n, INF);
    dist[src] = 0;

    // k stops = k+1 edges; run k+1 Bellman-Ford rounds
    for (int i = 0; i <= k; i++) {
        vector<int> temp = dist; // copy to prevent using >1 edge per round
        for (auto& [u, v, w] : flights) {
            if (dist[u] != INF && dist[u] + w < temp[v]) {
                temp[v] = dist[u] + w;
            }
        }
        dist = temp;
    }
    return dist[dst] == INF ? -1 : dist[dst];
}

// ========== 2. SHORTEST PATH ELIMINATING k OBSTACLES ==========
// grid: 0=free, 1=obstacle. Find min steps from (0,0) to (R-1,C-1)
// Can eliminate at most k obstacles
int shortestPathObstacles(vector<vector<int>>& grid, int k) {
    int R = grid.size(), C = grid[0].size();
    // dist[r][c][elim] = min steps using elim eliminations
    vector<vector<vector<int>>> dist(R, vector<vector<int>>(C, vector<int>(k+1, INF)));
    // BFS: state = {steps, r, c, elim_used}
    queue<tuple<int,int,int,int>> q; // {r, c, elim, steps}
    dist[0][0][0] = 0;
    q.push({0, 0, 0, 0});

    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};

    while (!q.empty()) {
        auto [r, c, elim, steps] = q.front(); q.pop();

        if (r == R-1 && c == C-1) return steps;
        if (steps > dist[r][c][elim]) continue;

        for (int i = 0; i < 4; i++) {
            int nr = r+dr[i], nc = c+dc[i];
            if (nr<0 || nr>=R || nc<0 || nc>=C) continue;
            int newElim = elim + grid[nr][nc]; // +1 if obstacle
            if (newElim <= k && steps+1 < dist[nr][nc][newElim]) {
                dist[nr][nc][newElim] = steps+1;
                q.push({nr, nc, newElim, steps+1});
            }
        }
    }
    return -1;
}

// ========== 3. MINIMUM EFFORT PATH ==========
// effort = max |height difference| along path
// Find path from (0,0) to (R-1,C-1) minimizing effort
int minimumEffortPath(vector<vector<int>>& heights) {
    int R = heights.size(), C = heights[0].size();
    // Dijkstra: dist[r][c] = min possible effort to reach (r,c)
    vector<vector<int>> dist(R, vector<int>(C, INF));
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;

    dist[0][0] = 0;
    pq.push({0, 0, 0}); // {effort, r, c}

    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};

    while (!pq.empty()) {
        auto [eff, r, c] = pq.top(); pq.pop();

        if (r == R-1 && c == C-1) return eff;
        if (eff > dist[r][c]) continue;

        for (int i = 0; i < 4; i++) {
            int nr = r+dr[i], nc = c+dc[i];
            if (nr<0||nr>=R||nc<0||nc>=C) continue;
            int newEff = max(eff, abs(heights[nr][nc] - heights[r][c]));
            if (newEff < dist[nr][nc]) {
                dist[nr][nc] = newEff;
                pq.push({newEff, nr, nc});
            }
        }
    }
    return dist[R-1][C-1];
}

// ========== 4. PATH WITH MAXIMUM PROBABILITY ==========
// Find path from start to end maximizing product of probabilities
double maxProbability(int n, vector<pair<int,int>>& edges, vector<double>& succProb, int start, int end) {
    vector<vector<pair<int,double>>> adj(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        adj[edges[i].first].push_back({edges[i].second, succProb[i]});
        adj[edges[i].second].push_back({edges[i].first, succProb[i]});
    }

    vector<double> prob(n, 0.0);
    prob[start] = 1.0;
    // Max-heap: {probability, node}
    priority_queue<pair<double,int>> pq;
    pq.push({1.0, start});

    while (!pq.empty()) {
        auto [p, u] = pq.top(); pq.pop();
        if (u == end) return p;
        if (p < prob[u]) continue;
        for (auto& [v, w] : adj[u]) {
            if (prob[u] * w > prob[v]) {
                prob[v] = prob[u] * w;
                pq.push({prob[v], v});
            }
        }
    }
    return 0.0;
}

int main() {
    // Cheapest flights
    {
        vector<tuple<int,int,int>> flights = {{0,1,100},{1,2,100},{0,2,500}};
        cout << "Cheapest 0→2 (k=1): " << findCheapestPrice(3, flights, 0, 2, 1) << "\n";
    }

    // Obstacle elimination
    {
        vector<vector<int>> grid = {{0,0,0},{1,1,0},{0,0,0},{0,1,1},{0,0,0}};
        cout << "Obstacle path (k=1): " << shortestPathObstacles(grid, 1) << "\n";
    }

    // Minimum effort
    {
        vector<vector<int>> heights = {{1,2,2},{3,8,2},{5,3,5}};
        cout << "Min effort: " << minimumEffortPath(heights) << "\n";
    }

    // Max probability
    {
        vector<pair<int,int>> edges = {{0,1},{1,2},{0,2}};
        vector<double> prob = {0.5, 0.5, 0.2};
        cout << "Max prob 0→2: " << maxProbability(3, edges, prob, 0, 2) << "\n";
    }

    return 0;
}
