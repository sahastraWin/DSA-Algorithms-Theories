/*
 * Multi-Source BFS
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// 01 Matrix — distance of each cell from nearest 0
vector<vector<int>> zeroOneMatrix(vector<vector<int>>& mat) {
    int rows = mat.size(), cols = mat[0].size();
    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
    queue<pair<int,int>> q;

    // Multi-source: enqueue ALL zeros with distance 0
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (mat[r][c] == 0) {
                dist[r][c] = 0;
                q.push({r, c});
            }

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                && dist[nr][nc] > dist[r][c] + 1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }

    return dist;
}

int main() {
    vector<vector<int>> m = {{0, 0, 0}, {0, 1, 0}, {1, 1, 1}};
    assert((zeroOneMatrix(m) == vector<vector<int>>{{0, 0, 0}, {0, 1, 0}, {1, 2, 1}}));
    cout << "Multi-Source BFS: all checks passed\n";
    return 0;
}
