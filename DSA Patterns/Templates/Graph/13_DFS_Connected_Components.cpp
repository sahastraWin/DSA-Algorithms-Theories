/*
===========================================================
PROBLEM:
Given an undirected graph with n nodes (0-indexed), find:
  1. Total number of connected components.
  2. Which component each node belongs to.
  3. The size of each component.
  4. The largest and smallest component.

Example:
  n=8, edges = {0-1, 1-2, 3-4, 5-6, 6-7}
  Components: {0,1,2}, {3,4}, {5,6,7}, {isolated: none}
  Count = 3

===========================================================
INTUITION (How to think):
- A connected component is a maximal set of nodes where
  every pair of nodes has a path between them.
- Loop through all nodes. When you find an unvisited node,
  it means you've found a new component.
- Launch DFS/BFS from that node to mark ALL nodes in this
  component with the same component ID.
- Count how many times you launch a fresh DFS/BFS = number
  of components.
- This is the "flood fill" idea applied to graphs.
- Also solvable with Union-Find (see DSU template).

===========================================================
TIME  COMPLEXITY: O(V + E) — each node and edge visited once
SPACE COMPLEXITY: O(V + E) — adjacency list + component labels
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// DFS to label all nodes in one component
void dfsComponent(int node, int compId, vector<vector<int>>& adj,
                  vector<int>& compLabel, vector<bool>& visited) {
    visited[node] = true;
    compLabel[node] = compId;

    for (int i = 0; i < (int)adj[node].size(); i++) {
        int nb = adj[node][i];
        if (!visited[nb]) {
            dfsComponent(nb, compId, adj, compLabel, visited);
        }
    }
}

// BFS version
void bfsComponent(int start, int compId, vector<vector<int>>& adj,
                  vector<int>& compLabel, vector<bool>& visited) {
    queue<int> q;
    visited[start] = true;
    compLabel[start] = compId;
    q.push(start);

    while (!q.empty()) {
        int node = q.front(); q.pop();
        for (int i = 0; i < (int)adj[node].size(); i++) {
            int nb = adj[node][i];
            if (!visited[nb]) {
                visited[nb] = true;
                compLabel[nb] = compId;
                q.push(nb);
            }
        }
    }
}

struct ComponentInfo {
    int numComponents;
    vector<int> label;       // label[node] = which component
    vector<int> compSize;    // compSize[compId] = size
    vector<vector<int>> members; // members[compId] = list of nodes
};

ComponentInfo findComponents(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    vector<int> label(n, -1);
    int numComp = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfsComponent(i, numComp, adj, label, visited);
            numComp++;
        }
    }

    vector<int> compSize(numComp, 0);
    vector<vector<int>> members(numComp);
    for (int i = 0; i < n; i++) {
        compSize[label[i]]++;
        members[label[i]].push_back(i);
    }

    return {numComp, label, compSize, members};
}

// ========== SPECIAL: COUNT COMPONENTS IN GRID ==========
// Cells with value 1 are land; find number of connected land components
int countGridComponents(vector<vector<int>>& grid) {
    int R = grid.size(), C = grid[0].size();
    vector<vector<bool>> vis(R, vector<bool>(C, false));
    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};
    int count = 0;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!vis[i][j] && grid[i][j] == 1) {
                count++;
                // BFS flood fill
                queue<pair<int,int>> q;
                vis[i][j] = true;
                q.push({i,j});
                while (!q.empty()) {
                    auto [r, c] = q.front(); q.pop();
                    for (int d = 0; d < 4; d++) {
                        int nr = r+dr[d], nc = c+dc[d];
                        if (nr>=0 && nr<R && nc>=0 && nc<C && !vis[nr][nc] && grid[nr][nc]==1) {
                            vis[nr][nc] = true;
                            q.push({nr,nc});
                        }
                    }
                }
            }
        }
    }
    return count;
}

int main() {
    int n = 8;
    vector<vector<int>> adj(n);
    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v); adj[v].push_back(u);
    };
    addEdge(0,1); addEdge(1,2);   // component 0
    addEdge(3,4);                  // component 1
    addEdge(5,6); addEdge(6,7);   // component 2
    // node 7 is already in comp2; nothing for isolated testing here

    auto info = findComponents(n, adj);

    cout << "Number of components: " << info.numComponents << "\n";
    for (int i = 0; i < info.numComponents; i++) {
        cout << "Component " << i << " (size=" << info.compSize[i] << "): ";
        for (int node : info.members[i]) cout << node << " ";
        cout << "\n";
    }

    // Find largest component
    int maxComp = max_element(info.compSize.begin(), info.compSize.end()) - info.compSize.begin();
    cout << "Largest component: " << maxComp << " with size " << info.compSize[maxComp] << "\n";

    // Grid components
    vector<vector<int>> grid = {
        {1,1,0,0},
        {1,0,0,1},
        {0,0,1,1},
        {0,1,0,0}
    };
    cout << "Grid land components: " << countGridComponents(grid) << "\n";

    return 0;
}
