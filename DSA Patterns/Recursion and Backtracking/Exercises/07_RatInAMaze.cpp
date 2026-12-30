/*
=============================================================================
    RECURSION PATTERN 7: RAT IN A MAZE
    Category: Classic Backtracking
    Type: Pathfinding
=============================================================================
INTUITION:
  A rat starts at (0,0) in an N×N maze and must reach (N-1,N-1).
  Cells with 1 are open; cells with 0 are blocked.
  The rat can move in 4 directions (or 8 in extended version).

  BACKTRACKING APPROACH:
    1. Mark current cell as visited.
    2. Try all possible moves (Down, Left, Right, Up — sorted alphabetically
       to get lexicographically smallest paths first).
    3. If a move leads to a valid, unvisited cell: recurse.
    4. If destination reached: record the path.
    5. If no move works: UNMARK (backtrack) and return false.

  VALIDITY CHECK:
    - Within bounds (0 <= r,c < n)
    - Cell is open (maze[r][c] == 1)
    - Not already visited

  The rat marks visited cells to avoid cycles.

  TC: O(4^(N*N)) worst case   SC: O(N*N) for visited + path
*/

#include <bits/stdc++.h>
using namespace std;

// ---- FIND ALL PATHS ----
void findPaths(vector<vector<int>>& maze, int r, int c, int n,
               string path, vector<string>& allPaths,
               vector<vector<bool>>& visited) {
    if (r == n-1 && c == n-1) {
        allPaths.push_back(path);
        return;
    }

    // Directions: D=Down, L=Left, R=Right, U=Up (alphabetical order)
    int dr[] = {1,  0, 0, -1};
    int dc[] = {0, -1, 1,  0};
    char dd[] = {'D', 'L', 'R', 'U'};

    for (int i = 0; i < 4; i++) {
        int nr = r + dr[i], nc = c + dc[i];
        if (nr >= 0 && nr < n && nc >= 0 && nc < n
            && maze[nr][nc] == 1 && !visited[nr][nc]) {
            visited[nr][nc] = true;       // mark
            findPaths(maze, nr, nc, n, path + dd[i], allPaths, visited);
            visited[nr][nc] = false;      // unmark (backtrack)
        }
    }
}

vector<string> ratMaze(vector<vector<int>>& maze) {
    int n = maze.size();
    vector<string> allPaths;
    if (maze[0][0] == 0 || maze[n-1][n-1] == 0) return allPaths;

    vector<vector<bool>> visited(n, vector<bool>(n, false));
    visited[0][0] = true;
    findPaths(maze, 0, 0, n, "", allPaths, visited);
    return allPaths;
}

// ---- FIND ONE PATH (return true/false) ----
bool findOnePath(vector<vector<int>>& maze, int r, int c, int n,
                 vector<pair<int,int>>& path) {
    if (r < 0 || r >= n || c < 0 || c >= n || maze[r][c] == 0) return false;
    if (r == n-1 && c == n-1) { path.push_back({r,c}); return true; }

    maze[r][c] = 0; // mark as visited (block temporarily)
    path.push_back({r,c});

    if (findOnePath(maze, r+1, c, n, path)) return true;
    if (findOnePath(maze, r,   c+1, n, path)) return true;
    if (findOnePath(maze, r-1, c, n, path)) return true;
    if (findOnePath(maze, r,   c-1, n, path)) return true;

    path.pop_back();  // backtrack
    maze[r][c] = 1;   // unblock
    return false;
}

void printMazeWithPath(vector<vector<int>>& maze, vector<pair<int,int>>& path) {
    int n = maze.size();
    set<pair<int,int>> onPath(path.begin(), path.end());
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (onPath.count({r,c})) cout << "* ";
            else cout << maze[r][c] << " ";
        }
        cout << "\n";
    }
}

int main() {
    cout << "=== RAT IN A MAZE — ALL PATHS ===\n";
    vector<vector<int>> maze1 = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };
    auto paths = ratMaze(maze1);
    cout << "Found " << paths.size() << " path(s):\n";
    for (auto& p : paths) cout << "  " << p << "\n";

    cout << "\n=== 5x5 MAZE ===\n";
    vector<vector<int>> maze2 = {
        {1, 1, 0, 1, 1},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1}
    };
    auto paths2 = ratMaze(maze2);
    cout << "Found " << paths2.size() << " path(s):\n";
    for (auto& p : paths2) cout << "  " << p << "\n";

    cout << "\n=== VISUALIZE ONE PATH ===\n";
    vector<vector<int>> maze3 = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };
    vector<pair<int,int>> path;
    vector<vector<int>> mazeCopy = maze3;
    if (findOnePath(mazeCopy, 0, 0, 4, path)) {
        cout << "Path found (* = visited):\n";
        printMazeWithPath(maze3, path);
        cout << "Coordinates: ";
        for (auto [r,c] : path) cout << "(" << r << "," << c << ") ";
        cout << "\n";
    } else {
        cout << "No path found.\n";
    }

    return 0;
}
