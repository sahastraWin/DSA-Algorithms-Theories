/*
=============================================================================
  LAZY DELETION — "Deleting" Elements from a Priority Queue
=============================================================================
  Category      : Advanced CP
  Function      : Use a "dead set" to lazily invalidate PQ entries.
  Algorithm Type: CP Technique

  INTUITION:
  STL priority_queue has NO delete or decrease-key operation.
  LAZY DELETION workaround:
    - Keep a "garbage" counter or a set of invalidated elements.
    - When pushing an updated value, push the new value normally.
    - When popping, skip any element that has been marked as deleted.

  TWO APPROACHES:
    1. DEAD SET: maintain an unordered_map<val, count> of deleted items.
       On pop(), if top is in dead set → discard and pop again.

    2. TWO HEAPS (for Median / Sliding Window):
       Use a max-heap + min-heap, and lazy-remove elements when they
       surface at the top and are out-of-date.

  CLASSIC USE CASE:
    Dijkstra with decreaseKey: push {new_dist, node}, mark old as invalid.
    Process only if dist[node] == current dist (else skip = lazy delete).

  TC: O(log n) amortized — deleted elements eventually surface and are skipped
  SC: O(n) for the dead set
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

// ---- Lazy Deletion Max-Heap ----
struct LazyMaxHeap {
    priority_queue<int>      pq;
    unordered_map<int,int>   dead; // dead[val] = count of deleted copies

    void push(int val) { pq.push(val); }

    void remove(int val) { dead[val]++; }

    // Clean top: discard dead elements
    void clean() {
        while (!pq.empty() && dead.count(pq.top()) && dead[pq.top()] > 0) {
            dead[pq.top()]--;
            if (dead[pq.top()] == 0) dead.erase(pq.top());
            pq.pop();
        }
    }

    int top() { clean(); return pq.top(); }

    void pop() { clean(); if (!pq.empty()) pq.pop(); }

    bool empty() { clean(); return pq.empty(); }

    int size() { return pq.size() - dead.size(); } // approximate
};

// ---- Lazy Deletion Min-Heap for Dijkstra ----
// Instead of decreaseKey: push new {dist, node}, old entries become stale.
// When processing, check: if dist[node] != current dist → skip (lazy delete).
struct Graph {
    int n;
    vector<vector<pii>> adj; // {weight, neighbor}
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v, int w) {
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }
};

vector<int> dijkstraLazy(Graph& g, int src) {
    vector<int> dist(g.n, INT_MAX);
    dist[src] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq; // {dist, node}
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();

        // LAZY DELETION: skip stale entries
        if (d > dist[u]) continue; // this entry is outdated → discard

        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v}); // push new — old entry still in heap (lazy deleted)
            }
        }
    }
    return dist;
}

// ---- Sliding Window Maximum using Lazy Deletion ----
// For window [l, r], we need max. Elements leaving the window are "deleted".
vector<int> slidingWindowMax(vector<int>& arr, int k) {
    priority_queue<pii> maxPQ; // {value, index}
    vector<int> result;
    for (int i = 0; i < (int)arr.size(); i++) {
        maxPQ.push({arr[i], i});
        // Lazy delete: skip indices that are outside window [i-k+1, i]
        while (!maxPQ.empty() && maxPQ.top().second < i - k + 1)
            maxPQ.pop();
        if (i >= k - 1)
            result.push_back(maxPQ.top().first);
    }
    return result;
}

int main() {
    cout << "===== Lazy Deletion Max-Heap =====\n";
    LazyMaxHeap lh;
    for (int v : {5, 3, 8, 1, 9, 2, 7}) lh.push(v);
    cout << "Pushed: 5 3 8 1 9 2 7 → top=" << lh.top() << " (expect 9)\n";

    lh.remove(9);
    cout << "After remove(9) → top=" << lh.top() << " (expect 8)\n";

    lh.remove(8);
    lh.remove(7);
    cout << "After remove(8,7) → top=" << lh.top() << " (expect 5)\n";

    lh.push(10);
    cout << "After push(10) → top=" << lh.top() << " (expect 10)\n";

    cout << "\nExtract all (lazy): ";
    while (!lh.empty()) { cout << lh.top() << " "; lh.pop(); }
    cout << "\n";

    cout << "\n===== Dijkstra with Lazy Deletion =====\n";
    Graph g(6);
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 1);
    g.addEdge(2, 1, 2);
    g.addEdge(1, 3, 1);
    g.addEdge(2, 3, 5);
    g.addEdge(3, 4, 3);
    g.addEdge(4, 5, 2);
    auto dist = dijkstraLazy(g, 0);
    cout << "Shortest distances from node 0:\n";
    for (int i = 0; i < 6; i++)
        cout << "  dist[" << i << "] = " << dist[i] << "\n";
    // 0→0=0, 0→2→1=3, 0→2=1, 0→2→1→3=4, 0→2→1→3→4=7, 0→...→5=9

    cout << "\n===== Sliding Window Maximum (Lazy Deletion) =====\n";
    vector<int> arr = {1,3,-1,-3,5,3,6,7};
    auto result = slidingWindowMax(arr, 3);
    cout << "Array: "; for (int x : arr) cout << x << " "; cout << "\n";
    cout << "Window max (k=3): "; for (int x : result) cout << x << " "; cout << "\n";
    cout << "(expect: 3 3 5 5 6 7)\n";

    cout << "\n===== Decrease-Key Simulation with Lazy Deletion =====\n";
    // Simulate: push {priority, id} then "decrease key" via lazy deletion
    LazyMaxHeap tasks;
    tasks.push(5); // job 5 prio
    tasks.push(3); // job 3 prio
    tasks.push(8); // job 8 prio
    cout << "Initial top: " << tasks.top() << "\n";
    // "Update" job from priority 8 to priority 10
    tasks.remove(8); // lazy delete old
    tasks.push(10);  // push new
    cout << "After 8→10 update: top=" << tasks.top() << " (expect 10)\n";

    return 0;
}
