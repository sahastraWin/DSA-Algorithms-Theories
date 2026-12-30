/*
===========================================================
PROBLEM:
Given an undirected graph with n nodes (0-indexed) and m edges,
color all nodes using minimum number of colors such that no two
adjacent nodes share the same color.

GREEDY GRAPH COLORING (not always minimum but efficient):
Find a valid coloring using at most Δ+1 colors (Δ = max degree).

CHROMATIC NUMBER CHECK:
Determine if the graph can be colored with exactly k colors.

===========================================================
INTUITION (How to think):

GREEDY COLORING:
- Process nodes in some order (e.g., 0 to n-1).
- For each node, find the smallest color NOT used by any neighbor.
- Assign that color.
- Result uses at most Δ+1 colors (Welsh-Powell: sort by degree
  descending first for better results).
- Note: greedy is not always optimal (doesn't always give
  chromatic number).

BACKTRACKING (exact k-coloring):
- Try to assign colors 0..k-1 to each node recursively.
- At each step, check if current color is safe (no neighbor has it).
- If all nodes colored → solution found.
- If no color works → backtrack.
- Prune: if current color fails for all k colors → backtrack.
- Exponential worst case but good with pruning for small n.

KEY INSIGHT:
- 1-colorable ↔ no edges (empty graph).
- 2-colorable ↔ bipartite.
- k-colorable for k≥3 → NP-complete in general.

===========================================================
TIME  COMPLEXITY:
  Greedy:       O(V + E) or O(V² + VE) depending on impl
  Backtracking: O(k^V) worst case (but pruning helps)
SPACE COMPLEXITY: O(V) — color array + neighbor set
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== GREEDY GRAPH COLORING ==========
// Returns color[i] for each node (0-indexed colors)
vector<int> greedyColor(int n, vector<vector<int>>& adj) {
    vector<int> color(n, -1);

    for (int u = 0; u < n; u++) {
        // Find colors used by neighbors
        set<int> usedColors;
        for (int i = 0; i < (int)adj[u].size(); i++) {
            if (color[adj[u][i]] != -1)
                usedColors.insert(color[adj[u][i]]);
        }

        // Assign smallest unused color
        int c = 0;
        while (usedColors.count(c)) c++;
        color[u] = c;
    }
    return color;
}

// ========== WELSH-POWELL: SORT BY DEGREE FIRST ==========
vector<int> welshPowellColor(int n, vector<vector<int>>& adj) {
    // Sort nodes by degree descending
    vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b) {
        return adj[a].size() > adj[b].size();
    });

    vector<int> color(n, -1);
    for (int i = 0; i < n; i++) {
        int u = order[i];
        set<int> usedColors;
        for (int j = 0; j < (int)adj[u].size(); j++) {
            if (color[adj[u][j]] != -1)
                usedColors.insert(color[adj[u][j]]);
        }
        int c = 0;
        while (usedColors.count(c)) c++;
        color[u] = c;
    }
    return color;
}

// ========== BACKTRACKING: CAN WE k-COLOR THE GRAPH? ==========
bool isSafe(int node, int c, vector<int>& color, vector<vector<int>>& adj) {
    for (int i = 0; i < (int)adj[node].size(); i++)
        if (color[adj[node][i]] == c) return false;
    return true;
}

bool coloringBT(int node, int k, int n, vector<int>& color, vector<vector<int>>& adj) {
    if (node == n) return true; // all nodes colored

    for (int c = 0; c < k; c++) {
        if (isSafe(node, c, color, adj)) {
            color[node] = c;
            if (coloringBT(node + 1, k, n, color, adj)) return true;
            color[node] = -1; // backtrack
        }
    }
    return false;
}

// Find chromatic number (minimum k)
int chromaticNumber(int n, vector<vector<int>>& adj) {
    for (int k = 1; k <= n; k++) {
        vector<int> color(n, -1);
        if (coloringBT(0, k, n, color, adj)) return k;
    }
    return n;
}

// Check if k-colorable and return coloring
vector<int> kColor(int n, int k, vector<vector<int>>& adj) {
    vector<int> color(n, -1);
    if (coloringBT(0, k, n, color, adj)) return color;
    return {}; // not k-colorable
}

int main() {
    int n = 5;
    vector<vector<int>> adj(n);
    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v); adj[v].push_back(u);
    };
    addEdge(0,1); addEdge(0,2); addEdge(1,2); addEdge(1,3); addEdge(2,4); addEdge(3,4);

    // Greedy coloring
    auto color = greedyColor(n, adj);
    int maxColor = *max_element(color.begin(), color.end()) + 1;
    cout << "Greedy coloring (" << maxColor << " colors): ";
    for (int i = 0; i < n; i++) cout << i << "→" << color[i] << "  ";
    cout << "\n";

    // Welsh-Powell
    color = welshPowellColor(n, adj);
    maxColor = *max_element(color.begin(), color.end()) + 1;
    cout << "Welsh-Powell (" << maxColor << " colors): ";
    for (int i = 0; i < n; i++) cout << i << "→" << color[i] << "  ";
    cout << "\n";

    // Chromatic number
    cout << "Chromatic number: " << chromaticNumber(n, adj) << "\n";

    // 3-coloring
    auto c3 = kColor(n, 3, adj);
    if (!c3.empty()) {
        cout << "3-coloring: ";
        for (int i = 0; i < n; i++) cout << i << "→" << c3[i] << "  ";
        cout << "\n";
    } else {
        cout << "Not 3-colorable\n";
    }

    return 0;
}
