/*
===========================================================
PROBLEM:
Given a 2D grid of size R x C where cells are either '0'(water)
or '1'(land), count the number of islands.
An island is a group of connected '1's (4-directionally).

Example:
  Input:
    1 1 0 0 0
    1 1 0 0 0
    0 0 1 0 0
    0 0 0 1 1
  Output: 3 islands

===========================================================
INTUITION (How to think):
- A 2D grid is just a graph where each cell (r,c) is a node
  connected to its 4 neighbors (up/down/left/right).
- Traverse cells: when we find an unvisited '1', that's a
  new island — launch BFS/DFS from it and mark all
  reachable '1' cells as visited.
- Count how many times we launch a new BFS/DFS.
- Boundary check: (nr >= 0 && nr < R && nc >= 0 && nc < C).
- dr/dc arrays (direction arrays) clean up the 4-neighbor
  logic to avoid writing 4 separate if-blocks.

===========================================================
TIME  COMPLEXITY: O(R * C) — every cell visited at most once
SPACE COMPLEXITY: O(R * C) — visited array + BFS queue/DFS stack
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 4-directional movement: up, down, left, right
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// 8-directional (diagonals too):
// int dr[] = {-1,-1,-1, 0, 0, 1, 1, 1};
// int dc[] = {-1, 0, 1,-1, 1,-1, 0, 1};

int R, C;

// ---------- BFS FLOOD FILL ----------
void bfsFlood(int sr, int sc, vector<vector<char>>& grid, vector<vector<bool>>& vis) {
    queue<pair<int,int>> q;
    vis[sr][sc] = true;
    q.push({sr, sc});

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C
                && !vis[nr][nc] && grid[nr][nc] == '1') {
                vis[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }
}

// ---------- DFS FLOOD FILL ----------
void dfsFlood(int r, int c, vector<vector<char>>& grid, vector<vector<bool>>& vis) {
    vis[r][c] = true;

    for (int i = 0; i < 4; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (nr >= 0 && nr < R && nc >= 0 && nc < C
            && !vis[nr][nc] && grid[nr][nc] == '1') {
            dfsFlood(nr, nc, grid, vis);
        }
    }
}

int countIslandsBFS(vector<vector<char>>& grid) {
    vector<vector<bool>> vis(R, vector<bool>(C, false));
    int count = 0;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!vis[i][j] && grid[i][j] == '1') {
                count++;
                bfsFlood(i, j, grid, vis);
            }
        }
    }
    return count;
}

int countIslandsDFS(vector<vector<char>>& grid) {
    vector<vector<bool>> vis(R, vector<bool>(C, false));
    int count = 0;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!vis[i][j] && grid[i][j] == '1') {
                count++;
                dfsFlood(i, j, grid, vis);
            }
        }
    }
    return count;
}

// ---------- MULTI-SOURCE BFS (e.g., 0-1 distance from all '1' cells) ----------
// Returns distance of each cell from nearest '1'
vector<vector<int>> multiSourceBFS(vector<vector<char>>& grid) {
    vector<vector<int>> dist(R, vector<int>(C, -1));
    queue<pair<int,int>> q;

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (grid[i][j] == '1') {
                dist[i][j] = 0;
                q.push({i, j});
            }

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

int main() {
    R = 4; C = 5;
    vector<vector<char>> grid = {
        {'1','1','0','0','0'},
        {'1','1','0','0','0'},
        {'0','0','1','0','0'},
        {'0','0','0','1','1'}
    };

    cout << "Islands (BFS): " << countIslandsBFS(grid) << "\n";
    cout << "Islands (DFS): " << countIslandsDFS(grid) << "\n";

    cout << "\nMulti-source BFS distance from '1' cells:\n";
    auto dist = multiSourceBFS(grid);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << dist[i][j] << " ";
        cout << "\n";
    }

    return 0;
}
