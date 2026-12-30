/*
 * Rotting Oranges - Multi-Source BFS Classic
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int orangesRotting(vector<vector<int>>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    queue<pair<int,int>> q;
    int fresh = 0;

    // Enqueue all initially rotten oranges
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 2) q.push({r, c});
            if (grid[r][c] == 1) fresh++;
        }

    if (fresh == 0) return 0;  // no fresh oranges

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};
    int minutes = 0;

    while (!q.empty()) {
        int sz = q.size();     // process one full level at a time
        minutes++;

        for (int i = 0; i < sz; i++) {
            auto [r, c] = q.front(); q.pop();

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                    && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    fresh--;
                    q.push({nr, nc});
                }
            }
        }
    }

    return fresh == 0 ? minutes - 1 : -1;
    // -1 because last iteration had no new rottings
}

int main() {
    vector<vector<int>> g = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}, h = {{2, 1, 1}, {0, 1, 1}, {1, 0, 1}};
    assert(orangesRotting(g) == 4 && orangesRotting(h) == -1);
    cout << "Rotting Oranges: all checks passed\n";
    return 0;
}
