/*
=============================================================================
  KOSARAJU'S ALGORITHM — Strongly Connected Components (SCCs)
=============================================================================
  Category      : Connectivity & Cycles
  Function      : Find all Strongly Connected Components in a directed graph.
  Algorithm Type: Double DFS

  INTUITION:
  An SCC is a maximal set of vertices where every vertex is reachable
  from every other vertex.

  KEY INSIGHT: If we reverse all edges of the graph, the SCCs remain the same,
  but the connections BETWEEN SCCs are reversed.
  So: first find which SCC to process last (via finish-time DFS),
  then process in reverse on the transposed graph.

  ALGORITHM (Two-pass DFS):
    Pass 1: Run DFS on ORIGINAL graph. Push nodes to stack in finish order.
    Pass 2: Transpose the graph (reverse all edges).
            Pop from stack, run DFS on TRANSPOSED graph.
            Each DFS tree in pass 2 = one SCC.

  WHY IT WORKS:
    The node that finishes LAST in pass 1 is in the "root" SCC.
    On the transposed graph, DFS from that root can only reach its own SCC
    (edges to other SCCs are now reversed = they lead INTO this SCC only).

  0-BASED node indexing.
  TC: O(V + E)
  SC: O(V + E) for transposed graph
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Graph {
    int n;
    vector<vector<int>> adj;
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v) { adj[u].push_back(v); }

    Graph transpose() const {
        Graph t(n);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) t.adj[v].push_back(u);
        return t;
    }
};

// Pass 1: DFS that pushes nodes by finish time
void dfs1(Graph& g, int u, vector<bool>& visited, stack<int>& order) {
    visited[u] = true;
    for (int v : g.adj[u])
        if (!visited[v]) dfs1(g, v, visited, order);
    order.push(u); // push AFTER all descendants finish
}

// Pass 2: DFS that collects one SCC
void dfs2(Graph& g, int u, vector<bool>& visited, vector<int>& scc) {
    visited[u] = true;
    scc.push_back(u);
    for (int v : g.adj[u])
        if (!visited[v]) dfs2(g, v, visited, scc);
}

// Kosaraju's — returns list of SCCs
vector<vector<int>> kosaraju(Graph& g) {
    // Pass 1: finish-order DFS on original graph
    vector<bool> visited(g.n, false);
    stack<int>   order;
    for (int i = 0; i < g.n; i++)
        if (!visited[i]) dfs1(g, i, visited, order);

    // Pass 2: DFS on transposed graph in reverse finish order
    Graph gt = g.transpose();
    fill(visited.begin(), visited.end(), false);
    vector<vector<int>> sccs;

    while (!order.empty()) {
        int u = order.top(); order.pop();
        if (!visited[u]) {
            sccs.push_back({});
            dfs2(gt, u, visited, sccs.back());
        }
    }
    return sccs;
}

// Condensation graph: DAG of SCCs
struct Condensation {
    int numSCC;
    vector<int>         sccId;   // sccId[v] = which SCC node v belongs to
    vector<vector<int>> dag;     // condensed DAG
};

Condensation condenseGraph(Graph& g) {
    auto sccs = kosaraju(g);
    int k = sccs.size();
    vector<int> sccId(g.n);
    for (int i = 0; i < k; i++)
        for (int v : sccs[i]) sccId[v] = i;

    // Build condensation DAG (no self-loops, no duplicate edges)
    set<pair<int,int>> edgeSet;
    vector<vector<int>> dag(k);
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u])
            if (sccId[u] != sccId[v] && !edgeSet.count({sccId[u], sccId[v]})) {
                dag[sccId[u]].push_back(sccId[v]);
                edgeSet.insert({sccId[u], sccId[v]});
            }

    return {k, sccId, dag};
}

int main() {
    cout << "===== Kosaraju's Algorithm (0-based) =====\n";
    Graph g(8);
    // SCCs: {0,1,2}, {3}, {4,5,6}, {7}
    g.addEdge(0,1); g.addEdge(1,2); g.addEdge(2,0); // SCC 1
    g.addEdge(1,3); g.addEdge(3,4);                  // bridge edges
    g.addEdge(4,5); g.addEdge(5,6); g.addEdge(6,4); // SCC 2
    g.addEdge(3,7); g.addEdge(7,3);                  // SCC 3 (3 is alone, 7↔3? no: 3→7, 7→3 = SCC)
    // fix: 3 and 7 form their own SCC

    auto sccs = kosaraju(g);
    cout << "Found " << sccs.size() << " SCCs:\n";
    for (int i = 0; i < (int)sccs.size(); i++) {
        cout << "  SCC " << i << ": {";
        for (int j = 0; j < (int)sccs[i].size(); j++) {
            if (j) cout << ",";
            cout << sccs[i][j];
        }
        cout << "}\n";
    }

    cout << "\n===== Classic Example (CLRS) =====\n";
    Graph clrs(8);
    clrs.addEdge(0,1);
    clrs.addEdge(1,2); clrs.addEdge(1,4); clrs.addEdge(1,5);
    clrs.addEdge(2,3); clrs.addEdge(2,6);
    clrs.addEdge(3,2); clrs.addEdge(3,7);
    clrs.addEdge(4,0); clrs.addEdge(4,5);
    clrs.addEdge(5,6);
    clrs.addEdge(6,5); clrs.addEdge(6,7);
    clrs.addEdge(7,7);

    auto clrsSccs = kosaraju(clrs);
    cout << "SCCs:\n";
    for (auto& scc : clrsSccs) {
        sort(scc.begin(), scc.end());
        cout << "  {"; for (int i=0;i<(int)scc.size();i++){if(i)cout<<",";cout<<scc[i];}cout<<"}\n";
    }

    cout << "\n===== Condensation DAG =====\n";
    Graph g2(5);
    g2.addEdge(0,1); g2.addEdge(1,0); // SCC {0,1}
    g2.addEdge(1,2); g2.addEdge(2,3); g2.addEdge(3,2); // SCC {2,3}
    g2.addEdge(3,4); // node 4 alone
    auto cond = condenseGraph(g2);
    cout << "Condensed to " << cond.numSCC << " SCC nodes\n";
    cout << "SCC IDs: "; for (int i=0;i<5;i++) cout<<"node"<<i<<"→SCC"<<cond.sccId[i]<<" "; cout<<"\n";
    cout << "DAG edges:\n";
    for (int u=0;u<cond.numSCC;u++)
        for (int v:cond.dag[u]) cout<<"  SCC"<<u<<"→SCC"<<v<<"\n";

    cout << "\n===== Single-Node Graph =====\n";
    Graph single(1);
    auto ss = kosaraju(single);
    cout << "Single node SCCs: " << ss.size() << " (expect 1)\n";

    return 0;
}
