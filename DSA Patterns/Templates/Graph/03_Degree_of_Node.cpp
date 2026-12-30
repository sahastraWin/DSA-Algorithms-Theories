/*
===========================================================
PROBLEM:
Given an undirected graph with n nodes (0-indexed) and m edges,
find the degree of every node. Also find:
  - Node with maximum degree
  - Node with minimum degree
  - Degree sequence of the graph

For a directed graph, find in-degree and out-degree separately.

Example:
  Input:  n=5, edges = {0-1, 0-2, 0-3, 1-2, 3-4}
  Degree: node0=3, node1=2, node2=2, node3=2, node4=1

===========================================================
INTUITION (How to think):
- In an undirected graph, degree of a node = count of edges
  incident to it = size of its adjacency list.
- When building adjacency list, each edge (u,v) adds v to
  adj[u] AND u to adj[v], so both degrees increment.
- For directed graph: out-degree = adj[u].size();
  in-degree needs a separate counter or reverse adj list.
- Handshaking lemma: sum of all degrees = 2 * |E|.

===========================================================
TIME  COMPLEXITY: O(V + E) — building adj list + iterating
SPACE COMPLEXITY: O(V + E) — adjacency list storage
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cout << "Enter n (nodes) and m (edges): ";
    n = 5; m = 5;
    vector<pair<int,int>> edges = {{0,1},{0,2},{0,3},{1,2},{3,4}};

    // ---- UNDIRECTED DEGREE ----
    vector<int> degree(n, 0);
    vector<vector<int>> adj(n);

    for (int i = 0; i < m; i++) {
        int u = edges[i].first, v = edges[i].second;
        adj[u].push_back(v);
        adj[v].push_back(u);
        degree[u]++;
        degree[v]++;
    }

    cout << "\n--- Undirected Graph ---\n";
    int maxDeg = 0, minDeg = INT_MAX;
    int maxNode = 0, minNode = 0;

    for (int i = 0; i < n; i++) {
        cout << "Node " << i << " degree: " << degree[i] << "\n";
        if (degree[i] > maxDeg) { maxDeg = degree[i]; maxNode = i; }
        if (degree[i] < minDeg) { minDeg = degree[i]; minNode = i; }
    }

    cout << "Max degree node: " << maxNode << " (degree=" << maxDeg << ")\n";
    cout << "Min degree node: " << minNode << " (degree=" << minDeg << ")\n";

    // Degree sequence (sorted descending)
    vector<int> degSeq = degree;
    sort(degSeq.begin(), degSeq.end(), greater<int>());
    cout << "Degree sequence: ";
    for (int i = 0; i < n; i++) cout << degSeq[i] << " ";
    cout << "\nSum of degrees = " << accumulate(degree.begin(), degree.end(), 0)
         << " (should be 2*E = " << 2*m << ")\n";

    // ---- DIRECTED IN-DEGREE / OUT-DEGREE ----
    cout << "\n--- Directed Graph (same edges, now directed u->v) ---\n";
    vector<int> inDeg(n, 0), outDeg(n, 0);

    for (int i = 0; i < m; i++) {
        int u = edges[i].first, v = edges[i].second;
        outDeg[u]++;
        inDeg[v]++;
    }

    for (int i = 0; i < n; i++) {
        cout << "Node " << i
             << "  in-degree=" << inDeg[i]
             << "  out-degree=" << outDeg[i] << "\n";
    }

    return 0;
}
