#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// DSU — DISJOINT SET UNION
// ─────────────────────────────────────────────

struct DSU {
    vector<int> parent, rank_;
    int components;

    DSU(int n) {
        parent.resize(n);
        rank_.resize(n, 0);
        components = n;
        iota(parent.begin(), parent.end(), 0); // parent[i] = i
    }

    // Path compression (recursive)
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);  // compress path
        return parent[x];
    }

    // Union by rank — returns true if merge happened
    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;  // already same set

        // Attach smaller rank under larger rank
        if (rank_[rx] < rank_[ry]) swap(rx, ry);
        parent[ry] = rx;
        if (rank_[rx] == rank_[ry]) rank_[rx]++;

        components--;
        return true;
    }

    bool isSameSet(int x, int y) {
        return find(x) == find(y);
    }

    int getComponents() {
        return components;
    }
};

// ─────────────────────────────────────────────
// CONNECTED COMPONENTS USING BFS
// ─────────────────────────────────────────────
// componentId[node] = which component it belongs to

vector<int> graphCC[100005];
int componentId[100005];
bool visitedCC[100005];

int bfsComponents(int n) {
    fill(visitedCC, visitedCC + n, false);
    fill(componentId, componentId + n, -1);
    int compCount = 0;

    for (int start = 0; start < n; start++) {
        if (!visitedCC[start]) {
            // BFS for this component
            queue<int> q;
            q.push(start);
            visitedCC[start] = true;
            componentId[start] = compCount;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                for (int neighbor : graphCC[node]) {
                    if (!visitedCC[neighbor]) {
                        visitedCC[neighbor] = true;
                        componentId[neighbor] = compCount;
                        q.push(neighbor);
                    }
                }
            }
            compCount++;
        }
    }
    return compCount;
}

// ─────────────────────────────────────────────
// CLASSIC PROBLEM: Number of Islands (Grid BFS/DFS)
// grid[r][c] = '1' (land) or '0' (water)
// Count connected components of '1's
// ─────────────────────────────────────────────

int numIslands(vector<vector<char>>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    int islands = 0;

    // 4-directional movement
    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    auto inBounds = [&](int r, int c) {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    };

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == '1') {
                islands++;
                // BFS to mark entire island
                queue<pair<int,int>> q;
                q.push({r, c});
                grid[r][c] = '0';  // mark visited (in-place)

                while (!q.empty()) {
                    auto [row, col] = q.front();
                    q.pop();

                    for (int d = 0; d < 4; d++) {
                        int nr = row + dr[d];
                        int nc = col + dc[d];
                        if (inBounds(nr, nc) && grid[nr][nc] == '1') {
                            grid[nr][nc] = '0';
                            q.push({nr, nc});
                        }
                    }
                }
            }
        }
    }
    return islands;
}

// ─────────────────────────────────────────────
// DSU APPLICATION: Accounts Merge style
// Given edges (u,v) online, answer:
// 1. Are u,v connected?
// 2. How many components?
// ─────────────────────────────────────────────

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    DSU dsu(n);  // 0-indexed, n nodes

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        dsu.unite(u, v);
    }

    cout << "Components: " << dsu.getComponents() << "\n";

    int q;
    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << (dsu.isSameSet(u, v) ? "YES" : "NO") << "\n";
    }

    return 0;
}

/*
TIME COMPLEXITY:
  DSU find (with path compression): O(α(n)) ≈ O(1) amortized
  DSU union (with rank): O(α(n)) ≈ O(1) amortized
  m operations total: O(m · α(n)) ≈ O(m)

  BFS Connected Components: O(V + E)
  Number of Islands: O(rows × cols)

SPACE COMPLEXITY:
  DSU parent + rank arrays: O(n)
  BFS queue: O(V) worst case
  Grid (in-place marking): O(1) extra
*/
