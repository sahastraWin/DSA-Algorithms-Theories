/*
=============================================================================
QUESTION:
    Given a graph where each edge has weight 0 or 1, find the shortest path
    from a source to all other nodes using 0-1 BFS with a Deque.
    Also apply to:
    1. Minimum cost to reach bottom-right of a grid (0 cost: move in current
       direction, 1 cost: change direction)
    2. Minimum number of flips to make a binary matrix zero-reachable

INTUITION:
    PROBLEM WITH STANDARD BFS: works for unit-weight edges.
    PROBLEM WITH DIJKSTRA: O((V+E) log V) — overkill for 0-1 weights.

    0-1 BFS uses a DEQUE as a priority queue substitute:
      Edge weight 0 → push to FRONT (high priority, like "free" move)
      Edge weight 1 → push to BACK  (lower priority, costs one unit)

    WHY THIS WORKS:
      Deque front always has the minimum distance node (invariant maintained
      by the push strategy). This is essentially Dijkstra's algorithm where
      the priority queue is replaced by a deque, possible ONLY because weights
      are 0 or 1 (deque can maintain a sorted window of distances differing
      by at most 1).

    PROOF OF CORRECTNESS:
      At any point, the deque contains nodes with distances d or d+1.
      Nodes with distance d are at the FRONT, d+1 at the BACK.
      Visiting a node, if we use a 0-edge: neighbor has same dist → FRONT.
      If we use a 1-edge: neighbor has dist+1 → BACK.

    ALGORITHM:
      dist[src] = 0, all others = INF.
      Push src to deque.
      While deque not empty:
        Pop u from FRONT.
        For each edge (u, v, w):
          if dist[u] + w < dist[v]:
            dist[v] = dist[u] + w
            if w == 0: push v to FRONT
            if w == 1: push v to BACK

TC: O(V + E) — same as BFS!
SC: O(V + E)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 0-1 BFS on a general graph
// adj[u] = {(v, weight)} where weight is 0 or 1
vector<int> zeroOneBFS(int n, int src, vector<vector<pair<int,int>>>& adj) {
    vector<int> dist(n, INT_MAX);
    dist[src] = 0;
    deque<int> dq;
    dq.push_front(src);

    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);   // free edge → front
                else        dq.push_back(v);     // cost edge → back
            }
        }
    }
    return dist;
}

// Minimum cost to traverse a grid:
// grid[i][j] has a direction (1=R,2=L,3=D,4=U).
// Moving in the stored direction costs 0; changing direction costs 1.
// Find min cost from (0,0) to (R-1,C-1).
int minCostGrid(vector<vector<int>>& grid) {
    int R = grid.size(), C = grid[0].size();
    vector<vector<int>> dist(R, vector<int>(C, INT_MAX));
    dist[0][0] = 0;
    deque<pair<int,int>> dq;
    dq.push_front({0, 0});

    // Direction: 1=right, 2=left, 3=down, 4=up
    int dr[] = {0, 0, 0, 1, -1};  // 1-indexed: dr[1]=right→row stays
    int dc[] = {0, 1, -1, 0, 0};  // dc[1]=right→col+1

    while (!dq.empty()) {
        auto [r, c] = dq.front(); dq.pop_front();

        for (int d = 1; d <= 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int cost = (grid[r][c] == d) ? 0 : 1;
            if (dist[r][c] + cost < dist[nr][nc]) {
                dist[nr][nc] = dist[r][c] + cost;
                if (cost == 0) dq.push_front({nr, nc});
                else           dq.push_back({nr, nc});
            }
        }
    }
    return dist[R-1][C-1];
}

// Minimum flips in binary matrix to make all cells 0-reachable
// Move to 4-neighbors: if same value → 0 cost, different → 1 cost (flip)
int minFlipsMatrix(vector<vector<int>>& mat) {
    int R = mat.size(), C = mat[0].size();
    vector<vector<int>> dist(R, vector<int>(C, INT_MAX));
    dist[0][0] = 0;
    deque<pair<int,int>> dq;
    dq.push_front({0, 0});

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    while (!dq.empty()) {
        auto [r, c] = dq.front(); dq.pop_front();
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int cost = (mat[r][c] != mat[nr][nc]) ? 1 : 0;
            if (dist[r][c] + cost < dist[nr][nc]) {
                dist[nr][nc] = dist[r][c] + cost;
                if (cost == 0) dq.push_front({nr, nc});
                else           dq.push_back({nr, nc});
            }
        }
    }
    return dist[R-1][C-1];
}

int main() {
    cout << "=== 0-1 BFS on Graph ===\n";
    int n = 6;
    vector<vector<pair<int,int>>> adj(n);
    auto addEdge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    addEdge(0,1,0); addEdge(0,2,1);
    addEdge(1,3,1); addEdge(2,3,0);
    addEdge(3,4,1); addEdge(4,5,0);

    auto dist = zeroOneBFS(n, 0, adj);
    cout << "  Distances from node 0:\n";
    for (int i = 0; i < n; i++)
        cout << "    dist[" << i << "] = " << dist[i] << "\n";

    cout << "\n=== Minimum Cost Grid Traversal ===\n";
    // 1=right,2=left,3=down,4=up
    vector<vector<int>> grid = {
        {1, 1, 1, 1},
        {2, 2, 2, 2},
        {1, 1, 1, 1},
        {2, 2, 2, 2}
    };
    cout << "  Min cost (0,0) to (3,3): " << minCostGrid(grid) << "\n"; // 3

    cout << "\n=== Min Flips Binary Matrix ===\n";
    vector<vector<int>> mat = {{0,1,0},{0,0,0},{0,0,1}};
    cout << "  Min flips (0,0)→(2,2): " << minFlipsMatrix(mat) << "\n";

    return 0;
}
