#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// BIPARTITE CHECK — BFS 2-coloring
// color[node] = 0 or 1 (which group)
// color[node] = -1 means unvisited
// ─────────────────────────────────────────────

bool isBipartiteBFS(vector<vector<int>>& adj, int n) {
    vector<int> color(n, -1);

    for (int start = 0; start < n; start++) {
        if (color[start] != -1) continue;  // already processed

        // BFS for this component
        queue<int> q;
        color[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            for (int neighbor : adj[node]) {
                if (color[neighbor] == -1) {
                    color[neighbor] = 1 - color[node];  // flip color
                    q.push(neighbor);
                } else if (color[neighbor] == color[node]) {
                    return false;  // same color adjacent → not bipartite
                }
            }
        }
    }
    return true;
}

// ─────────────────────────────────────────────
// BIPARTITE CHECK — DFS
// ─────────────────────────────────────────────

bool dfsBipartite(
    vector<vector<int>>& adj,
    vector<int>& color,
    int node, int c
) {
    color[node] = c;

    for (int neighbor : adj[node]) {
        if (color[neighbor] == -1) {
            if (!dfsBipartite(adj, color, neighbor, 1 - c))
                return false;
        } else if (color[neighbor] == c) {
            return false;  // conflict
        }
    }
    return true;
}

bool isBipartiteDFS(vector<vector<int>>& adj, int n) {
    vector<int> color(n, -1);
    for (int i = 0; i < n; i++) {
        if (color[i] == -1) {
            if (!dfsBipartite(adj, color, i, 0))
                return false;
        }
    }
    return true;
}

// ─────────────────────────────────────────────
// GET BIPARTITE GROUPS
// Returns {groupA, groupB} if bipartite, else {{},{}}
// ─────────────────────────────────────────────

pair<vector<int>, vector<int>> getBipartiteGroups(
    vector<vector<int>>& adj, int n
) {
    vector<int> color(n, -1);
    bool bipartite = true;

    for (int start = 0; start < n && bipartite; start++) {
        if (color[start] != -1) continue;

        queue<int> q;
        color[start] = 0;
        q.push(start);

        while (!q.empty() && bipartite) {
            int node = q.front();
            q.pop();

            for (int neighbor : adj[node]) {
                if (color[neighbor] == -1) {
                    color[neighbor] = 1 - color[node];
                    q.push(neighbor);
                } else if (color[neighbor] == color[node]) {
                    bipartite = false;
                }
            }
        }
    }

    if (!bipartite) return {{}, {}};

    vector<int> groupA, groupB;
    for (int i = 0; i < n; i++) {
        if (color[i] == 0) groupA.push_back(i);
        else groupB.push_back(i);
    }
    return {groupA, groupB};
}

// ─────────────────────────────────────────────
// APPLICATION: Possible Bipartition
// n people, dislikes[i] = list of people i dislikes
// Can we split into 2 groups with no two who dislike each other in same group?
// This is exactly bipartite check on the "dislike graph"
// ─────────────────────────────────────────────

bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
    vector<vector<int>> adj(n);
    for (auto& pair : dislikes) {
        int u = pair[0] - 1, v = pair[1] - 1;  // 0-indexed
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return isBipartiteBFS(adj, n);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);  // undirected
    }

    if (isBipartiteBFS(adj, n)) {
        cout << "Graph is bipartite\n";
        auto [groupA, groupB] = getBipartiteGroups(adj, n);
        cout << "Group A: ";
        for (int x : groupA) cout << x << " ";
        cout << "\nGroup B: ";
        for (int x : groupB) cout << x << " ";
        cout << "\n";
    } else {
        cout << "Graph is NOT bipartite\n";
    }

    return 0;
}

/*
TIME COMPLEXITY:
  BFS bipartite check: O(V + E)
  DFS bipartite check: O(V + E)
  Both handle disconnected graphs via outer loop

SPACE COMPLEXITY:
  color[] array: O(V)
  BFS queue / DFS recursion stack: O(V)
  Total: O(V + E) for adjacency list
*/
