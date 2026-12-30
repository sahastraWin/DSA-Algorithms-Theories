/*
=============================================================================
  DFS — DEPTH-FIRST SEARCH
=============================================================================
  Category      : Traversal & Search
  Function      : Depth-first graph traversal.
  Algorithm Type: Uninformed Search

  INTUITION:
  Go as DEEP as possible before backtracking. Use a STACK (or recursion).
  Tracks entry/exit times — useful for detecting back edges (cycles),
  computing discovery/finish order, and topological sorting.

  ALGORITHM (recursive):
    dfs(u):
      mark u visited
      for each neighbor v of u:
        if v not visited: dfs(v)

  EDGE CLASSIFICATION (directed graph, using timestamps):
    Tree edge    : v not visited (first discovery)
    Back edge    : v is ancestor (creates cycle in directed graph)
    Forward edge : v is descendant (desc already finished)
    Cross edge   : v is in different DFS tree / already finished

  APPLICATIONS:
    - Cycle detection
    - Topological sort
    - SCC (Tarjan, Kosaraju)
    - Bridge/articulation point finding
    - Maze solving

  0-BASED indexing.
  TC: O(V + E)
  SC: O(V) recursion stack
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Graph
{
    int n;
    vector<vector<int>> adj;
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v, bool directed = false)
    {
        adj[u].push_back(v);
        if (!directed)
            adj[v].push_back(u);
    }
};

// Recursive DFS — returns visit order
void dfsRecursive(Graph &g, int u, vector<bool> &visited, vector<int> &order)
{
    visited[u] = true;
    order.push_back(u);
    for (int v : g.adj[u])
        if (!visited[v])
            dfsRecursive(g, v, visited, order);
}

vector<int> dfs(Graph &g, int src)
{
    vector<bool> visited(g.n, false);
    vector<int> order;
    dfsRecursive(g, src, visited, order);
    return order;
}

// Iterative DFS using explicit stack
vector<int> dfsIterative(Graph &g, int src)
{
    vector<bool> visited(g.n, false);
    vector<int> order;
    stack<int> st;
    st.push(src);
    while (!st.empty())
    {
        int u = st.top();
        st.pop();
        if (visited[u])
            continue;
        visited[u] = true;
        order.push_back(u);
        // Push in reverse order to match recursive DFS order
        for (int i = g.adj[u].size() - 1; i >= 0; i--)
            if (!visited[g.adj[u][i]])
                st.push(g.adj[u][i]);
    }
    return order;
}

// DFS with discovery (tin) and finish (tout) timestamps
struct DFSTimer
{
    int timer = 0;
    vector<int> tin, tout;
    DFSTimer(int n) : tin(n, -1), tout(n, -1) {}
};

void dfsTimestamp(Graph &g, int u, vector<bool> &vis, DFSTimer &t)
{
    vis[u] = true;
    t.tin[u] = t.timer++;
    for (int v : g.adj[u])
        if (!vis[v])
            dfsTimestamp(g, v, vis, t);
    t.tout[u] = t.timer++;
}

// Cycle detection in undirected graph
bool hasCycleUndirected(Graph &g)
{
    vector<bool> visited(g.n, false);
    function<bool(int, int)> dfsCheck = [&](int u, int parent) -> bool
    {
        visited[u] = true;
        for (int v : g.adj[u])
        {
            if (!visited[v])
            {
                if (dfsCheck(v, u))
                    return true;
            }
            else if (v != parent)
                return true; // back edge
        }
        return false;
    };
    for (int i = 0; i < g.n; i++)
        if (!visited[i] && dfsCheck(i, -1))
            return true;
    return false;
}

// Cycle detection in directed graph (using coloring: 0=white,1=gray,2=black)
bool hasCycleDirected(Graph &g)
{
    vector<int> color(g.n, 0);
    function<bool(int)> dfsColor = [&](int u) -> bool
    {
        color[u] = 1; // gray = in current DFS path
        for (int v : g.adj[u])
        {
            if (color[v] == 1)
                return true; // back edge → cycle
            if (color[v] == 0 && dfsColor(v))
                return true;
        }
        color[u] = 2; // black = fully processed
        return false;
    };
    for (int i = 0; i < g.n; i++)
        if (color[i] == 0 && dfsColor(i))
            return true;
    return false;
}

// Find all connected components
vector<vector<int>> allComponents(Graph &g)
{
    vector<bool> visited(g.n, false);
    vector<vector<int>> comps;
    for (int i = 0; i < g.n; i++)
    {
        if (!visited[i])
        {
            comps.push_back({});
            function<void(int)> dfsComp = [&](int u)
            {
                visited[u] = true;
                comps.back().push_back(u);
                for (int v : g.adj[u])
                    if (!visited[v])
                        dfsComp(v);
            };
            dfsComp(i);
        }
    }
    return comps;
}

// Find bridges (cut edges) using DFS
vector<pair<int, int>> findBridges(Graph &g)
{
    vector<int> disc(g.n, -1), low(g.n, 0);
    vector<pair<int, int>> bridges;
    int timer = 0;
    function<void(int, int)> dfsB = [&](int u, int parent)
    {
        disc[u] = low[u] = timer++;
        for (int v : g.adj[u])
        {
            if (disc[v] == -1)
            {
                dfsB(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] > disc[u])
                    bridges.push_back({u, v});
            }
            else if (v != parent)
            {
                low[u] = min(low[u], disc[v]);
            }
        }
    };
    for (int i = 0; i < g.n; i++)
        if (disc[i] == -1)
            dfsB(i, -1);
    return bridges;
}

int main()
{
    cout << "===== DFS Traversal (0-based) =====\n";
    Graph g(7);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    g.addEdge(2, 6);

    auto recOrder = dfs(g, 0);
    cout << "Recursive DFS from 0: ";
    for (int x : recOrder)
        cout << x << " ";
    cout << "\n";
    auto itOrder = dfsIterative(g, 0);
    cout << "Iterative  DFS from 0: ";
    for (int x : itOrder)
        cout << x << " ";
    cout << "\n";

    cout << "\n===== DFS Timestamps =====\n";
    Graph g2(5);
    g2.addEdge(0, 1, true);
    g2.addEdge(0, 2, true);
    g2.addEdge(1, 3, true);
    g2.addEdge(2, 3, true);
    g2.addEdge(3, 4, true);
    vector<bool> vis(5, false);
    DFSTimer t(5);
    for (int i = 0; i < 5; i++)
        if (!vis[i])
            dfsTimestamp(g2, i, vis, t);
    cout << "Node  tin  tout\n";
    for (int i = 0; i < 5; i++)
        cout << "  " << i << "   " << t.tin[i] << "   " << t.tout[i] << "\n";

    cout << "\n===== Cycle Detection =====\n";
    Graph cycle(4);
    cycle.addEdge(0, 1);
    cycle.addEdge(1, 2);
    cycle.addEdge(2, 3);
    cycle.addEdge(3, 0);
    cout << "Undirected 4-cycle: " << (hasCycleUndirected(cycle) ? "Cycle found ✓" : "No cycle") << "\n";
    Graph tree(4);
    tree.addEdge(0, 1);
    tree.addEdge(1, 2);
    tree.addEdge(2, 3);
    cout << "Undirected path:    " << (hasCycleUndirected(tree) ? "Cycle found" : "No cycle ✓") << "\n";

    Graph dag(4);
    dag.addEdge(0, 1, true);
    dag.addEdge(1, 2, true);
    dag.addEdge(2, 3, true);
    cout << "Directed DAG:    " << (hasCycleDirected(dag) ? "Cycle" : "No cycle ✓") << "\n";
    Graph dcycle(3);
    dcycle.addEdge(0, 1, true);
    dcycle.addEdge(1, 2, true);
    dcycle.addEdge(2, 0, true);
    cout << "Directed 3-cycle: " << (hasCycleDirected(dcycle) ? "Cycle found ✓" : "No cycle") << "\n";

    cout << "\n===== Connected Components =====\n";
    Graph disc(8);
    disc.addEdge(0, 1);
    disc.addEdge(1, 2);
    disc.addEdge(3, 4);
    disc.addEdge(5, 6);
    auto comps = allComponents(disc);
    cout << "Components (" << comps.size() << "):\n";
    for (auto &comp : comps)
    {
        cout << "  {";
        for (int i = 0; i < (int)comp.size(); i++)
        {
            if (i)
                cout << ",";
            cout << comp[i];
        }
        cout << "}\n";
    }

    cout << "\n===== Bridges (Cut Edges) =====\n";
    Graph bridge(5);
    bridge.addEdge(0, 1);
    bridge.addEdge(1, 2);
    bridge.addEdge(2, 0);
    bridge.addEdge(1, 3);
    bridge.addEdge(3, 4);
    auto bridges = findBridges(bridge);
    cout << "Bridges: ";
    for (auto &[u, v] : bridges)
        cout << u << "-" << v << " ";
    cout << "(expect 1-3 and 3-4)\n";

    return 0;
}
