/*
===========================================================
PROBLEM:
Given an undirected/directed graph with n nodes (0-indexed)
and a list of edges, perform BFS traversal starting from
node 0 and print all nodes in BFS order.

Example:
  Input:  n=6, edges = {0-1, 0-2, 1-3, 1-4, 2-5}
  Output: 0 1 2 3 4 5

===========================================================
INTUITION (How to think):
- BFS explores level by level using a queue.
- Start from source, mark it visited, push to queue.
- For each node dequeued, visit all its unvisited neighbors,
  mark them visited, and push them to queue.
- This ensures shortest-hop order of exploration.
- Key: visited[] array prevents revisiting (infinite loops).

===========================================================
TIME  COMPLEXITY: O(V + E)  — each vertex and edge visited once
SPACE COMPLEXITY: O(V + E)  — adjacency list + visited + queue
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Build adjacency list from edge list
vector<vector<int>> buildGraph(int n, vector<pair<int,int>>& edges, bool directed = false) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        if (!directed) adj[e.second].push_back(e.first);
    }
    return adj;
}

// BFS from a given source node
// Returns BFS order of visited nodes
vector<int> bfs(int src, int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    vector<int> order;
    queue<int> q;

    visited[src] = true;
    q.push(src);

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        order.push_back(node);

        for (int i = 0; i < (int)adj[node].size(); i++) {
            int nb = adj[node][i];
            if (!visited[nb]) {
                visited[nb] = true;
                q.push(nb);
            }
        }
    }
    return order;
}

// BFS for disconnected graph (visits all components)
vector<int> bfsAll(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    vector<int> order;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            queue<int> q;
            visited[i] = true;
            q.push(i);
            while (!q.empty()) {
                int node = q.front();
                q.pop();
                order.push_back(node);
                for (int j = 0; j < (int)adj[node].size(); j++) {
                    int nb = adj[node][j];
                    if (!visited[nb]) {
                        visited[nb] = true;
                        q.push(nb);
                    }
                }
            }
        }
    }
    return order;
}

int main() {
    int n = 6;
    vector<pair<int,int>> edges = {{0,1},{0,2},{1,3},{1,4},{2,5}};
    vector<vector<int>> adj = buildGraph(n, edges);

    cout << "BFS from node 0: ";
    vector<int> res = bfs(0, n, adj);
    for (int i = 0; i < (int)res.size(); i++) cout << res[i] << " ";
    cout << endl;

    cout << "BFS all components: ";
    res = bfsAll(n, adj);
    for (int i = 0; i < (int)res.size(); i++) cout << res[i] << " ";
    cout << endl;

    return 0;
}
