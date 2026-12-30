/*
=============================================================================
  FLOOD FILL ALGORITHM
=============================================================================
  Category      : Traversal & Search
  Function      : Identify and fill a connected region in a grid/graph.
  Algorithm Type: Traversal (DFS/BFS application)

  INTUITION:
  Starting from a seed cell, propagate to all 4 (or 8) connected cells
  that share the same color/value. Replace them with a new color/value.
  Classic application: MS Paint bucket tool, island counting, region labeling.

  ALGORITHM:
    floodFill(grid, row, col, targetColor, newColor):
      if out of bounds or color != targetColor: return
      set color = newColor
      recurse on 4/8 neighbors

  VARIANTS:
    - 4-connectivity: up/down/left/right
    - 8-connectivity: includes diagonals
    - BFS version: avoids stack overflow on large grids

  APPLICATIONS:
    - Count islands (LeetCode 200)
    - Surrounded regions
    - Number of enclaves
    - Connected component labeling

  0-BASED grid indexing.
  TC: O(R * C) — each cell visited at most once
  SC: O(R * C) recursion / queue
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// 4-directional flood fill (DFS)
void floodFillDFS(vector<vector<int>>& grid, int r, int c, int target, int newColor) {
    int R = grid.size(), C = grid[0].size();
    if (r < 0 || r >= R || c < 0 || c >= C) return;
    if (grid[r][c] != target || grid[r][c] == newColor) return;
    grid[r][c] = newColor;
    floodFillDFS(grid, r+1, c, target, newColor);
    floodFillDFS(grid, r-1, c, target, newColor);
    floodFillDFS(grid, r, c+1, target, newColor);
    floodFillDFS(grid, r, c-1, target, newColor);
}

// BFS flood fill (safe for large grids — no stack overflow)
void floodFillBFS(vector<vector<int>>& grid, int r, int c, int newColor) {
    int R = grid.size(), C = grid[0].size();
    int target = grid[r][c];
    if (target == newColor) return;
    queue<pair<int,int>> q;
    grid[r][c] = newColor;
    q.push({r, c});
    int dr[] = {1,-1,0,0};
    int dc[] = {0,0,1,-1};
    while (!q.empty()) {
        auto [row, col] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = row+dr[d], nc = col+dc[d];
            if (nr>=0 && nr<R && nc>=0 && nc<C && grid[nr][nc]==target) {
                grid[nr][nc] = newColor;
                q.push({nr, nc});
            }
        }
    }
}

// 8-directional flood fill
void floodFill8(vector<vector<int>>& grid, int r, int c, int target, int newColor) {
    int R = grid.size(), C = grid[0].size();
    if (r<0||r>=R||c<0||c>=C||grid[r][c]!=target||grid[r][c]==newColor) return;
    grid[r][c] = newColor;
    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++)
            if (dr||dc) floodFill8(grid, r+dr, c+dc, target, newColor);
}

// Count number of islands (connected regions of 1s)
int countIslands(vector<vector<int>> grid) {
    int R = grid.size(), C = grid[0].size(), count = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (grid[i][j] == 1) {
                floodFillDFS(grid, i, j, 1, 0); // sink the island
                count++;
            }
    return count;
}

// Label all connected components with unique IDs
vector<vector<int>> labelComponents(vector<vector<int>>& grid) {
    int R = grid.size(), C = grid[0].size();
    vector<vector<int>> labels(R, vector<int>(C, -1));
    int label = 0;
    int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (grid[i][j] == 1 && labels[i][j] == -1) {
                queue<pair<int,int>> q;
                labels[i][j] = label;
                q.push({i,j});
                while (!q.empty()) {
                    auto [r,c] = q.front(); q.pop();
                    for (int d = 0; d < 4; d++) {
                        int nr = r+dr[d], nc = c+dc[d];
                        if (nr>=0&&nr<R&&nc>=0&&nc<C&&grid[nr][nc]==1&&labels[nr][nc]==-1) {
                            labels[nr][nc] = label;
                            q.push({nr,nc});
                        }
                    }
                }
                label++;
            }
        }
    return labels;
}

void printGrid(vector<vector<int>>& grid) {
    for (auto& row : grid) { for (int x : row) cout << x << " "; cout << "\n"; }
}

int main() {
    cout << "===== Flood Fill DFS (4-directional) =====\n";
    vector<vector<int>> g1 = {
        {1,1,0,0,0},
        {1,1,0,1,1},
        {0,0,0,1,1},
        {0,0,0,0,0}
    };
    cout << "Before:\n"; printGrid(g1);
    floodFillDFS(g1, 0, 0, 1, 9);
    cout << "After flood fill (0,0) → 9:\n"; printGrid(g1);

    cout << "\n===== Flood Fill BFS =====\n";
    vector<vector<int>> g2 = {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    };
    cout << "Before:\n"; printGrid(g2);
    floodFillBFS(g2, 1, 1, 5);
    cout << "After flood fill BFS (1,1) → 5:\n"; printGrid(g2);

    cout << "\n===== 8-Directional Fill =====\n";
    vector<vector<int>> g3 = {
        {1,0,1},
        {0,1,0},
        {1,0,1}
    };
    cout << "Before (checkerboard):\n"; printGrid(g3);
    floodFill8(g3, 0, 0, 1, 9); // with 8-conn, all 1s connected via diagonals
    cout << "After 8-dir fill (0,0) → 9:\n"; printGrid(g3);

    cout << "\n===== Count Islands =====\n";
    vector<vector<int>> islands = {
        {1,1,0,0,0},
        {1,1,0,0,0},
        {0,0,1,0,0},
        {0,0,0,1,1}
    };
    cout << "Grid:\n"; printGrid(islands);
    cout << "Islands = " << countIslands(islands) << " (expect 3)\n";

    cout << "\n===== Label Connected Components =====\n";
    vector<vector<int>> comp_grid = {
        {1,1,0,1,0},
        {1,0,0,1,0},
        {0,0,1,0,0},
        {0,1,1,0,1}
    };
    cout << "Grid:\n"; printGrid(comp_grid);
    auto labels = labelComponents(comp_grid);
    cout << "Labels (-1=background):\n"; printGrid(labels);

    return 0;
}
