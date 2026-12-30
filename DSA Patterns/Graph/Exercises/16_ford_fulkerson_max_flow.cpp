/*
=============================================================================
  FORD-FULKERSON ALGORITHM — Maximum Flow
=============================================================================
  Category      : Maximum Flow & Matching
  Function      : Find max flow from source to sink (general framework).
  Algorithm Type: Augmenting Path

  INTUITION:
  The max flow = sum of flow on all paths from source (s) to sink (t).
  AUGMENTING PATH: a path from s to t in the RESIDUAL graph with available capacity.

  RESIDUAL GRAPH: For each edge (u→v, cap), maintain:
    Forward edge:  capacity - flow  (remaining usable capacity)
    Backward edge: flow             (allows "undoing" a flow decision)

  ALGORITHM:
    while (augmenting path exists in residual graph):
      find bottleneck = min capacity on path
      augment: add bottleneck to flow on forward edges, subtract on backward
    max_flow = sum of flows leaving source

  MAX-FLOW MIN-CUT THEOREM:
    max flow = min cut (minimum capacity edges that disconnect s from t)

  PATH FINDING METHOD determines complexity:
    DFS (Ford-Fulkerson): O(E * max_flow) — can be slow if max_flow is large
    BFS (Edmonds-Karp)  : O(V * E²)      — polynomial, next file
    Dinic               : O(V² * E)      — even faster

  0-BASED node indexing.
  TC: O(E * max_flow) for Ford-Fulkerson with DFS
  SC: O(V + E)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct FordFulkerson {
    struct Edge {
        int to, rev;
        int cap;
    };
    int n;
    vector<vector<Edge>> graph;

    FordFulkerson(int n) : n(n), graph(n) {}

    // Add directed edge u→v with capacity cap
    void addEdge(int u, int v, int cap) {
        graph[u].push_back({v, (int)graph[v].size(),     cap}); // forward
        graph[v].push_back({u, (int)graph[u].size() - 1, 0});   // backward (reverse edge)
    }

    // DFS to find augmenting path and return bottleneck flow
    int dfs(int u, int t, int pushed, vector<bool>& visited) {
        if (u == t) return pushed;
        visited[u] = true;
        for (auto& e : graph[u]) {
            if (!visited[e.to] && e.cap > 0) {
                int d = dfs(e.to, t, min(pushed, e.cap), visited);
                if (d > 0) {
                    e.cap -= d;
                    graph[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    int maxFlow(int s, int t) {
        int flow = 0;
        while (true) {
            vector<bool> visited(n, false);
            int d = dfs(s, t, INT_MAX, visited);
            if (d == 0) break;
            flow += d;
        }
        return flow;
    }

    // Find min-cut edges (S-side reachable from s in residual after max flow)
    vector<pair<int,int>> minCut(int s) {
        vector<bool> visited(n, false);
        queue<int> q;
        q.push(s); visited[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : graph[u])
                if (!visited[e.to] && e.cap > 0) { visited[e.to]=true; q.push(e.to); }
        }
        vector<pair<int,int>> cutEdges;
        for (int u = 0; u < n; u++)
            if (visited[u])
                for (auto& e : graph[u])
                    if (!visited[e.to] && graph[e.to][e.rev].cap > 0)
                        cutEdges.push_back({u, e.to});
        return cutEdges;
    }
};

int main() {
    cout << "===== Ford-Fulkerson Max Flow (0-based) =====\n";
    // Classic example: source=0, sink=5
    //   0→1 cap=16, 0→2 cap=13
    //   1→2 cap=10, 1→3 cap=12
    //   2→1 cap=4,  2→4 cap=14
    //   3→2 cap=9,  3→5 cap=20
    //   4→3 cap=7,  4→5 cap=4
    FordFulkerson ff(6);
    ff.addEdge(0,1,16); ff.addEdge(0,2,13);
    ff.addEdge(1,2,10); ff.addEdge(1,3,12);
    ff.addEdge(2,1,4);  ff.addEdge(2,4,14);
    ff.addEdge(3,2,9);  ff.addEdge(3,5,20);
    ff.addEdge(4,3,7);  ff.addEdge(4,5,4);

    int flow = ff.maxFlow(0, 5);
    cout << "Max flow from 0 to 5 = " << flow << " (expect 23)\n";

    auto cut = ff.minCut(0);
    cout << "Min cut edges (S→T):";
    for (auto& [u,v] : cut) cout << " " << u << "→" << v;
    cout << "\n";

    cout << "\n===== Simple Example =====\n";
    FordFulkerson ff2(4);
    ff2.addEdge(0,1,3); ff2.addEdge(0,2,2);
    ff2.addEdge(1,3,2); ff2.addEdge(2,3,3);
    ff2.addEdge(1,2,1);
    cout << "Max flow 0→3 = " << ff2.maxFlow(0, 3) << " (expect 4)\n";

    cout << "\n===== Bipartite Matching via Max Flow =====\n";
    // Left nodes: 0,1,2  Right nodes: 3,4,5  source=6, sink=7
    // Edges: 0→3, 0→4, 1→4, 1→5, 2→3, 2→5
    FordFulkerson ff3(8);
    ff3.addEdge(6,0,1); ff3.addEdge(6,1,1); ff3.addEdge(6,2,1); // source→left
    ff3.addEdge(3,7,1); ff3.addEdge(4,7,1); ff3.addEdge(5,7,1); // right→sink
    ff3.addEdge(0,3,1); ff3.addEdge(0,4,1); // left0 → right3,4
    ff3.addEdge(1,4,1); ff3.addEdge(1,5,1); // left1 → right4,5
    ff3.addEdge(2,3,1); ff3.addEdge(2,5,1); // left2 → right3,5
    cout << "Max bipartite matching = " << ff3.maxFlow(6, 7) << " (expect 3)\n";

    cout << "\n===== Multiple Augmenting Path Iterations =====\n";
    FordFulkerson ff4(4);
    ff4.addEdge(0,1,1000); ff4.addEdge(0,2,1000);
    ff4.addEdge(1,2,1);    ff4.addEdge(1,3,1000);
    ff4.addEdge(2,3,1000);
    cout << "Max flow 0→3 = " << ff4.maxFlow(0, 3) << " (expect 2000)\n";
    cout << "(Ford-Fulkerson with DFS may take many iterations on bad graphs)\n";

    return 0;
}
