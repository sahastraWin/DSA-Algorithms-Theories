/*
 * Diameter of Tree via DP
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int diameter = 0;
vector<vector<int>> adj;

int dfs(int node, int parent) {
    int maxDepth1 = 0, maxDepth2 = 0;  // top 2 depths among children
    for (int child : adj[node]) {
        if (child == parent) continue;
        int d = dfs(child, node);
        if (d > maxDepth1) { maxDepth2 = maxDepth1;
maxDepth1 = d; }
        else if (d > maxDepth2) { maxDepth2 = d; }
    }
    diameter = max(diameter, maxDepth1 + maxDepth2);
    return maxDepth1 + 1;
}

int main() {
    adj = {{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    dfs(0, -1);
    assert(diameter == 3);
    cout << "Diameter of Tree via DP: all checks passed\n";
    return 0;
}
