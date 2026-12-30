/*
 * Problem: Find the size of subtree rooted at each node
 *
 * Given a tree with N nodes rooted at node 0,
 * find size[v] = number of nodes in subtree of v (including v itself)
 *
 * Input:
 * 5
 * 0 1
 * 0 2
 * 1 3
 * 1 4
 *
 * Output: size[0]=5, size[1]=3, size[2]=1, size[3]=1, size[4]=1
 *
 * Intuition:
 * - dp[node] = size of subtree rooted at node
 * - Base case (leaf): dp[leaf] = 1 (just itself)
 * - Transition: dp[node] = 1 + sum(dp[child]) for all children
 * - Think bottom-up: leaves are computed first, then their parents
 * - When DFS returns from child, that subtree is fully explored
 *   so dp[child] is ready to be used by parent
 *
 * TC: O(N) - each node visited once
 * SC: O(N) - dp array + recursion stack
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int sz[MAXN];
int n;

void dfs(int node, int par) {
    sz[node] = 1;  // count self

    for (int child : adj[node]) {
        if (child == par) continue;
        dfs(child, node);
        sz[node] += sz[child];  // add subtree size of child
    }
}

int main() {
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(0, -1);
    for (int i = 0; i < n; i++) cout << "size[" << i << "] = " << sz[i] << "\n";
}
