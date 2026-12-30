/*
=============================================================================
  KAHN'S ALGORITHM — Topological Sort using In-Degree / BFS
=============================================================================
  Category      : Connectivity & Cycles
  Function      : Linear ordering of DAG vertices using in-degree (BFS).
  Algorithm Type: BFS/Ordering

  INTUITION:
  A node with in-degree 0 has no dependencies → can be processed first.
  After processing it, reduce in-degree of its neighbors.
  Any neighbor reaching in-degree 0 is ready to be processed next.

  ALGORITHM:
    1. Compute in-degree of every node.
    2. Enqueue all nodes with in-degree 0.
    3. While queue not empty:
         u = dequeue, add to result
         for each neighbor v: decrement indegree[v]
           if indegree[v] == 0: enqueue v
    4. If result size < V → cycle exists (some nodes never reached 0).

  DIFFERENCE from DFS-based:
    - Kahn's naturally detects cycles (result shorter than V).
    - Produces lexicographically smallest order if a min-heap is used.
    - Easier to reason about for parallel task scheduling.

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
};

// Kahn's Algorithm — returns {order, hasCycle}
pair<vector<int>, bool> kahnTopoSort(Graph& g) {
    vector<int> indegree(g.n, 0);
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u]) indegree[v]++;

    queue<int> q;
    for (int i = 0; i < g.n; i++)
        if (indegree[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : g.adj[u]) {
            if (--indegree[v] == 0) q.push(v);
        }
    }

    bool hasCycle = ((int)order.size() != g.n);
    return {order, hasCycle};
}

// Lexicographically smallest topological order (use min-heap)
vector<int> kahnLexSmallest(Graph& g) {
    vector<int> indegree(g.n, 0);
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u]) indegree[v]++;

    priority_queue<int, vector<int>, greater<int>> pq; // min-heap
    for (int i = 0; i < g.n; i++)
        if (indegree[i] == 0) pq.push(i);

    vector<int> order;
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        order.push_back(u);
        for (int v : g.adj[u])
            if (--indegree[v] == 0) pq.push(v);
    }
    return order;
}

// Count number of topological orderings
long long countTopoOrders(Graph& g) {
    vector<int> indegree(g.n, 0);
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u]) indegree[v]++;

    // Use DP: count orderings via modified Kahn's with memoization
    // For small graphs, use backtracking count
    vector<bool> visited(g.n, false);
    long long count = 0;

    function<void(int)> backtrack = [&](int processed) {
        if (processed == g.n) { count++; return; }
        for (int u = 0; u < g.n; u++) {
            if (!visited[u] && indegree[u] == 0) {
                visited[u] = true;
                for (int v : g.adj[u]) indegree[v]--;
                backtrack(processed + 1);
                for (int v : g.adj[u]) indegree[v]++;
                visited[u] = false;
            }
        }
    };
    backtrack(0);
    return count;
}

// Parallel levels: nodes that can be processed simultaneously
vector<vector<int>> parallelLevels(Graph& g) {
    vector<int> indegree(g.n, 0);
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u]) indegree[v]++;

    vector<vector<int>> levels;
    queue<int> q;
    for (int i = 0; i < g.n; i++)
        if (indegree[i] == 0) q.push(i);

    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            int u = q.front(); q.pop();
            level.push_back(u);
            for (int v : g.adj[u])
                if (--indegree[v] == 0) q.push(v);
        }
        levels.push_back(level);
    }
    return levels;
}

// Verify topological order
bool verifyTopo(Graph& g, vector<int>& order) {
    vector<int> pos(g.n);
    for (int i = 0; i < (int)order.size(); i++) pos[order[i]] = i;
    for (int u = 0; u < g.n; u++)
        for (int v : g.adj[u])
            if (pos[u] >= pos[v]) return false;
    return true;
}

int main() {
    cout << "===== Kahn's Algorithm (0-based) =====\n";
    Graph g(6);
    g.addEdge(5,2); g.addEdge(5,0); g.addEdge(4,0);
    g.addEdge(4,1); g.addEdge(2,3); g.addEdge(3,1);

    auto [order, hasCycle] = kahnTopoSort(g);
    cout << "Topological order: ";
    for (int x : order) cout << x << " "; cout << "\n";
    cout << "Valid: " << (verifyTopo(g, order) ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== Lexicographically Smallest Order =====\n";
    Graph g2(6);
    g2.addEdge(5,2); g2.addEdge(5,0); g2.addEdge(4,0);
    g2.addEdge(4,1); g2.addEdge(2,3); g2.addEdge(3,1);
    auto lex = kahnLexSmallest(g2);
    cout << "Lex smallest order: ";
    for (int x : lex) cout << x << " "; cout << "\n";

    cout << "\n===== Cycle Detection =====\n";
    Graph cycleG(3);
    cycleG.addEdge(0,1); cycleG.addEdge(1,2); cycleG.addEdge(2,0);
    auto [co, cycle] = kahnTopoSort(cycleG);
    cout << "Graph with 3-cycle: hasCycle=" << (cycle ? "YES ✓" : "NO") << "\n";

    cout << "\n===== Parallel Task Scheduling (Levels) =====\n";
    //  0 → 2 → 5
    //  1 → 2
    //  1 → 3 → 5
    //  0 → 4
    Graph tasks(6);
    tasks.addEdge(0,2); tasks.addEdge(1,2); tasks.addEdge(0,4);
    tasks.addEdge(2,5); tasks.addEdge(1,3); tasks.addEdge(3,5);
    auto levels = parallelLevels(tasks);
    cout << "Tasks that can run in parallel (by level):\n";
    for (int l = 0; l < (int)levels.size(); l++) {
        cout << "  Round " << l << ": ";
        for (int x : levels[l]) cout << x << " ";
        cout << "\n";
    }

    cout << "\n===== Count Topological Orderings =====\n";
    Graph small(4);
    small.addEdge(0,1); small.addEdge(0,2); small.addEdge(1,3); small.addEdge(2,3);
    cout << "Orderings for 0→{1,2}→3: " << countTopoOrders(small) << " (expect 2)\n";

    cout << "\n===== Course Prerequisite Ordering =====\n";
    // Courses: 0=Math, 1=Physics, 2=CS, 3=Algo, 4=ML
    // Prerequisites: Math→CS, Physics→CS, CS→Algo, Algo→ML
    Graph courses(5);
    courses.addEdge(0,2); courses.addEdge(1,2);
    courses.addEdge(2,3); courses.addEdge(3,4);
    auto [sched, sc] = kahnTopoSort(courses);
    string names[] = {"Math","Physics","CS","Algo","ML"};
    cout << "Take in order: ";
    for (int x : sched) cout << names[x] << " "; cout << "\n";

    return 0;
}
