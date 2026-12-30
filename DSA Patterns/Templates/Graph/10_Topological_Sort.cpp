/*
===========================================================
PROBLEM:
Given a Directed Acyclic Graph (DAG) with n nodes (0-indexed),
produce a topological ordering of the nodes — an ordering where
for every directed edge u → v, u appears before v.

Example:
  n=6, edges: 5→2, 5→0, 4→0, 4→1, 2→3, 3→1
  One valid topological order: 5 4 2 3 1 0

Also: Detect if the graph has a cycle (not a DAG).

===========================================================
INTUITION (How to think):

KAHN'S ALGORITHM (BFS-based):
- In-degree of a node = number of edges coming into it.
- A node with in-degree 0 has no prerequisite → can be placed first.
- Add all in-degree-0 nodes to queue. Process them:
  - Remove the node from graph (decrease neighbor in-degrees).
  - If neighbor's in-degree becomes 0, add to queue.
- If total processed nodes == n → valid topological order.
- If not → graph has a cycle (some nodes never reached 0 in-degree).

DFS-BASED:
- Run DFS; after fully exploring a node (all descendants done),
  push it to a stack.
- Pop stack at end → that's the topological order.
- This works because a node is pushed only after all its dependents.

===========================================================
TIME  COMPLEXITY: O(V + E) — both Kahn's and DFS
SPACE COMPLEXITY: O(V + E) — adjacency list + in-degree + queue/stack
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== KAHN'S ALGORITHM (BFS-based) ==========
// Returns topological order, or empty vector if cycle detected
vector<int> topoSortKahn(int n, vector<vector<int>>& adj) {
    vector<int> inDeg(n, 0);
    for (int u = 0; u < n; u++)
        for (int i = 0; i < (int)adj[u].size(); i++)
            inDeg[adj[u][i]]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (inDeg[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            inDeg[v]--;
            if (inDeg[v] == 0) q.push(v);
        }
    }

    if ((int)order.size() != n) return {}; // cycle detected
    return order;
}

// ========== DFS-BASED TOPOLOGICAL SORT ==========
void dfsTopo(int node, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& stk) {
    visited[node] = true;
    for (int i = 0; i < (int)adj[node].size(); i++) {
        int nb = adj[node][i];
        if (!visited[nb])
            dfsTopo(nb, adj, visited, stk);
    }
    stk.push(node); // push AFTER all descendants
}

vector<int> topoSortDFS(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    stack<int> stk;

    for (int i = 0; i < n; i++)
        if (!visited[i])
            dfsTopo(i, adj, visited, stk);

    vector<int> order;
    while (!stk.empty()) {
        order.push_back(stk.top());
        stk.pop();
    }
    return order;
}

// ========== KAHN'S WITH CYCLE DETECTION ==========
bool isCyclicKahn(int n, vector<vector<int>>& adj) {
    return topoSortKahn(n, adj).empty();
}

// ========== COURSE SCHEDULE (APPLICATION) ==========
// numCourses = n, prerequisites[i] = {a, b} means b→a (take b before a)
// Can all courses be finished? (= is it a DAG?)
bool canFinish(int numCourses, vector<pair<int,int>>& prerequisites) {
    vector<vector<int>> adj(numCourses);
    for (auto& p : prerequisites)
        adj[p.second].push_back(p.first); // b → a

    return !topoSortKahn(numCourses, adj).empty();
}

// ========== COURSE ORDER (APPLICATION) ==========
vector<int> findOrder(int numCourses, vector<pair<int,int>>& prerequisites) {
    vector<vector<int>> adj(numCourses);
    for (auto& p : prerequisites)
        adj[p.second].push_back(p.first);

    return topoSortKahn(numCourses, adj);
}

// ========== LONGEST PATH IN DAG ==========
// After topological sort, relax edges in topo order
vector<int> longestPath(int n, vector<vector<pair<int,int>>>& adjW) {
    // adjW[u] = {v, weight}
    // Build adj for topo sort
    vector<vector<int>> adj(n);
    for (int u = 0; u < n; u++)
        for (auto& [v, w] : adjW[u])
            adj[u].push_back(v);

    auto topo = topoSortKahn(n, adj);

    vector<int> dist(n, INT_MIN);
    // Try all possible starts
    for (int i = 0; i < n; i++) dist[i] = 0;

    for (int u : topo) {
        if (dist[u] == INT_MIN) continue;
        for (auto& [v, w] : adjW[u])
            dist[v] = max(dist[v], dist[u] + w);
    }
    return dist;
}

int main() {
    // Basic topological sort
    int n = 6;
    vector<vector<int>> adj(n);
    adj[5].push_back(2); adj[5].push_back(0);
    adj[4].push_back(0); adj[4].push_back(1);
    adj[2].push_back(3); adj[3].push_back(1);

    cout << "Kahn's Topo Sort: ";
    auto res = topoSortKahn(n, adj);
    for (int x : res) cout << x << " ";
    cout << "\n";

    cout << "DFS Topo Sort:    ";
    res = topoSortDFS(n, adj);
    for (int x : res) cout << x << " ";
    cout << "\n";

    // Course schedule
    int numCourses = 4;
    vector<pair<int,int>> prereqs = {{1,0},{2,0},{3,1},{3,2}};
    cout << "Can finish courses: " << (canFinish(numCourses, prereqs) ? "YES" : "NO") << "\n";
    cout << "Course order: ";
    auto order = findOrder(numCourses, prereqs);
    for (int x : order) cout << x << " ";
    cout << "\n";

    return 0;
}
