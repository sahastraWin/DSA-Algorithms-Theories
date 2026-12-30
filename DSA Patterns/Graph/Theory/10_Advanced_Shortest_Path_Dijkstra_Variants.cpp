#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

// ─────────────────────────────────────────────
// MULTI-SOURCE BFS
// Sources are initialized with distance 0
// e.g., "01 matrix" — distance from nearest 0
// ─────────────────────────────────────────────

vector<vector<int>> multiSourceBFS(
    vector<vector<int>>& grid, int rows, int cols
) {
    vector<vector<int>> dist(rows, vector<int>(cols, INF));
    queue<pair<int,int>> q;

    // Add all sources (cells with value 0) simultaneously
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (grid[r][c] == 0) {
                dist[r][c] = 0;
                q.push({r, c});
            }

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                && dist[nr][nc] == INF) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

// ─────────────────────────────────────────────
// DIJKSTRA WITH K STOPS CONSTRAINT
// State: (cost, node, stopsUsed)
// dist[node][stops] = min cost to reach node using exactly 'stops' intermediate nodes
// ─────────────────────────────────────────────

int cheapestFlightsKStops(
    int n, vector<vector<int>>& flights, int src, int dst, int k
) {
    // adj[u] = { {v, cost} }
    vector<vector<pair<int,int>>> adj(n);
    for (auto& f : flights)
        adj[f[0]].push_back({f[1], f[2]});

    // dist[node][stops] = min cost
    vector<vector<int>> dist(n, vector<int>(k + 2, INF));
    // min-heap: {cost, node, stopsUsed}
    priority_queue<tuple<int,int,int>,
                   vector<tuple<int,int,int>>,
                   greater<>> pq;

    dist[src][0] = 0;
    pq.push({0, src, 0});

    while (!pq.empty()) {
        auto [cost, node, stops] = pq.top();
        pq.pop();

        if (node == dst) return cost;  // first time reaching dst is optimal
        if (stops > k) continue;       // used too many stops
        if (cost > dist[node][stops]) continue;  // stale

        for (auto [neighbor, weight] : adj[node]) {
            int newCost = cost + weight;
            int newStops = stops + 1;
            if (newStops <= k + 1 && newCost < dist[neighbor][newStops]) {
                dist[neighbor][newStops] = newCost;
                pq.push({newCost, neighbor, newStops});
            }
        }
    }
    return dist[dst][k + 1] == INF ? -1 : dist[dst][k + 1];
}

// ─────────────────────────────────────────────
// DIJKSTRA WITH FORBIDDEN NODES
// Can't pass through certain nodes
// ─────────────────────────────────────────────

int dijkstraForbidden(
    vector<vector<pair<int,int>>>& adj,
    int src, int dst, int n,
    vector<bool>& forbidden
) {
    vector<int> dist(n, INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;

    if (forbidden[src] || forbidden[dst]) return -1;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        if (d > dist[node]) continue;
        if (node == dst) return d;

        for (auto [neighbor, weight] : adj[node]) {
            if (forbidden[neighbor]) continue;  // skip forbidden
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbor]) {
                dist[neighbor] = newDist;
                pq.push({newDist, neighbor});
            }
        }
    }
    return dist[dst] == INF ? -1 : dist[dst];
}

// ─────────────────────────────────────────────
// PATH WITH MINIMUM EFFORT (grid Dijkstra)
// Effort = max absolute difference along path
// State: (effort, row, col)
// ─────────────────────────────────────────────

int minimumEffortPath(vector<vector<int>>& heights) {
    int rows = heights.size(), cols = heights[0].size();
    vector<vector<int>> effort(rows, vector<int>(cols, INF));
    // min-heap: {effort, row, col}
    priority_queue<tuple<int,int,int>,
                   vector<tuple<int,int,int>>,
                   greater<>> pq;

    effort[0][0] = 0;
    pq.push({0, 0, 0});

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    while (!pq.empty()) {
        auto [e, r, c] = pq.top();
        pq.pop();

        if (r == rows - 1 && c == cols - 1) return e;
        if (e > effort[r][c]) continue;

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;

            int diff = abs(heights[nr][nc] - heights[r][c]);
            int newEffort = max(e, diff);  // bottleneck: max diff on path

            if (newEffort < effort[nr][nc]) {
                effort[nr][nc] = newEffort;
                pq.push({newEffort, nr, nc});
            }
        }
    }
    return 0;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Example: Multi-source BFS (01 Matrix)
    int rows, cols;
    cin >> rows >> cols;
    vector<vector<int>> grid(rows, vector<int>(cols));
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            cin >> grid[r][c];

    auto dist = multiSourceBFS(grid, rows, cols);
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++)
            cout << dist[r][c] << " ";
        cout << "\n";
    }

    return 0;
}

/*
TIME COMPLEXITY:
  Multi-source BFS: O(rows * cols)
  Dijkstra with K stops: O(E * K * log(V * K))
    State space: V * K nodes, E * K edges
  Dijkstra forbidden: O((V + E) log V)
  Minimum Effort Path: O(rows * cols * log(rows * cols))

SPACE COMPLEXITY:
  Multi-source BFS: O(rows * cols) for dist + queue
  K stops Dijkstra: O(V * K) for dist array
  Minimum Effort: O(rows * cols)
*/
