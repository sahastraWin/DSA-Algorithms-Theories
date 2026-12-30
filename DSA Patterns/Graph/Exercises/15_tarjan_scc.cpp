/*
=============================================================================
  TARJAN'S ALGORITHM — Strongly Connected Components (Single DFS)
=============================================================================
  Category      : Connectivity & Cycles
  Function      : Find all SCCs in one DFS pass using low-link values.
  Algorithm Type: Single DFS

  INTUITION:
  Maintain a STACK of nodes in the current DFS path. Each node gets:
    disc[u]  — discovery time (when DFS first visits u)
    low[u]   — lowest disc reachable from subtree rooted at u via back/cross edges

  A node u is the ROOT of an SCC if low[u] == disc[u]
  (no ancestor reachable from u's subtree → u is SCC boundary).
  When u is an SCC root: pop everything from stack up to and including u.

  STACK INVARIANT: A node is on the stack if it's in the current DFS path
  AND has not yet been assigned to an SCC.

  KEY DIFFERENCE from Kosaraju:
    Single DFS pass (Tarjan) vs two passes (Kosaraju).
    Tarjan produces SCCs in reverse topological order.

  ALSO USED FOR:
    - Bridges (low[v] > disc[u])
    - Articulation points (low[v] >= disc[u] for root with 2+ children)

  0-BASED node indexing.
  TC: O(V + E)
  SC: O(V)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Graph {
    int n;
    vector<vector<int>> adj;
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v) { adj[u].push_back(v); }
    void addUndirected(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }
};

struct TarjanSCC {
    int n, timer = 0, sccCount = 0;
    vector<int>  disc, low, sccId;
    vector<bool> onStack;
    stack<int>   st;
    vector<vector<int>> sccs;
    Graph& g;

    TarjanSCC(Graph& g) : g(g), n(g.n),
        disc(g.n, -1), low(g.n, 0),
        sccId(g.n, -1), onStack(g.n, false) {}

    void dfs(int u) {
        disc[u] = low[u] = timer++;
        st.push(u);
        onStack[u] = true;

        for (int v : g.adj[u]) {
            if (disc[v] == -1) {           // tree edge
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (onStack[v]) {       // back edge (v still on stack)
                low[u] = min(low[u], disc[v]);
            }
            // cross edges (onStack[v]==false, disc[v]!=-1) are ignored
        }

        // u is root of an SCC if low[u] == disc[u]
        if (low[u] == disc[u]) {
            sccs.push_back({});
            while (true) {
                int v = st.top(); st.pop();
                onStack[v] = false;
                sccId[v]   = sccCount;
                sccs.back().push_back(v);
                if (v == u) break;
            }
            sccCount++;
        }
    }

    void run() {
        for (int i = 0; i < n; i++)
            if (disc[i] == -1) dfs(i);
    }
};

// Find bridges using Tarjan's low-link values
vector<pair<int,int>> findBridges(Graph& g) {
    vector<int> disc(g.n, -1), low(g.n, 0);
    vector<pair<int,int>> bridges;
    int timer = 0;

    function<void(int,int)> dfs = [&](int u, int parent) {
        disc[u] = low[u] = timer++;
        for (int v : g.adj[u]) {
            if (disc[v] == -1) {
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > disc[u])        // no back edge from v's subtree to u or above
                    bridges.push_back({u, v});
            } else if (v != parent) {
                low[u] = min(low[u], disc[v]);
            }
        }
    };
    for (int i = 0; i < g.n; i++) if (disc[i] == -1) dfs(i, -1);
    return bridges;
}

// Find articulation points using Tarjan's
vector<int> findArticulationPoints(Graph& g) {
    vector<int>  disc(g.n, -1), low(g.n, 0);
    vector<bool> isAP(g.n, false);
    int timer = 0;

    function<void(int,int)> dfs = [&](int u, int parent) {
        disc[u] = low[u] = timer++;
        int children = 0;
        for (int v : g.adj[u]) {
            if (disc[v] == -1) {
                children++;
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (parent == -1 && children > 1) isAP[u] = true;
                if (parent != -1 && low[v] >= disc[u]) isAP[u] = true;
            } else if (v != parent) {
                low[u] = min(low[u], disc[v]);
            }
        }
    };
    for (int i = 0; i < g.n; i++) if (disc[i] == -1) dfs(i, -1);

    vector<int> aps;
    for (int i = 0; i < g.n; i++) if (isAP[i]) aps.push_back(i);
    return aps;
}

int main() {
    cout << "===== Tarjan's SCC Algorithm (0-based) =====\n";
    Graph g(8);
    g.addEdge(0,1); g.addEdge(1,2); g.addEdge(2,0); // {0,1,2}
    g.addEdge(1,3); g.addEdge(3,4);
    g.addEdge(4,5); g.addEdge(5,6); g.addEdge(6,4); // {4,5,6}
    g.addEdge(3,7); g.addEdge(7,3);                  // {3,7}

    TarjanSCC t(g);
    t.run();
    cout << "Found " << t.sccCount << " SCCs:\n";
    for (int i = 0; i < t.sccCount; i++) {
        cout << "  SCC " << i << ": {";
        auto scc = t.sccs[i];
        sort(scc.begin(), scc.end());
        for (int j = 0; j < (int)scc.size(); j++) { if(j) cout<<","; cout<<scc[j]; }
        cout << "}\n";
    }
    cout << "SCC IDs per node: ";
    for (int i = 0; i < 8; i++) cout << "node" << i << "→" << t.sccId[i] << " ";
    cout << "\n";

    cout << "\n===== Bridges (Cut Edges) =====\n";
    Graph bg(6);
    bg.addUndirected(0,1); bg.addUndirected(1,2); bg.addUndirected(2,0);
    bg.addUndirected(1,3); bg.addUndirected(3,4); bg.addUndirected(4,5); bg.addUndirected(5,3);
    auto bridges = findBridges(bg);
    cout << "Bridges: ";
    for (auto& [u,v] : bridges) cout << u << "-" << v << " ";
    cout << "(expect 1-3)\n";

    cout << "\n===== Articulation Points =====\n";
    Graph ag(7);
    ag.addUndirected(0,1); ag.addUndirected(1,2); ag.addUndirected(2,3);
    ag.addUndirected(3,4); ag.addUndirected(1,5); ag.addUndirected(5,6);
    auto aps = findArticulationPoints(ag);
    cout << "Articulation points: ";
    for (int x : aps) cout << x << " "; cout << "\n";

    cout << "\n===== disc[] and low[] Values =====\n";
    Graph demo(5);
    demo.addEdge(0,1); demo.addEdge(1,2); demo.addEdge(2,0);
    demo.addEdge(1,3); demo.addEdge(3,4);
    TarjanSCC td(demo);
    td.run();
    cout << "Node  disc  low  sccId\n";
    for (int i=0;i<5;i++)
        cout<<"  "<<i<<"     "<<td.disc[i]<<"    "<<td.low[i]<<"    "<<td.sccId[i]<<"\n";

    return 0;
}
