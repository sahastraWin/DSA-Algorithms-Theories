/*
=============================================================================
  SPFA — SHORTEST PATH FASTER ALGORITHM
=============================================================================
  Category      : Shortest Path
  Function      : Single-source shortest path, handles negative weights.
  Algorithm Type: Optimization of Bellman-Ford

  INTUITION:
  SPFA is Bellman-Ford with a QUEUE optimization:
  Only nodes whose distance was just updated are added to the queue,
  since only they can improve their neighbors.

  This avoids the O(V) scan of all edges in iterations where most
  distances haven't changed — in practice runs MUCH faster than BF.

  ALGORITHM:
    dist[src]=0, enqueue src
    while queue not empty:
      u = dequeue
      inQueue[u] = false
      for each neighbor v with edge (u,v,w):
        if dist[u] + w < dist[v]:
          dist[v] = dist[u] + w
          if !inQueue[v]: enqueue v, inQueue[v] = true

  NEGATIVE CYCLE DETECTION:
  Track how many times each node is enqueued.
  If any node is enqueued V or more times → negative cycle exists.

  WORST CASE: O(VE) same as Bellman-Ford, but average case is much faster.
  NOT recommended on adversarial test cases (can be hacked to O(VE)).

  0-BASED indexing.
  TC: O(kE) average, O(VE) worst
  SC: O(V)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

struct Graph {
    int n;
    vector<vector<pair<int,int>>> adj; // adj[u] = {weight, v}
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v, int w, bool directed = false) {
        adj[u].push_back({w, v});
        if (!directed) adj[v].push_back({w, u});
    }
};

// Basic SPFA
pair<vector<int>, bool> spfa(Graph& g, int src) {
    vector<int>  dist(g.n, INF);
    vector<bool> inQueue(g.n, false);
    vector<int>  count(g.n, 0); // enqueue count for neg-cycle detection
    dist[src] = 0;
    queue<int> q;
    q.push(src);
    inQueue[src] = true;
    count[src]   = 1;
    bool negCycle = false;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        inQueue[u] = false;
        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (!inQueue[v]) {
                    q.push(v);
                    inQueue[v] = true;
                    count[v]++;
                    if (count[v] >= g.n) { negCycle = true; break; }
                }
            }
        }
        if (negCycle) break;
    }
    return {dist, negCycle};
}

// SPFA with SLF (Shortest Label First) optimization
// If new node's dist < front of queue → push to FRONT instead of back
pair<vector<int>, bool> spfaSLF(Graph& g, int src) {
    vector<int>  dist(g.n, INF);
    vector<bool> inQueue(g.n, false);
    vector<int>  count(g.n, 0);
    dist[src] = 0;
    deque<int> dq;
    dq.push_back(src);
    inQueue[src] = true;
    count[src]   = 1;
    bool negCycle = false;

    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        inQueue[u] = false;
        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (!inQueue[v]) {
                    // SLF: put at front if smaller than current front
                    if (!dq.empty() && dist[v] < dist[dq.front()])
                        dq.push_front(v);
                    else
                        dq.push_back(v);
                    inQueue[v] = true;
                    count[v]++;
                    if (count[v] >= g.n) { negCycle = true; break; }
                }
            }
        }
        if (negCycle) break;
    }
    return {dist, negCycle};
}

// SPFA with path reconstruction
pair<vector<int>, vector<int>> spfaPath(Graph& g, int src) {
    vector<int>  dist(g.n, INF), parent(g.n, -1);
    vector<bool> inQueue(g.n, false);
    dist[src] = 0;
    queue<int> q; q.push(src); inQueue[src] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop(); inQueue[u] = false;
        for (auto [w, v] : g.adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v]   = dist[u] + w;
                parent[v] = u;
                if (!inQueue[v]) { q.push(v); inQueue[v] = true; }
            }
        }
    }
    return {dist, parent};
}

vector<int> getPath(vector<int>& parent, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    cout << "===== SPFA (0-based) =====\n";
    Graph g(5);
    g.addEdge(0,1,5,true); g.addEdge(0,2,2,true); g.addEdge(1,3,1,true);
    g.addEdge(2,1,-3,true); g.addEdge(2,3,8,true); g.addEdge(3,4,2,true);

    auto [dist, neg] = spfa(g, 0);
    cout << "Graph with negative edge (2→1, w=-3):\n";
    for (int i=0;i<5;i++) cout<<"  dist["<<i<<"] = "<<(dist[i]==INF?-1:dist[i])<<"\n";
    cout << "Negative cycle: " << (neg ? "YES" : "NO") << "\n";

    cout << "\n===== SPFA SLF Optimization =====\n";
    auto [distSLF, negSLF] = spfaSLF(g, 0);
    bool same = (dist == distSLF);
    cout << "SLF result same as basic SPFA: " << (same ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== Negative Cycle Detection =====\n";
    Graph gcycle(3);
    gcycle.addEdge(0,1,1,true); gcycle.addEdge(1,2,-3,true); gcycle.addEdge(2,0,1,true);
    auto [dc, nc] = spfa(gcycle, 0);
    cout << "Cycle (0→1=1, 1→2=-3, 2→0=1): neg-cycle=" << (nc ? "YES ✓" : "NO") << "\n";

    cout << "\n===== Path Reconstruction =====\n";
    Graph gp(5);
    gp.addEdge(0,1,4,true); gp.addEdge(0,2,1,true); gp.addEdge(2,1,2,true);
    gp.addEdge(1,3,1,true); gp.addEdge(2,3,5,true); gp.addEdge(3,4,3,true);
    auto [dp, parent] = spfaPath(gp, 0);
    for (int dst=1;dst<=4;dst++) {
        auto path = getPath(parent, dst);
        cout << "0→"<<dst<<" (cost="<<dp[dst]<<"): ";
        for (int i=0;i<(int)path.size();i++){if(i)cout<<"→";cout<<path[i];}
        cout<<"\n";
    }

    cout << "\n===== SPFA vs Bellman-Ford Comparison =====\n";
    cout << "Both handle negative weights; SPFA is faster in practice.\n";
    cout << "SPFA worst case = O(VE), average case = O(kE) where k is small.\n";
    cout << "Beware: SPFA can be hacked to O(VE) on adversarial inputs.\n";
    cout << "Use Dijkstra for non-negative weights (O((V+E) log V)).\n";

    cout << "\n===== Large Random Test =====\n";
    Graph big(100);
    srand(42);
    for (int i=0;i<200;i++) {
        int u=rand()%100, v=rand()%100, w=rand()%20;
        big.addEdge(u, v, w, true);
    }
    auto [bigDist, bigNeg] = spfa(big, 0);
    int reachable = 0;
    for (int i=0;i<100;i++) if (bigDist[i]!=INF) reachable++;
    cout << "100 nodes, 200 edges: " << reachable << " nodes reachable from 0\n";

    return 0;
}
