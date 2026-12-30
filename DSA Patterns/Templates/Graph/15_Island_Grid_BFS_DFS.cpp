/*
===========================================================
PROBLEM COLLECTION — ISLAND GRID PATTERNS:

1. Count number of islands (LeetCode 200)
2. Max area of an island (LeetCode 695)
3. Perimeter of an island (LeetCode 463)
4. Number of closed islands (LeetCode 1254)
5. Make island (LeetCode 827) — largest island after flipping one 0

Grid: 2D array where 1=land, 0=water (or '1'/'0' chars)
All use 4-directional connectivity.

===========================================================
INTUITION (How to think):
- Every island problem = find connected components in a grid.
- The trick varies:
  1. COUNT: just count DFS/BFS launches.
  2. MAX AREA: return size of each component, take max.
  3. PERIMETER: for each land cell, count its water/boundary neighbors.
     Perimeter contribution per cell = 4 - (number of land neighbors).
  4. CLOSED ISLANDS: islands NOT touching the boundary.
     First, flood-fill all islands touching boundary as "visited".
     Then count remaining unvisited land components.
  5. MAKE ISLAND: label each island with a unique ID and its size.
     For each 0 cell, check 4 neighbors → sum unique island sizes + 1.
     Answer = max over all 0 cells.

===========================================================
TIME  COMPLEXITY: O(R * C) for all variants
SPACE COMPLEXITY: O(R * C) — visited array + recursion stack
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

int R, C;
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

bool inBounds(int r, int c) { return r>=0 && r<R && c>=0 && c<C; }

// ========== 1. COUNT ISLANDS ==========
void dfsFlood(int r, int c, vector<vector<int>>& grid, vector<vector<bool>>& vis) {
    vis[r][c] = true;
    for (int i = 0; i < 4; i++) {
        int nr = r+dr[i], nc = c+dc[i];
        if (inBounds(nr,nc) && !vis[nr][nc] && grid[nr][nc]==1)
            dfsFlood(nr, nc, grid, vis);
    }
}

int countIslands(vector<vector<int>>& grid) {
    R = grid.size(); C = grid[0].size();
    vector<vector<bool>> vis(R, vector<bool>(C, false));
    int count = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (!vis[i][j] && grid[i][j]==1) { count++; dfsFlood(i,j,grid,vis); }
    return count;
}

// ========== 2. MAX AREA OF ISLAND ==========
int dfsArea(int r, int c, vector<vector<int>>& grid, vector<vector<bool>>& vis) {
    vis[r][c] = true;
    int area = 1;
    for (int i = 0; i < 4; i++) {
        int nr = r+dr[i], nc = c+dc[i];
        if (inBounds(nr,nc) && !vis[nr][nc] && grid[nr][nc]==1)
            area += dfsArea(nr, nc, grid, vis);
    }
    return area;
}

int maxAreaIsland(vector<vector<int>>& grid) {
    R = grid.size(); C = grid[0].size();
    vector<vector<bool>> vis(R, vector<bool>(C, false));
    int maxArea = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (!vis[i][j] && grid[i][j]==1)
                maxArea = max(maxArea, dfsArea(i,j,grid,vis));
    return maxArea;
}

// ========== 3. ISLAND PERIMETER ==========
int islandPerimeter(vector<vector<int>>& grid) {
    R = grid.size(); C = grid[0].size();
    int perim = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (grid[i][j] == 1) {
                perim += 4; // start with 4 sides
                // subtract 1 for each adjacent land cell (shared side)
                for (int d = 0; d < 4; d++) {
                    int nr = i+dr[d], nc = j+dc[d];
                    if (inBounds(nr,nc) && grid[nr][nc]==1) perim--;
                }
            }
        }
    }
    return perim;
}

// ========== 4. CLOSED ISLANDS (not touching boundary) ==========
void floodBoundary(int r, int c, vector<vector<int>>& grid, vector<vector<bool>>& vis) {
    if (!inBounds(r,c) || vis[r][c] || grid[r][c]==0) return;
    vis[r][c] = true;
    for (int i = 0; i < 4; i++) floodBoundary(r+dr[i], c+dc[i], grid, vis);
}

int closedIslands(vector<vector<int>>& grid) {
    R = grid.size(); C = grid[0].size();
    vector<vector<bool>> vis(R, vector<bool>(C, false));

    // Mark all boundary-touching land as visited
    for (int i = 0; i < R; i++) {
        floodBoundary(i, 0, grid, vis);
        floodBoundary(i, C-1, grid, vis);
    }
    for (int j = 0; j < C; j++) {
        floodBoundary(0, j, grid, vis);
        floodBoundary(R-1, j, grid, vis);
    }

    // Count remaining unvisited islands
    int count = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (!vis[i][j] && grid[i][j]==1) { count++; dfsFlood(i,j,grid,vis); }
    return count;
}

// ========== 5. MAKE ISLAND (flip one 0) ==========
int dfsLabel(int r, int c, int id, vector<vector<int>>& grid, vector<vector<int>>& label) {
    label[r][c] = id;
    int area = 1;
    for (int i = 0; i < 4; i++) {
        int nr = r+dr[i], nc = c+dc[i];
        if (inBounds(nr,nc) && label[nr][nc]==0 && grid[nr][nc]==1)
            area += dfsLabel(nr, nc, id, grid, label);
    }
    return area;
}

int largestIslandAfterFlip(vector<vector<int>>& grid) {
    R = grid.size(); C = grid[0].size();
    vector<vector<int>> label(R, vector<int>(C, 0));
    vector<int> islandSize = {0, 0}; // islandSize[id] = size, id starts from 1

    int id = 1;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (!label[i][j] && grid[i][j]==1) {
                id++;
                int sz = dfsLabel(i, j, id, grid, label);
                islandSize.push_back(sz);
            }

    int best = islandSize.size() > 2 ? *max_element(islandSize.begin(), islandSize.end()) : 0;

    // Try flipping each 0
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (grid[i][j] == 0) {
                set<int> seen;
                int gain = 1; // the flipped cell itself
                for (int d = 0; d < 4; d++) {
                    int nr = i+dr[d], nc = j+dc[d];
                    if (inBounds(nr,nc) && label[nr][nc] > 0 && !seen.count(label[nr][nc])) {
                        seen.insert(label[nr][nc]);
                        gain += islandSize[label[nr][nc]];
                    }
                }
                best = max(best, gain);
            }
        }
    }
    return min(best, R*C); // cap at total cells
}

int main() {
    vector<vector<int>> grid1 = {
        {1,1,0,0},{1,1,0,0},{0,0,1,0},{0,0,0,1}
    };
    cout << "1. Islands: " << countIslands(grid1) << "\n";
    cout << "2. Max area: " << maxAreaIsland(grid1) << "\n";

    vector<vector<int>> grid2 = {
        {0,1,0,0},{1,1,1,0},{0,1,0,0},{0,0,0,0}
    };
    cout << "3. Perimeter: " << islandPerimeter(grid2) << "\n";

    vector<vector<int>> grid3 = {
        {1,1,1,1},{1,0,0,1},{1,0,0,1},{1,1,1,1}
    };
    cout << "4. Closed islands: " << closedIslands(grid3) << "\n";

    vector<vector<int>> grid4 = {
        {1,0},{0,1}
    };
    cout << "5. Largest after flip: " << largestIslandAfterFlip(grid4) << "\n";

    return 0;
}
