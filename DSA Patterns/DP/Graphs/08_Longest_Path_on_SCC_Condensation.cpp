/*
 * Problem: Given a directed graph, find the longest path
 * considering that nodes in the same SCC can all be visited together.
 * (Condensation DAG + DP)
 *
 * Core Idea:
 * - Find all Strongly Connected Components (SCCs) using Kosaraju's
 * - Each SCC collapses into a single super-node in the DAG
 * - Run longest path DP on this condensation DAG
 *
 * Intuition for Kosaraju's SCC:
 * - DFS on original graph, record finish times (like topo sort)
 * - DFS on REVERSED graph in decreasing finish time order
 * - Each DFS tree in step 2 = one SCC
 * - Why? Reversing flips all edges — nodes reachable in both
 *   directions = strongly connected
 *
 * dp[scc_id] = longest path in condensation DAG ending at this SCC
 *
 * TC: O(V + E) for SCC + O(V + E) for DAG DP = O(V + E)
 * SC: O(V + E)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN], radj[MAXN];
int scc_id[MAXN], scc_size[MAXN];
bool visited[MAXN];
vector<int> order;
int n, m, num_scc;

void dfs1(int v) {
    visited[v] = true;
    for (int u : adj[v])
        if (!visited[u]) dfs1(u);
    order.push_back(v);  // push in finish order
}

void dfs2(int v, int id) {
    scc_id[v] = id;
    scc_size[id]++;
    for (int u : radj[v])
        if (scc_id[u] == -1) dfs2(u, id);
}

void kosaraju() {
    fill(visited, visited + n, false);
    for (int i = 0; i < n; i++)
        if (!visited[i]) dfs1(i);

    fill(scc_id, scc_id + n, -1);
    num_scc = 0;
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        if (scc_id[v] == -1) {
            dfs2(v, num_scc);
            num_scc++;
        }
    }
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        radj[v].push_back(u);  // reverse edge
    }

    kosaraju();

    // Build condensation DAG and find longest path
    vector<int> indeg(num_scc, 0);
    set<pair<int,int>> dag_edges;
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            if (scc_id[u] != scc_id[v]) {
                auto e = make_pair(scc_id[u], scc_id[v]);
                if (!dag_edges.count(e)) {
                    dag_edges.insert(e);
                    indeg[scc_id[v]]++;
                }
            }
        }
    }

    // Longest path DP on condensation DAG
    vector<vector<int>> dag(num_scc);
    for (auto& [u, v] : dag_edges) dag[u].push_back(v);

    vector<int> dp(num_scc, 0);
    queue<int> q;
    for (int i = 0; i < num_scc; i++)
        if (indeg[i] == 0) { dp[i] = scc_size[i]; q.push(i); }

    int ans = 0;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        ans = max(ans, dp[node]);
        for (int next : dag[node]) {
            dp[next] = max(dp[next], dp[node] + scc_size[next]);
            if (--indeg[next] == 0) q.push(next);
        }
    }
    cout << "Longest path (nodes): " << ans << "\n";
}
