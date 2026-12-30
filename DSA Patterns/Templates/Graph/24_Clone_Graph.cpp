/*
===========================================================
PROBLEM:
Given a reference to a node in a connected undirected graph,
return a deep copy (clone) of the graph.
Each node contains a value and a list of neighbors.
Nodes are 0-indexed (or 1-indexed depending on problem).

Example:
  Input:  Node 0 — neighbors: [1, 2]
          Node 1 — neighbors: [0, 2]
          Node 2 — neighbors: [0, 1]
  Output: A completely new set of nodes with same structure.

===========================================================
INTUITION (How to think):
- The key challenge: when copying neighbors, we might
  create duplicate copies of the same node.
- Solution: maintain a hash map: original_node → cloned_node.
- Before creating a clone, check if we've already cloned it.
- BFS approach:
    1. Clone the source node, add to map and queue.
    2. For each node dequeued, iterate its neighbors.
    3. If neighbor not in map → clone it, add to map and queue.
    4. Add cloned neighbor to current cloned node's neighbor list.
- DFS approach:
    1. If node already in map → return cloned node (base case).
    2. Clone current node, add to map.
    3. Recursively clone each neighbor and add to cloned list.
- The map acts as both "visited" and "original→clone" lookup.

===========================================================
TIME  COMPLEXITY: O(V + E) — each node and edge visited once
SPACE COMPLEXITY: O(V) — hash map + BFS queue / DFS stack
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== NODE DEFINITION ==========
struct Node {
    int val;
    vector<Node*> neighbors;
    Node(int v) : val(v) {}
};

// ========== 1. CLONE GRAPH — BFS ==========
Node* cloneGraphBFS(Node* node) {
    if (!node) return nullptr;

    unordered_map<Node*, Node*> cloneMap; // original → cloned
    queue<Node*> q;

    // Clone the starting node
    cloneMap[node] = new Node(node->val);
    q.push(node);

    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();

        for (int i = 0; i < (int)cur->neighbors.size(); i++) {
            Node* nb = cur->neighbors[i];
            if (!cloneMap.count(nb)) {
                // Haven't cloned this neighbor yet
                cloneMap[nb] = new Node(nb->val);
                q.push(nb);
            }
            // Add cloned neighbor to cloned current node's list
            cloneMap[cur]->neighbors.push_back(cloneMap[nb]);
        }
    }

    return cloneMap[node];
}

// ========== 2. CLONE GRAPH — DFS (RECURSIVE) ==========
unordered_map<Node*, Node*> visited;

Node* cloneGraphDFS(Node* node) {
    if (!node) return nullptr;

    // If already cloned, return the clone directly
    if (visited.count(node)) return visited[node];

    // Clone the current node (without neighbors yet)
    Node* clone = new Node(node->val);
    visited[node] = clone; // mark before recursing (handles cycles!)

    // Recursively clone each neighbor
    for (int i = 0; i < (int)node->neighbors.size(); i++) {
        clone->neighbors.push_back(cloneGraphDFS(node->neighbors[i]));
    }

    return clone;
}

// ========== 3. CLONE GRAPH — ADJACENCY LIST INPUT ==========
// Build graph from adj list, clone it, return cloned adj list
vector<vector<int>> cloneFromAdjList(int n, vector<vector<int>>& adjList) {
    // Build node pointers
    vector<Node*> nodes(n);
    for (int i = 0; i < n; i++) nodes[i] = new Node(i);
    for (int i = 0; i < n; i++)
        for (int j : adjList[i])
            nodes[i]->neighbors.push_back(nodes[j]);

    // Clone
    visited.clear();
    Node* clonedStart = cloneGraphDFS(nodes[0]);

    // Rebuild adj list from cloned graph (BFS)
    vector<vector<int>> result(n);
    unordered_set<Node*> seen;
    queue<Node*> q;
    q.push(clonedStart);
    seen.insert(clonedStart);

    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        for (Node* nb : cur->neighbors) {
            result[cur->val].push_back(nb->val);
            if (!seen.count(nb)) { seen.insert(nb); q.push(nb); }
        }
    }

    // Cleanup original nodes
    for (int i = 0; i < n; i++) delete nodes[i];

    return result;
}

// ========== HELPER: BUILD AND PRINT GRAPH ==========
void printGraph(Node* node) {
    if (!node) { cout << "null\n"; return; }
    unordered_set<Node*> visited_print;
    queue<Node*> q;
    q.push(node);
    visited_print.insert(node);
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        cout << "Node " << cur->val << " → neighbors: ";
        for (Node* nb : cur->neighbors) {
            cout << nb->val << " ";
            if (!visited_print.count(nb)) {
                visited_print.insert(nb);
                q.push(nb);
            }
        }
        cout << "\n";
    }
}

// Helper to verify clone is deep (not sharing any pointers)
bool isDeepClone(Node* orig, Node* clone) {
    if (!orig && !clone) return true;
    if (!orig || !clone) return false;
    unordered_map<Node*, Node*> mapping;
    queue<pair<Node*,Node*>> q;
    q.push({orig, clone});
    mapping[orig] = clone;

    while (!q.empty()) {
        auto [o, c] = q.front(); q.pop();
        if (o == c) return false;     // same pointer → not deep
        if (o->val != c->val) return false;
        if (o->neighbors.size() != c->neighbors.size()) return false;
        for (int i = 0; i < (int)o->neighbors.size(); i++) {
            Node* onb = o->neighbors[i];
            Node* cnb = c->neighbors[i];
            if (!mapping.count(onb)) {
                mapping[onb] = cnb;
                q.push({onb, cnb});
            }
        }
    }
    return true;
}

int main() {
    // Build a sample graph: 0-1-2-3-0 (cycle of 4 nodes)
    int n = 4;
    vector<Node*> nodes(n);
    for (int i = 0; i < n; i++) nodes[i] = new Node(i);

    nodes[0]->neighbors = {nodes[1], nodes[3]};
    nodes[1]->neighbors = {nodes[0], nodes[2]};
    nodes[2]->neighbors = {nodes[1], nodes[3]};
    nodes[3]->neighbors = {nodes[2], nodes[0]};

    cout << "=== Original Graph ===\n";
    printGraph(nodes[0]);

    // Clone via BFS
    Node* cloneBFS = cloneGraphBFS(nodes[0]);
    cout << "\n=== Cloned Graph (BFS) ===\n";
    printGraph(cloneBFS);
    cout << "Is deep clone: " << (isDeepClone(nodes[0], cloneBFS) ? "YES" : "NO") << "\n";

    // Clone via DFS
    visited.clear();
    Node* cloneDFS = cloneGraphDFS(nodes[0]);
    cout << "\n=== Cloned Graph (DFS) ===\n";
    printGraph(cloneDFS);
    cout << "Is deep clone: " << (isDeepClone(nodes[0], cloneDFS) ? "YES" : "NO") << "\n";

    // Clone from adjacency list
    vector<vector<int>> adjList = {{1,3},{0,2},{1,3},{2,0}};
    auto clonedAdj = cloneFromAdjList(n, adjList);
    cout << "\n=== Cloned Adj List ===\n";
    for (int i = 0; i < n; i++) {
        cout << "Node " << i << " → ";
        for (int nb : clonedAdj[i]) cout << nb << " ";
        cout << "\n";
    }

    return 0;
}
