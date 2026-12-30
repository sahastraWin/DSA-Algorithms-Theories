/*
===========================================================
PROBLEM:
Given an undirected/directed graph with n nodes (0-indexed)
and a list of edges, perform DFS traversal starting from
node 0 and print all nodes in DFS order (both recursive
and iterative versions).

Example:
  Input:  n=6, edges = {0-1, 0-2, 1-3, 1-4, 2-5}
  Output: 0 1 3 4 2 5   (one valid DFS order)

===========================================================
INTUITION (How to think):
- DFS dives as deep as possible before backtracking.
- Recursive: visit node → mark visited → recurse neighbors.
- Iterative: use a stack; push node, pop and process,
  push unvisited neighbors (reverse order for same result).
- visited[] array prevents re-entry into same node.
- For disconnected graphs, loop over all nodes as sources.

===========================================================
TIME  COMPLEXITY: O(V + E)  — each vertex and edge visited once
SPACE COMPLEXITY: O(V + E)  — adjacency list + visited + recursion stack (O(V))
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> buildGraph(int n, vector<pair<int,int>>& edges, bool directed = false) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        if (!directed) adj[e.second].push_back(e.first);
    }
    return adj;
}

// ---------- RECURSIVE DFS ----------
void dfsRec(int node, vector<vector<int>>& adj, vector<bool>& visited, vector<int>& order) {
    visited[node] = true;
    order.push_back(node);
    for (int i = 0; i < (int)adj[node].size(); i++) {
        int nb = adj[node][i];
        if (!visited[nb]) {
            dfsRec(nb, adj, visited, order);
        }
    }
}

vector<int> dfsRecursive(int src, int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    vector<int> order;
    dfsRec(src, adj, visited, order);
    return order;
}

// ---------- ITERATIVE DFS ----------
vector<int> dfsIterative(int src, int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    vector<int> order;
    stack<int> st;

    st.push(src);

    while (!st.empty()) {
        int node = st.top();
        st.pop();

        if (visited[node]) continue;
        visited[node] = true;
        order.push_back(node);

        // Push neighbors in reverse to maintain left-to-right order
        for (int i = (int)adj[node].size() - 1; i >= 0; i--) {
            if (!visited[adj[node][i]]) {
                st.push(adj[node][i]);
            }
        }
    }
    return order;
}

// ---------- DFS FOR ALL COMPONENTS ----------
vector<int> dfsAll(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    vector<int> order;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfsRec(i, adj, visited, order);
        }
    }
    return order;
}

int main() {
    int n = 6;
    vector<pair<int,int>> edges = {{0,1},{0,2},{1,3},{1,4},{2,5}};
    vector<vector<int>> adj = buildGraph(n, edges);

    cout << "DFS Recursive from 0: ";
    vector<int> res = dfsRecursive(0, n, adj);
    for (int i = 0; i < (int)res.size(); i++) cout << res[i] << " ";
    cout << endl;

    cout << "DFS Iterative from 0: ";
    res = dfsIterative(0, n, adj);
    for (int i = 0; i < (int)res.size(); i++) cout << res[i] << " ";
    cout << endl;

    cout << "DFS All components:   ";
    res = dfsAll(n, adj);
    for (int i = 0; i < (int)res.size(); i++) cout << res[i] << " ";
    cout << endl;

    return 0;
}
