/*
===========================================================
PROBLEM:
Given an undirected graph with n nodes (0-indexed), determine
if it is bipartite (2-colorable).
A graph is bipartite if we can split its nodes into two sets
such that every edge goes between the sets (no edge within a set).

Example:
  Input:  n=4, edges = {0-1, 1-2, 2-3, 3-0}
  Output: Bipartite (color: 0→0, 1→1, 2→0, 3→1)

  Input:  n=3, edges = {0-1, 1-2, 2-0}  (triangle)
  Output: NOT Bipartite

===========================================================
INTUITION (How to think):
- Try to 2-color the graph: assign color 0 to source.
- For every neighbor, assign the OPPOSITE color.
- If a neighbor already has the SAME color as current node
  → conflict → NOT bipartite.
- BFS/DFS both work. BFS is cleaner for bipartite check.
- Do this for each unvisited node (handle disconnected graph).
- Bipartite ↔ graph has no odd-length cycle.

===========================================================
TIME  COMPLEXITY: O(V + E) — BFS visits each node and edge once
SPACE COMPLEXITY: O(V + E) — adjacency list + color array
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> buildGraph(int n, vector<pair<int,int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }
    return adj;
}

// BFS-based bipartite check
// color[i] = 0 or 1; -1 means unvisited
bool isBipartiteBFS(int n, vector<vector<int>>& adj, vector<int>& color) {
    color.assign(n, -1);

    for (int start = 0; start < n; start++) {
        if (color[start] != -1) continue; // already colored

        // BFS from this component
        queue<int> q;
        color[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            for (int i = 0; i < (int)adj[node].size(); i++) {
                int nb = adj[node][i];
                if (color[nb] == -1) {
                    color[nb] = 1 - color[node]; // opposite color
                    q.push(nb);
                } else if (color[nb] == color[node]) {
                    return false; // conflict → not bipartite
                }
            }
        }
    }
    return true;
}

// DFS-based bipartite check
bool dfsColor(int node, int c, vector<vector<int>>& adj, vector<int>& color) {
    color[node] = c;
    for (int i = 0; i < (int)adj[node].size(); i++) {
        int nb = adj[node][i];
        if (color[nb] == -1) {
            if (!dfsColor(nb, 1 - c, adj, color)) return false;
        } else if (color[nb] == color[node]) {
            return false;
        }
    }
    return true;
}

bool isBipartiteDFS(int n, vector<vector<int>>& adj, vector<int>& color) {
    color.assign(n, -1);
    for (int i = 0; i < n; i++) {
        if (color[i] == -1) {
            if (!dfsColor(i, 0, adj, color)) return false;
        }
    }
    return true;
}

int main() {
    // Test 1: Even cycle (bipartite)
    {
        int n = 4;
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,3},{3,0}};
        auto adj = buildGraph(n, edges);
        vector<int> color;
        bool res = isBipartiteBFS(n, adj, color);
        cout << "Test1 (even cycle): " << (res ? "Bipartite" : "NOT Bipartite") << "\n";
        if (res) {
            cout << "Coloring: ";
            for (int i = 0; i < n; i++) cout << i << "→" << color[i] << "  ";
            cout << "\n";
        }
    }

    // Test 2: Odd cycle / triangle (not bipartite)
    {
        int n = 3;
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,0}};
        auto adj = buildGraph(n, edges);
        vector<int> color;
        bool res = isBipartiteBFS(n, adj, color);
        cout << "Test2 (triangle): " << (res ? "Bipartite" : "NOT Bipartite") << "\n";
    }

    // Test 3: DFS method
    {
        int n = 6;
        vector<pair<int,int>> edges = {{0,1},{0,3},{1,2},{2,3},{2,4},{4,5}};
        auto adj = buildGraph(n, edges);
        vector<int> color;
        bool res = isBipartiteDFS(n, adj, color);
        cout << "Test3 (DFS): " << (res ? "Bipartite" : "NOT Bipartite") << "\n";
        if (res) {
            cout << "Set A: "; for (int i=0;i<n;i++) if(color[i]==0) cout<<i<<" ";
            cout << "\nSet B: "; for (int i=0;i<n;i++) if(color[i]==1) cout<<i<<" ";
            cout << "\n";
        }
    }

    return 0;
}
