/*
===========================================================
PROBLEM:
Multi-source BFS starts BFS simultaneously from MULTIPLE
source nodes. Find the distance of every node from its
nearest source.

Classic applications:
  1. Distance from nearest gate/exit in a grid (LeetCode 286)
  2. Rotting oranges — all rotten spread simultaneously (LC 994)
  3. Distance from all '1' cells in binary matrix (LC 542)
  4. Walls and gates

Example (Rotting Oranges):
  Grid: 2=rotten, 1=fresh, 0=empty
  All rotten oranges spread simultaneously each minute.
  Find min minutes until all fresh oranges are rotten (-1 if impossible).

===========================================================
INTUITION (How to think):
- Key insight: if we run BFS separately from each source,
  we'd do O(S * V) work. Multi-source BFS does O(V + E) total.
- TRICK: Add ALL source nodes to the queue at the start
  with distance 0. Then run a single BFS.
- Why correct? BFS processes nodes level by level. Since all
  sources start at level 0, every node is visited at the
  minimum distance from any source.
- Think of it as: add a virtual "super-source" node connected
  to all real sources with weight 0. Then run standard BFS.
- For grid problems: the "edges" are 4-directional moves.

ROTTING ORANGES EXTRA:
- After BFS, if any fresh orange remains (value 1 in grid),
  return -1. Otherwise return max distance recorded.

===========================================================
TIME  COMPLEXITY: O(R * C) — each cell visited at most once
SPACE COMPLEXITY: O(R * C) — queue + distance array
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// ========== 1. MULTI-SOURCE BFS ON GRAPH ==========
// sources: list of starting nodes
// Returns dist[i] = min distance from any source to node i
vector<int> multiSourceBFS(int n, vector<vector<int>>& adj, vector<int>& sources) {
    vector<int> dist(n, -1);
    queue<int> q;

    for (int s : sources) {
        dist[s] = 0;
        q.push(s);
    }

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

// ========== 2. ROTTING ORANGES ==========
// grid: 0=empty, 1=fresh, 2=rotten
int rottingOranges(vector<vector<int>> grid) {
    int R = grid.size(), C = grid[0].size();
    queue<pair<int,int>> q;
    int freshCount = 0;

    // Add all initial rotten oranges as sources
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (grid[i][j] == 2) q.push({i, j});
            if (grid[i][j] == 1) freshCount++;
        }
    }

    if (freshCount == 0) return 0; // no fresh oranges

    int minutes = 0;

    while (!q.empty()) {
        int sz = q.size();
        bool anyRotten = false;
        // Process one level (one minute)
        for (int k = 0; k < sz; k++) {
            auto [r, c] = q.front(); q.pop();
            for (int i = 0; i < 4; i++) {
                int nr = r + dr[i], nc = c + dc[i];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    freshCount--;
                    anyRotten = true;
                    q.push({nr, nc});
                }
            }
        }
        if (anyRotten) minutes++;
    }

    return freshCount == 0 ? minutes : -1;
}

// ========== 3. 01 MATRIX — DISTANCE FROM NEAREST 0 ==========
vector<vector<int>> nearestZero(vector<vector<int>>& mat) {
    int R = mat.size(), C = mat[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
    queue<pair<int,int>> q;

    // All 0-cells are sources
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (mat[i][j] == 0) { dist[i][j] = 0; q.push({i,j}); }

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

// ========== 4. WALLS AND GATES ==========
// -1=wall, 0=gate, INF=empty room
// Fill each empty room with distance to nearest gate
void wallsAndGates(vector<vector<int>>& rooms) {
    int R = rooms.size(), C = rooms[0].size();
    const int INF = INT_MAX;
    queue<pair<int,int>> q;

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (rooms[i][j] == 0) q.push({i,j}); // gates are sources

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr>=0 && nr<R && nc>=0 && nc<C && rooms[nr][nc] == INF) {
                rooms[nr][nc] = rooms[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
}

int main() {
    // Graph multi-source BFS
    {
        int n = 7;
        vector<vector<int>> adj(n);
        auto add = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
        add(0,1); add(1,2); add(2,3); add(3,4); add(4,5); add(5,6);
        vector<int> sources = {0, 6};
        auto dist = multiSourceBFS(n, adj, sources);
        cout << "Multi-source dist (sources 0,6): ";
        for (int d : dist) cout << d << " ";
        cout << "\n";
    }

    // Rotting oranges
    {
        vector<vector<int>> grid = {{2,1,1},{1,1,0},{0,1,1}};
        cout << "Rotting oranges: " << rottingOranges(grid) << " minutes\n";
    }

    // 01 Matrix
    {
        vector<vector<int>> mat = {{0,0,0},{0,1,0},{1,1,1}};
        auto dist = nearestZero(mat);
        cout << "01 Matrix distances:\n";
        for (int i = 0; i < (int)mat.size(); i++) {
            for (int j = 0; j < (int)mat[0].size(); j++) cout << dist[i][j] << " ";
            cout << "\n";
        }
    }

    // Walls and Gates
    {
        const int INF = INT_MAX;
        vector<vector<int>> rooms = {
            {INF,-1,0,INF},{INF,INF,INF,-1},{INF,-1,INF,-1},{0,-1,INF,INF}
        };
        wallsAndGates(rooms);
        cout << "Walls and Gates:\n";
        for (int i = 0; i < (int)rooms.size(); i++) {
            for (int j = 0; j < (int)rooms[0].size(); j++) {
                if (rooms[i][j]==INF) cout << "INF "; else cout << rooms[i][j] << "   ";
            }
            cout << "\n";
        }
    }

    return 0;
}
