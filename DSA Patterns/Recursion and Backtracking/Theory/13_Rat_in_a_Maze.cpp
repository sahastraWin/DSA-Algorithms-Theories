/*
 * Rat in a Maze - Path Finding
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(vector<vector<int>>& maze, int r, int c, int n,
               string path, vector<string>& result,
               vector<vector<bool>>& visited) {
    if (r == n - 1 && c == n - 1) {
        result.push_back(path);   // reached destination
        return;
    }

    // Direction arrays: Down, Left, Right, Up
    int dr[] = {1, 0, 0, -1};
    int dc[] = {0, -1, 1, 0};
    char dir[] = {'D', 'L', 'R', 'U'};

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];

        if (nr >= 0 && nr < n && nc >= 0 && nc < n
            && maze[nr][nc] == 1 && !visited[nr][nc]) {

            visited[nr][nc] = true;                              // MAKE
            backtrack(maze, nr, nc, n, path + dir[d],
                      result, visited);                          // RECURSE
            visited[nr][nc] = false;                             // UNDO
        }
    }
}

int main() {
    vector<vector<int>> m = {{1, 0, 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1}};
    vector<vector<bool>> vis(4, vector<bool>(4, false));
    vis[0][0] = true;                       // mark the start before the first call
    vector<string> res;
    backtrack(m, 0, 0, 4, "", res, vis);
    assert((res == vector<string>{"DDRDRR", "DRDDRR"}));
    cout << "Rat in a Maze: all checks passed\n";
    return 0;
}
