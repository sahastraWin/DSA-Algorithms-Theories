/*
=============================================================================
  DINIC'S ALGORITHM — Maximum Flow (Layered Graph / Blocking Flow)
=============================================================================
  Category      : Maximum Flow & Matching
  Function      : Max flow using layered graph and blocking flows.
  Algorithm Type: Augmenting Path (Advanced)

  INTUITION:
  Dinic's builds a LEVEL GRAPH (BFS layering) then finds a BLOCKING FLOW
  (a set of paths using up all available capacity in the level graph).

  TWO PHASES per iteration:
    1. BFS: Build level graph — assign level[u] = BFS distance from source.
       Only include edges (u→v) where level[v] = level[u] + 1.
    2. DFS with "current edge" optimization: find blocking flow in level graph.
       Multiple DFS calls, advancing `cur[u]` to skip saturated edges.

  CURRENT EDGE OPTIMIZATION (key for efficiency):
    Track cur[u] = next edge to try from u. Skip already-saturated edges.
    Reset cur[] at start of each blocking flow phase.

  COMPLEXITY:
    General graphs:    O(V² * E)
    Unit-capacity:     O(E * sqrt(E))
    Bipartite matching: O(E * sqrt(V))

  0-BASED node indexing.
  TC: O(V² * E) general
  SC: O(V + E)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> graph;
    vector<int> level, cur;

    Dinic(int n) : n(n), graph(n), level(n), cur(n) {}

    void addEdge(int u, int v, int cap) {
        graph[u].push_back({v, (int)graph[v].size(),      cap});
        graph[v].push_back({u, (int)graph[u].size() - 1,  0});
    }

    // BFS: build level graph, return true if sink is reachable
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : graph[u])
                if (level[e.to] == -1 && e.cap > 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
        }
        return level[t] != -1;
    }

    // DFS: find blocking flow, returns flow pushed
    int dfs(int u, int t, int pushed) {
        if (u == t) return pushed;
        for (int& i = cur[u]; i < (int)graph[u].size(); i++) {
            auto& e = graph[u][i];
            if (level[e.to] != level[u] + 1 || e.cap == 0) continue;
            int d = dfs(e.to, t, min(pushed, e.cap));
            if (d > 0) {
                e.cap -= d;
                graph[e.to][e.rev].cap += d;
                return d;
            }
        }
        return 0;
    }

    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(cur.begin(), cur.end(), 0); // reset current edge pointers
            int pushed;
            while ((pushed = dfs(s, t, INT_MAX)) > 0)
                flow += pushed;
        }
        return flow;
    }
};

int main() {
    cout << "===== Dinic's Algorithm (0-based) =====\n";
    Dinic d(6);
    d.addEdge(0,1,16); d.addEdge(0,2,13);
    d.addEdge(1,2,10); d.addEdge(1,3,12);
    d.addEdge(2,1,4);  d.addEdge(2,4,14);
    d.addEdge(3,2,9);  d.addEdge(3,5,20);
    d.addEdge(4,3,7);  d.addEdge(4,5,4);

    cout << "Max flow 0→5 = " << d.maxFlow(0,5) << " (expect 23)\n";

    cout << "\n===== Bipartite Maximum Matching =====\n";
    // Left: 0,1,2  Right: 3,4,5  source=6  sink=7
    Dinic bip(8);
    bip.addEdge(6,0,1); bip.addEdge(6,1,1); bip.addEdge(6,2,1);
    bip.addEdge(3,7,1); bip.addEdge(4,7,1); bip.addEdge(5,7,1);
    bip.addEdge(0,3,1); bip.addEdge(0,4,1);
    bip.addEdge(1,4,1); bip.addEdge(1,5,1);
    bip.addEdge(2,3,1); bip.addEdge(2,5,1);
    cout << "Max bipartite matching = " << bip.maxFlow(6,7) << " (expect 3)\n";

    cout << "\n===== Unit Capacity (O(E√E)) =====\n";
    Dinic unit(6);
    unit.addEdge(0,1,1); unit.addEdge(0,2,1); unit.addEdge(0,3,1);
    unit.addEdge(1,4,1); unit.addEdge(2,4,1); unit.addEdge(3,5,1);
    unit.addEdge(4,5,1); unit.addEdge(4,5,1); // parallel edges
    cout << "Unit cap 0→5 = " << unit.maxFlow(0,5) << "\n";

    cout << "\n===== Large Capacity (Dinic >> Ford-Fulkerson DFS) =====\n";
    Dinic big(4);
    big.addEdge(0,1,1000000); big.addEdge(0,2,1000000);
    big.addEdge(1,2,1);       big.addEdge(1,3,1000000);
    big.addEdge(2,3,1000000);
    cout << "Large cap 0→3 = " << big.maxFlow(0,3) << " (Dinic: O(V²E), not O(E*maxflow))\n";

    cout << "\n===== Project Selection Problem =====\n";
    // Projects 0,1 with profits 3,5; Resources 2,3 with costs 4,2
    // Project 0 needs resource 2; Project 1 needs resources 2,3
    // Source=4, Sink=5
    Dinic proj(6);
    int INF = 1e8;
    proj.addEdge(4,0,3); proj.addEdge(4,1,5);     // source→projects (profit)
    proj.addEdge(2,5,4); proj.addEdge(3,5,2);     // resources→sink (cost)
    proj.addEdge(0,2,INF);                         // project0 needs resource2
    proj.addEdge(1,2,INF); proj.addEdge(1,3,INF); // project1 needs 2,3
    int cut = proj.maxFlow(4,5);
    int totalProfit = 3 + 5;
    cout << "Max profit = total - min_cut = " << totalProfit << " - " << cut << " = " << totalProfit - cut << "\n";

    return 0;
}
