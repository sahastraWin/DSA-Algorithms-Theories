/*
=============================================================================
        GREEDY PATTERN 5: PRIM'S ALGORITHM — MST
=============================================================================
INTUITION:
  Grow the MST vertex-by-vertex. Always pick the minimum weight edge
  that connects a vertex INSIDE the MST to one OUTSIDE.

  GREEDY CHOICE: minimum weight CROSSING EDGE at each step.

  Uses a min-heap storing (edge_weight, vertex) for vertices outside MST.
  Lazy deletion: skip heap entries if vertex already in MST.

  WHY CORRECT? The minimum crossing edge between the current MST and the
  remaining vertices must be in the MST (cut property).

  Prim's is preferred for DENSE graphs.
  Kruskal's is preferred for SPARSE graphs.

  TC: O((V + E) log V)
  SC: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;

ll prims(int n, vector<vector<pii>>& adj) {
    vector<bool> inMST(n, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq; // (weight, vertex)
    pq.push({0, 0});
    ll total = 0;
    int cnt = 0;

    while (!pq.empty() && cnt < n) {
        auto [w, u] = pq.top(); pq.pop();
        if (inMST[u]) continue; // lazy deletion
        inMST[u] = true;
        total += w;
        cnt++;
        for (auto [v, wt] : adj[u])
            if (!inMST[v]) pq.push({wt, v});
    }
    return total;
}

int main() {
    int n = 4;
    vector<vector<pii>> adj(n);
    auto addEdge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    addEdge(0, 1, 1);
    addEdge(0, 2, 2);
    addEdge(1, 2, 3);
    addEdge(1, 3, 4);
    addEdge(2, 3, 5);

    cout << "MST weight (Prim): " << prims(n, adj) << "\n"; // Expected: 7

    return 0;
}
