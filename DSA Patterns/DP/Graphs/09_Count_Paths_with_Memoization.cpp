/*
 * Problem: Count all paths from source (0) to destination (n-1) in a DAG.
 * Use memoized DFS instead of topo sort approach.
 *
 * Input:
 * 4 4
 * 0 1
 * 0 2
 * 1 3
 * 2 3
 * Source=0, Dest=3
 *
 * Output: 2
 *
 * Intuition:
 * - memo[v] = number of paths from v to destination
 * - If v == dest: memo[v] = 1
 * - Otherwise: memo[v] = sum of memo[neighbor] for all neighbors of v
 * - Memoization avoids recomputing same subproblems
 * - ONLY works on DAGs — cycles cause infinite recursion!
 * - For graphs with cycles, you must detect and break them first
 *
 * Three states for visited array in cycle detection:
 * 0 = unvisited, 1 = in current DFS path, 2 = fully processed
 *
 * TC: O(V + E) with memoization
 * SC: O(V + E) memo + recursion stack
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
long long memo[MAXN];
int state[MAXN]; // 0=unvisited, 1=in stack, 2=done
int n, m, dest;

long long dfs(int v) {
    if (v == dest) return 1;
    if (state[v] == 2) return memo[v];  // already computed

    state[v] = 1;  // mark in current path
    memo[v] = 0;

    for (int u : adj[v]) {
        if (state[u] == 1) {
            // Back edge → cycle! Not a DAG
            // Handle based on problem requirements
            continue;
        }
        memo[v] += dfs(u);
    }

    state[v] = 2;  // fully processed
    return memo[v];
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
    }
    cin >> dest;
    cout << dfs(0) << "\n";
}
