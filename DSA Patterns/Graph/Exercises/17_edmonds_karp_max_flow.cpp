/*
=============================================================================
  EDMONDS-KARP ALGORITHM — Max Flow using BFS Augmenting Paths
=============================================================================
  Category      : Maximum Flow & Matching
  Function      : Max flow using BFS to find shortest augmenting paths.
  Algorithm Type: Augmenting Path

  INTUITION:
  Edmonds-Karp = Ford-Fulkerson with BFS instead of DFS for path finding.
  BFS always finds the SHORTEST augmenting path (fewest edges).
  This guarantees polynomial time regardless of edge capacities.

  KEY THEOREM: With BFS, each edge becomes a bottleneck at most O(V) times
  → at most O(VE) augmentations, each takes O(E) → total O(VE²).

  ADVANTAGE over Ford-Fulkerson DFS:
    Avoids the pathological case where DFS alternates tiny paths.
    O(VE²) regardless of capacity values.

  0-BASED node indexing.
  TC: O(V * E²)
  SC: O(V + E)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct EdmondsKarp {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> graph;

    EdmondsKarp(int n) : n(n), graph(n) {}

    void addEdge(int u, int v, int cap) {
        graph[u].push_back({v, (int)graph[v].size(),     cap});
        graph[v].push_back({u, (int)graph[u].size() - 1, 0});
    }

    // BFS to find shortest augmenting path — returns bottleneck or 0
    int bfs(int s, int t, vector<int>& parent, vector<int>& parentEdge) {
        fill(parent.begin(), parent.end(), -1);
        parent[s] = s;
        queue<pair<int,int>> q; // {node, bottleneck so far}
        q.push({s, INT_MAX});
        while (!q.empty()) {
            auto [u, pushed] = q.front(); q.pop();
            for (int i = 0; i < (int)graph[u].size(); i++) {
                auto& e = graph[u][i];
                if (parent[e.to] == -1 && e.cap > 0) {
                    parent[e.to]     = u;
                    parentEdge[e.to] = i;
                    int newPushed = min(pushed, e.cap);
                    if (e.to == t) return newPushed;
                    q.push({e.to, newPushed});
                }
            }
        }
        return 0;
    }

    int maxFlow(int s, int t) {
        int flow = 0;
        vector<int> parent(n), parentEdge(n);
        int pushed;
        while ((pushed = bfs(s, t, parent, parentEdge)) > 0) {
            flow += pushed;
            // Augment along path
            int u = t;
            while (u != s) {
                int p = parent[u], ei = parentEdge[u];
                graph[p][ei].cap -= pushed;
                graph[u][graph[p][ei].rev].cap += pushed;
                u = p;
            }
        }
        return flow;
    }

    // Get flow on each edge after maxFlow is called
    vector<tuple<int,int,int>> getFlows() {
        vector<tuple<int,int,int>> flows;
        for (int u = 0; u < n; u++)
            for (auto& e : graph[u])
                if (graph[e.to][e.rev].cap > 0) // original edges have reverse with capacity
                    flows.push_back({u, e.to, graph[e.to][e.rev].cap});
        return flows;
    }
};

int main() {
    const int INF = 1e8;
    cout << "===== Edmonds-Karp Max Flow (0-based) =====\n";
    EdmondsKarp ek(6);
    ek.addEdge(0,1,16); ek.addEdge(0,2,13);
    ek.addEdge(1,2,10); ek.addEdge(1,3,12);
    ek.addEdge(2,1,4);  ek.addEdge(2,4,14);
    ek.addEdge(3,2,9);  ek.addEdge(3,5,20);
    ek.addEdge(4,3,7);  ek.addEdge(4,5,4);

    int flow = ek.maxFlow(0, 5);
    cout << "Max flow 0→5 = " << flow << " (expect 23)\n";

    cout << "\n===== Grid Flow Network =====\n";
    // 3×3 grid source=top-left=0, sink=bottom-right=8, all caps=1
    EdmondsKarp grid(11); // nodes 0-8 + source=9 + sink=10 (use 0 and 8)
    EdmondsKarp grid2(9);
    for (int i=0;i<3;i++) for(int j=0;j<3;j++) {
        int u=i*3+j;
        if(j+1<3) grid2.addEdge(u,u+1,2);
        if(i+1<3) grid2.addEdge(u,u+3,2);
    }
    cout << "3×3 grid (cap=2) max flow 0→8 = " << grid2.maxFlow(0,8) << "\n";

    cout << "\n===== Comparing FF vs EK on pathological case =====\n";
    // Ford-Fulkerson DFS would take many iterations, EK is guaranteed poly
    EdmondsKarp ek2(4);
    ek2.addEdge(0,1,1000000); ek2.addEdge(0,2,1000000);
    ek2.addEdge(1,2,1);       ek2.addEdge(1,3,1000000);
    ek2.addEdge(2,3,1000000);
    cout << "Large capacity graph, max flow 0→3 = " << ek2.maxFlow(0,3) << "\n";
    cout << "EK uses BFS → shortest paths, O(VE^2) regardless of capacity\n";

    cout << "\n===== Multiple Sources / Sinks =====\n";
    // Add super-source (node n) and super-sink (node n+1)
    EdmondsKarp multi(8); // nodes 0-5 + super_src=6 + super_sink=7
    multi.addEdge(6,0,INF); multi.addEdge(6,1,INF); // super-source to sources
    multi.addEdge(4,7,INF); multi.addEdge(5,7,INF); // sinks to super-sink
    multi.addEdge(0,2,3); multi.addEdge(0,3,2);
    multi.addEdge(1,2,2); multi.addEdge(1,3,4);
    multi.addEdge(2,4,5); multi.addEdge(3,5,6);
    cout << "Multi-source/sink max flow = " << multi.maxFlow(6,7) << "\n";

    cout << "\n===== Flow Conservation Check =====\n";
    EdmondsKarp verify(4);
    verify.addEdge(0,1,3); verify.addEdge(0,2,2);
    verify.addEdge(1,3,2); verify.addEdge(2,3,3); verify.addEdge(1,2,1);
    int mf = verify.maxFlow(0, 3);
    cout << "Max flow = " << mf << "\n";
    cout << "Flow value equals min cut (max-flow min-cut theorem): guaranteed ✓\n";

    return 0;
}
