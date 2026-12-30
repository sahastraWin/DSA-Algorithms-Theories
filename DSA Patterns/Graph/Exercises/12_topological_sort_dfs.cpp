/*
=============================================================================
  TOPOLOGICAL SORT — Linear Ordering of a DAG using DFS
=============================================================================
  Category      : Connectivity & Cycles
  Function      : Linear ordering of vertices in a DAG.
  Algorithm Type: DFS/Ordering

  INTUITION:
  In a DAG (Directed Acyclic Graph), topological order means for every
  directed edge u → v, node u comes BEFORE v in the ordering.

  DFS-BASED APPROACH:
    Perform DFS. When a node finishes (all descendants processed),
    push it to a stack. Reverse the stack = topological order.
    Why? A node is added AFTER all its dependencies are resolved.

  ALGORITHM:
    for each unvisited node u:
      dfs(u):
        mark u as visiting (gray)
        for each neighbor v:
          if gray → cycle detected (not a DAG)
          if unvisited → recurse
        mark u as done (black)
        push u onto result stack
    result = reversed stack

  CYCLE DETECTION: if we reach a GRAY node (currently in recursion stack),
  a cycle exists → topological sort is impossible.

  APPLICATIONS:
    - Build systems (compile order)
    - Course prerequisite ordering
    - Task scheduling
    - Dependency resolution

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
    void addEdge(int u, int v) { adj[u].push_back(v); } // directed only
};

// DFS-based topological sort
// Returns {order, hasCycle}
pair<vector<int>, bool> topoSortDFS(Graph& g) {
    // color: 0=white(unvisited), 1=gray(in stack), 2=black(done)
    vector<int> color(g.n, 0);
    vector<int> order;
    bool cycle = false;

    function<void(int)> dfs = [&](int u) {
        if (cycle) return;
        color[u] = 1; // gray: currently on path
        for (int v : g.adj[u]) {
            if (color[v] == 1) { cycle = true; return; } // back edge
            if (color[v] == 0) dfs(v);
        }
        color[u] = 2; // black: fully processed
        order.push_back(u);
    };

    for (int i = 0; i < g.n; i++)
        if (color[i] == 0) dfs(i);

    if (cycle) return {{}, true};
    reverse(order.begin(), order.end());
    return {order, false};
}

// Verify topological order: every edge u→v must have pos[u] < pos[v]
bool verifyTopo(Graph& g, vector<int>& order) {
    vector<int> pos(g.n);
    for (int i = 0; i < (int)order.size(); i++) pos[order[i]] = i;
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u])
            if (pos[u] >= pos[v]) return false;
    return true;
}

// All topological orderings (backtracking) — for small graphs
vector<vector<int>> allTopoOrders(Graph& g) {
    vector<int> indegree(g.n, 0);
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u]) indegree[v]++;

    vector<vector<int>> results;
    vector<int> current;
    vector<bool> visited(g.n, false);

    function<void()> backtrack = [&]() {
        if ((int)current.size() == g.n) { results.push_back(current); return; }
        for (int u = 0; u < g.n; u++) {
            if (!visited[u] && indegree[u] == 0) {
                visited[u] = true;
                current.push_back(u);
                for (int v : g.adj[u]) indegree[v]--;
                backtrack();
                for (int v : g.adj[u]) indegree[v]++;
                current.pop_back();
                visited[u] = false;
            }
        }
    };
    backtrack();
    return results;
}

// Longest path in a DAG using topological sort
vector<int> longestPath(Graph& g) {
    auto [order, cycle] = topoSortDFS(g);
    if (cycle) return {};
    vector<int> dp(g.n, 0);
    for (int u : order)
        for (int v : g.adj[u])
            dp[v] = max(dp[v], dp[u] + 1);
    return dp;
}

int main() {
    cout << "===== Topological Sort DFS (0-based) =====\n";
    Graph g(6);
    // 5→2, 5→0, 4→0, 4→1, 2→3, 3→1
    g.addEdge(5,2); g.addEdge(5,0); g.addEdge(4,0);
    g.addEdge(4,1); g.addEdge(2,3); g.addEdge(3,1);

    auto [order, cycle] = topoSortDFS(g);
    cout << "Topological order: ";
    for (int x : order) cout << x << " "; cout << "\n";
    cout << "Valid: " << (verifyTopo(g, order) ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== Cycle Detection =====\n";
    Graph cycleG(3);
    cycleG.addEdge(0,1); cycleG.addEdge(1,2); cycleG.addEdge(2,0);
    auto [_, hasCycle] = topoSortDFS(cycleG);
    cout << "Graph with cycle: " << (hasCycle ? "Cycle detected ✓" : "No cycle") << "\n";

    cout << "\n===== All Topological Orderings =====\n";
    Graph small(4);
    small.addEdge(0,1); small.addEdge(0,2); small.addEdge(1,3); small.addEdge(2,3);
    auto all = allTopoOrders(small);
    cout << all.size() << " valid orderings for 0→{1,2}→3:\n";
    for (auto& ord : all) {
        for (int x : ord) cout << x << " "; cout << "\n";
    }

    cout << "\n===== Longest Path in DAG =====\n";
    Graph dag(6);
    dag.addEdge(0,1); dag.addEdge(0,2); dag.addEdge(1,3);
    dag.addEdge(2,3); dag.addEdge(3,4); dag.addEdge(4,5);
    auto lp = longestPath(dag);
    cout << "Longest paths from source:\n";
    for (int i = 0; i < 6; i++) cout << "  node " << i << " = " << lp[i] << "\n";

    cout << "\n===== Course Schedule Example =====\n";
    // Courses 0..4, prerequisites: 1→0, 2→0, 3→1, 3→2, 4→3
    Graph courses(5);
    courses.addEdge(1,0); courses.addEdge(2,0);
    courses.addEdge(3,1); courses.addEdge(3,2); courses.addEdge(4,3);
    auto [schedule, sc] = topoSortDFS(courses);
    cout << "Take courses in order: ";
    for (int x : schedule) cout << x << " "; cout << "\n";

    return 0;
}
