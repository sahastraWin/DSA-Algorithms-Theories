/*
===========================================================
PROBLEM A — Cycle Detection:
  Undirected: detect if any cycle exists using DFS parent tracking.
  Directed:   detect if any cycle exists using DFS color states.

PROBLEM B — Strongly Connected Components (SCC) using Kosaraju's:
  Given a directed graph, find all SCCs.
  An SCC is a maximal set of nodes where every node is reachable
  from every other node.

Example SCC:
  n=5, edges: 0→1, 1→2, 2→0, 1→3, 3→4
  SCCs: {0,1,2}, {3}, {4}

===========================================================
INTUITION (How to think):

CYCLE DETECTION — UNDIRECTED:
- During DFS, track the parent of each node.
- If we find a visited neighbor that is NOT our parent →
  back edge → cycle exists.

CYCLE DETECTION — DIRECTED:
- Use 3 states: WHITE(0)=unvisited, GRAY(1)=in current DFS path,
  BLACK(2)=fully processed.
- If we see a GRAY node during DFS → back edge → cycle.
- GRAY means "currently on our recursion stack."

SCC (KOSARAJU'S ALGORITHM):
Step 1: Run DFS on original graph; push nodes to stack in
        finish-time order (like topological sort).
Step 2: Transpose the graph (reverse all edges).
Step 3: Pop nodes from stack; run DFS on transposed graph.
        Each DFS tree = one SCC.
- Key insight: the node that finishes last in original DFS
  is in the "source" SCC. In the transposed graph, it can
  only reach its own SCC (all outgoing edges are reversed).

===========================================================
TIME  COMPLEXITY: O(V + E) for all three algorithms
SPACE COMPLEXITY: O(V + E) — adjacency lists + visited + stack
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== CYCLE DETECTION — UNDIRECTED ==========
bool dfsCycleUndirected(int node, int parent, vector<vector<int>>& adj, vector<bool>& vis) {
    vis[node] = true;
    for (int i = 0; i < (int)adj[node].size(); i++) {
        int nb = adj[node][i];
        if (!vis[nb]) {
            if (dfsCycleUndirected(nb, node, adj, vis)) return true;
        } else if (nb != parent) {
            return true; // visited and not parent → back edge → cycle
        }
    }
    return false;
}

bool hasCycleUndirected(int n, vector<vector<int>>& adj) {
    vector<bool> vis(n, false);
    for (int i = 0; i < n; i++)
        if (!vis[i] && dfsCycleUndirected(i, -1, adj, vis))
            return true;
    return false;
}

// ========== CYCLE DETECTION — DIRECTED ==========
// 0=unvisited, 1=in-stack(gray), 2=done(black)
bool dfsCycleDirected(int node, vector<vector<int>>& adj, vector<int>& color) {
    color[node] = 1; // gray
    for (int i = 0; i < (int)adj[node].size(); i++) {
        int nb = adj[node][i];
        if (color[nb] == 1) return true;       // back edge
        if (color[nb] == 0 && dfsCycleDirected(nb, adj, color)) return true;
    }
    color[node] = 2; // black (done)
    return false;
}

bool hasCycleDirected(int n, vector<vector<int>>& adj) {
    vector<int> color(n, 0);
    for (int i = 0; i < n; i++)
        if (color[i] == 0 && dfsCycleDirected(i, adj, color))
            return true;
    return false;
}

// ========== STRONGLY CONNECTED COMPONENTS (KOSARAJU) ==========
void dfsOrder(int node, vector<vector<int>>& adj, vector<bool>& vis, stack<int>& order) {
    vis[node] = true;
    for (int i = 0; i < (int)adj[node].size(); i++)
        if (!vis[adj[node][i]])
            dfsOrder(adj[node][i], adj, vis, order);
    order.push(node); // push after all descendants processed
}

void dfsCollect(int node, vector<vector<int>>& radj, vector<bool>& vis, vector<int>& comp) {
    vis[node] = true;
    comp.push_back(node);
    for (int i = 0; i < (int)radj[node].size(); i++)
        if (!vis[radj[node][i]])
            dfsCollect(radj[node][i], radj, vis, comp);
}

vector<vector<int>> kosarajuSCC(int n, vector<vector<int>>& adj) {
    // Step 1: DFS on original graph, collect finish order
    vector<bool> vis(n, false);
    stack<int> order;
    for (int i = 0; i < n; i++)
        if (!vis[i])
            dfsOrder(i, adj, vis, order);

    // Step 2: Build transposed graph
    vector<vector<int>> radj(n);
    for (int u = 0; u < n; u++)
        for (int i = 0; i < (int)adj[u].size(); i++)
            radj[adj[u][i]].push_back(u);

    // Step 3: DFS on transposed graph in reverse finish order
    fill(vis.begin(), vis.end(), false);
    vector<vector<int>> sccs;
    while (!order.empty()) {
        int node = order.top();
        order.pop();
        if (!vis[node]) {
            vector<int> comp;
            dfsCollect(node, radj, vis, comp);
            sccs.push_back(comp);
        }
    }
    return sccs;
}

int main() {
    // Undirected cycle
    {
        int n = 5;
        vector<vector<int>> adj(n);
        auto addEdge = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
        addEdge(0,1); addEdge(1,2); addEdge(2,3); addEdge(3,4); addEdge(4,1);
        cout << "Undirected cycle: " << (hasCycleUndirected(n, adj) ? "YES" : "NO") << "\n";
    }

    // Directed cycle
    {
        int n = 4;
        vector<vector<int>> adj(n);
        adj[0].push_back(1); adj[1].push_back(2);
        adj[2].push_back(0); adj[3].push_back(1); // cycle: 0→1→2→0
        cout << "Directed cycle: " << (hasCycleDirected(n, adj) ? "YES" : "NO") << "\n";
    }

    // Kosaraju SCC
    {
        int n = 5;
        vector<vector<int>> adj(n);
        adj[0].push_back(1); adj[1].push_back(2); adj[2].push_back(0);
        adj[1].push_back(3); adj[3].push_back(4);
        auto sccs = kosarajuSCC(n, adj);
        cout << "SCCs (" << sccs.size() << " total):\n";
        for (int i = 0; i < (int)sccs.size(); i++) {
            cout << "  SCC" << i+1 << ": ";
            for (int x : sccs[i]) cout << x << " ";
            cout << "\n";
        }
    }

    return 0;
}
