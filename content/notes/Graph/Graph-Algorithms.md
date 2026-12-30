# 📘 Graph Algorithms — Algorithms and Programs

> 🎯 After these notes you can code 22 graph algorithms: traversals, shortest paths, spanning trees, components, flows, matchings, postman and TSP.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Traversal: 1-5"] --> B["Shortest paths: 6-9"]
  A --> C["MST: 10-11"]
  A --> D["Order, SCC: 12-15"]
  B --> E["Flow, matching: 16-19"]
  D --> F["Postman, TSP, Prüfer: 20-22"]
```

## 🟡 TRAVERSAL & SEARCH

### 1. BFS (Breadth-First Search)

**Theory:** Level-by-level traversal using a queue. Visits all nodes at distance k before distance k+1. Guarantees shortest path in unweighted graphs. O(V+E).

```cpp
queue<int> q;
vector<bool> vis(n, false);
q.push(src); vis[src] = true;
while(!q.empty()) {
    int u = q.front(); q.pop();
    for(int v : adj[u])
        if(!vis[v]) { vis[v]=true; q.push(v); }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/01_bfs_breadth_first_search.cpp`

```cpp file="Graph/Exercises/01_bfs_breadth_first_search.cpp"
```

### 2. DFS (Depth-First Search)

**Theory:** Go as deep as possible before backtracking. Uses stack (implicit via recursion). Foundation for cycle detection, topological sort, SCCs, bridges. O(V+E).

```cpp
vector<bool> vis(n, false);
void dfs(int u) {
    vis[u] = true;
    for(int v : adj[u])
        if(!vis[v]) dfs(v);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/02_dfs_depth_first_search.cpp`

```cpp file="Graph/Exercises/02_dfs_depth_first_search.cpp"
```

### 3. Flood Fill Algorithm

**Theory:** DFS/BFS application on a grid. Starting from a cell, visit all connected cells with the same value/color. Used in paint bucket tools, island counting, connected component labeling.

```cpp
int dx[]={0,0,1,-1}, dy[]={1,-1,0,0};
void floodFill(int r, int c, int oldCol, int newCol) {
    if(r<0||r>=R||c<0||c>=C||grid[r][c]!=oldCol) return;
    grid[r][c] = newCol;
    for(int d=0;d<4;d++) floodFill(r+dx[d], c+dy[d], oldCol, newCol);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/03_flood_fill_algorithm.cpp`

```cpp file="Graph/Exercises/03_flood_fill_algorithm.cpp"
```

### 4. IDDFS (Iterative Deepening DFS)

**Theory:** Run DFS with increasing depth limits (0, 1, 2, ...) until goal found. Combines BFS's completeness + optimality with DFS's O(bd) space. Each level is explored multiple times but that's acceptable — total work is O(b^d).

```cpp
bool dls(int u, int target, int limit) {
    if(u == target) return true;
    if(limit == 0) return false;
    for(int v : adj[u])
        if(dls(v, target, limit-1)) return true;
    return false;
}
// Call: for(int d=0; ; d++) if(dls(src, tgt, d)) break;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/04_iddfs_iterative_deepening.cpp`

```cpp file="Graph/Exercises/04_iddfs_iterative_deepening.cpp"
```

### 5. A\* Search Algorithm 🔥

**Theory:** Informed search using heuristic h(n) = estimated cost to goal. Priority queue ordered by f(n) = g(n) + h(n) where g(n) = actual cost from start. Optimal if heuristic is admissible (never overestimates). Fastest pathfinding on grids/maps.

```cpp
// f = g + h (h = Manhattan/Euclidean distance) priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
greater<>> pq;
pq.push({h(src), 0, src}); // {f, g, node}
while(!pq.empty()) {
    auto [f, g, u] = pq.top(); pq.pop();
    for(auto [v, w] : adj[u])
        pq.push({g+w+h(v), g+w, v});
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/05_a_star_search_algorithm.cpp`

```cpp file="Graph/Exercises/05_a_star_search_algorithm.cpp"
```

#### 🎤 Interview Q&A

**❓ When does A* return an optimal path?**

A* expands the node with the smallest f = g + h, where g is the known cost and h the estimated rest. If h never overestimates the true rest, it is called admissible, and the result is optimal when nodes may be reopened. If h is also consistent, h(u) ≤ w(u, v) + h(v), every node is final at its first expansion, as in Dijkstra. With h = 0, A* is Dijkstra. On a grid with four directions I use the Manhattan distance, with eight directions the octile distance.

## 🟠 SHORTEST PATH

### 6. Dijkstra's Algorithm 🔥

**Theory:** Single-source shortest path for non-negative weights. Greedy: always relax the unvisited node with smallest distance. Uses a min-heap. O((V+E) log V). Fails with negative edges!

```cpp
vector<int> dist(n, INT_MAX);
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
dist[src]=0; pq.push({0, src});
while(!pq.empty()) {
    auto [d, u] = pq.top(); pq.pop();
    if(d > dist[u]) continue;
    for(auto [v, w] : adj[u])
        if(dist[u]+w < dist[v]) { dist[v]=dist[u]+w;
pq.push({dist[v],v}); }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/06_dijkstra_shortest_path.cpp`

```cpp file="Graph/Exercises/06_dijkstra_shortest_path.cpp"
```

### 7. Bellman-Ford Algorithm

**Theory:** Relax all edges V-1 times. Handles negative weights. Detects negative cycles (if relaxation possible after V-1 rounds → negative cycle exists). O(V·E). Slower than Dijkstra but more general.

```cpp
vector<int> dist(n, INT_MAX); dist[src]=0;
for(int i=0; i<n-1; i++)
    for(auto [u, v, w] : edges)
        if(dist[u]!=INT_MAX && dist[u]+w < dist[v])
            dist[v] = dist[u]+w;
// Check negative cycle:
for(auto [u,v,w] : edges)
    if(dist[u]+w < dist[v]) cout << "Negative cycle!";
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/07_bellman_ford_algorithm.cpp`

```cpp file="Graph/Exercises/07_bellman_ford_algorithm.cpp"
```

### 8. SPFA (Shortest Path Faster Algorithm)

**Theory:** Optimization of Bellman-Ford using a queue. Only relax edges of nodes whose distance was recently updated. Average O(E), worst O(VE). Not reliable for competitive programming (hackable) but fast in practice.

```cpp
queue<int> q; vector<bool> inQ(n,false);
vector<int> dist(n, INT_MAX); dist[src]=0;
q.push(src); inQ[src]=true;
while(!q.empty()) {
    int u=q.front(); q.pop(); inQ[u]=false;
    for(auto [v,w] : adj[u])
        if(dist[u]+w < dist[v]) {
            dist[v]=dist[u]+w;
            if(!inQ[v]) { q.push(v); inQ[v]=true; }
        }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/08_spfa_shortest_path_faster.cpp`

```cpp file="Graph/Exercises/08_spfa_shortest_path_faster.cpp"
```

#### 🎤 Interview Q&A

**❓ What is SPFA, and is it safe to use?**

It is Bellman-Ford with a queue: only nodes whose distance changed are processed again. On random graphs it is often close to O(E), but the worst case is still O(V·E), and test data against it is common in contests. So I use it only with negative edges, and Dijkstra otherwise. If a node enters the queue V times or more, there is a negative cycle.

### 9. Floyd-Warshall Algorithm

**Theory:** All-pairs shortest path using DP. dp[i][j] = shortest path from i to j. Try every node k as intermediate: dp[i][j] = min(dp[i][j], dp[i][k]+dp[k][j]). O(V³). Handles negative weights, detects negative cycles via diagonal.

```cpp
vector<vector<int>> dist(n, vector<int>(n, INF));
for(int i=0;i<n;i++) dist[i][i]=0;
// init edges
for(int k=0;k<n;k++)
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            dist[i][j] = min(dist[i][j], dist[i][k]+dist[k][j]);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/09_floyd_warshall_all_pairs.cpp`

```cpp file="Graph/Exercises/09_floyd_warshall_all_pairs.cpp"
```

## 🟢 MINIMUM SPANNING TREE

### 10. Prim's Algorithm

**Theory:** Greedy. Start from any node, always add the cheapest edge connecting visited set to unvisited set. Uses min-heap. O(E log V). Better for dense graphs.

```cpp
vector<int> key(n, INT_MAX); vector<bool> inMST(n,false);
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
key[0]=0; pq.push({0,0});
while(!pq.empty()) {
    auto [w, u] = pq.top(); pq.pop();
    if(inMST[u]) continue; inMST[u]=true;
    for(auto [v, wt] : adj[u])
        if(!inMST[v] && wt<key[v]) { key[v]=wt;
pq.push({wt,v}); }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/10_prim_mst_algorithm.cpp`

```cpp file="Graph/Exercises/10_prim_mst_algorithm.cpp"
```

### 11. Kruskal's Algorithm 🔥

**Theory:** Sort all edges by weight. Add edge to MST if it doesn't form a cycle — use DSU (Disjoint Set Union) to track components. O(E log E). Better for sparse graphs.

```cpp
sort(edges.begin(), edges.end()); // sort by weight
DSU dsu(n);
for(auto [w, u, v] : edges)
    if(dsu.find(u) != dsu.find(v)) {
        dsu.unite(u, v);
        mst_cost += w;
    }
// DSU: find with path compression, union by rank
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/11_kruskal_mst_algorithm.cpp`

```cpp file="Graph/Exercises/11_kruskal_mst_algorithm.cpp"
```

## 🔵 CONNECTIVITY & CYCLES

### 12. Topological Sort (DFS-based)

**Theory:** Linear ordering of vertices in a DAG such that for every directed edge u→v, u comes before v. DFS-based: push node to stack after visiting all its descendants. Reverse of finish times.

```cpp
vector<bool> vis(n,false); stack<int> st;
void topoSort(int u) {
    vis[u]=true;
    for(int v : adj[u]) if(!vis[v]) topoSort(v);
    st.push(u);
}
// call for all unvisited; pop stack for order
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/12_topological_sort_dfs.cpp`

```cpp file="Graph/Exercises/12_topological_sort_dfs.cpp"
```

### 13. Kahn's Algorithm (BFS Topological Sort)

**Theory:** Maintain in-degree of all nodes. Start with all nodes of in-degree 0 in queue. Remove node, reduce neighbor's in-degree; add to queue if it becomes 0. If output size < V → cycle exists!

```cpp
vector<int> indeg(n,0);
for(auto [u,v]:edges) indeg[v]++;
queue<int> q;
for(int i=0;i<n;i++) if(!indeg[i]) q.push(i);
while(!q.empty()){
    int u=q.front(); q.pop(); order.push_back(u);
    for(int v:adj[u]) if(--indeg[v]==0) q.push(v);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/13_kahn_topological_sort_bfs.cpp`

```cpp file="Graph/Exercises/13_kahn_topological_sort_bfs.cpp"
```

### 14. Kosaraju's Algorithm (SCC)

**Theory:** Double DFS. 1️⃣ Run DFS on original graph, push to stack by finish time. 2️⃣ Transpose the graph (reverse all edges). 3️⃣ Pop from stack, run DFS on transposed graph — each DFS tree = one SCC. O(V+E).

```cpp
// Pass 1: DFS on original, fill stack by finish time
// Pass 2: DFS on reversed graph in stack order
// Each DFS in pass 2 = one SCC
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/14_kosaraju_scc.cpp`

```cpp file="Graph/Exercises/14_kosaraju_scc.cpp"
```

### 15. Tarjan's Algorithm (SCC) 🔥

**Theory:** Single DFS. Maintain disc[] (discovery time) and low[] (lowest disc reachable). Use a stack. When low[u] == disc[u], u is root of an SCC — pop stack till u. O(V+E). Also finds bridges and articulation points.

```cpp
int timer=0;
vector<int> disc(n,-1), low(n), comp(n,-1);
stack<int> st; vector<bool> onStack(n,false);
void tarjan(int u){
    disc[u]=low[u]=timer++;
    st.push(u); onStack[u]=true;
    for(int v:adj[u]){
        if(disc[v]==-1){ tarjan(v); low[u]=min(low[u],low[v]); }
        else if(onStack[v]) low[u]=min(low[u],disc[v]);
    }
    if(low[u]==disc[u]){
        while(true){ int v=st.top();st.pop();onStack[v]=false;comp[v]=u;
if(v==u)break; }
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/15_tarjan_scc.cpp`

```cpp file="Graph/Exercises/15_tarjan_scc.cpp"
```

#### 🎤 Interview Q&A

**❓ Tarjan or Kosaraju for SCCs?**

Kosaraju runs one DFS to get the finishing order and a second DFS on the reversed graph in that order; it is easy to explain but needs the reversed graph and two passes. Tarjan needs one pass, a stack and low values, so it is faster and uses less memory, but the update rule is easier to get wrong: use disc of a neighbour only while it is on the stack. Both are O(V + E). Kosaraju finds components in topological order, Tarjan in reverse topological order.

## 🔴 MAXIMUM FLOW & MATCHING

### 16. Ford-Fulkerson Algorithm

**Theory:** General max-flow framework. Repeatedly find augmenting paths from source to sink in residual graph, push flow. Max flow = min cut (Max-Flow Min-Cut theorem). O(E · max\_flow). Can be slow/infinite with irrational capacities.

```cpp
// Residual graph: for each edge (u,v,cap), add reverse (v,u,0)
// Find any path s→t in residual (DFS/BFS), push bottleneck flow
// Repeat until no augmenting path
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/16_ford_fulkerson_max_flow.cpp`

```cpp file="Graph/Exercises/16_ford_fulkerson_max_flow.cpp"
```

### 17. Edmonds-Karp Algorithm

**Theory:** Ford-Fulkerson with BFS to find augmenting paths (always shortest augmenting path). O(VE²). Guaranteed polynomial time unlike generic Ford-Fulkerson.

```cpp
int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(),parent.end(),-1); parent[s]=s;
    queue<pair<int,int>> q; q.push({s, INT_MAX});
    while(!q.empty()){
        auto[u,flow]=q.front(); q.pop();
        for(int v:adj[u]) if(parent[v]==-1 && cap[u][v]>0){
            parent[v]=u; int new_flow=min(flow,cap[u][v]);
            if(v==t) return new_flow;
            q.push({v,new_flow});
        }
    }
    return 0;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/17_edmonds_karp_max_flow.cpp`

```cpp file="Graph/Exercises/17_edmonds_karp_max_flow.cpp"
```

### 18. Dinic's Algorithm 🔥

**Theory:** Advanced max-flow using layered graph (BFS) + blocking flow (DFS). Build level graph via BFS, then find blocking flow via DFS. Repeat. O(V²E) general, O(E√V) for unit capacity graphs. Far faster than Edmonds-Karp in practice.

```cpp
// 1. BFS to build level[] graph
// 2. DFS to find blocking flow using level graph
// 3. Repeat until t unreachable
bool bfs(int s, int t){ /* build level graph */ }
int dfs(int u, int t, int pushed){ /* find blocking flow */ }
int maxflow=0;
while(bfs(s,t)) {
    fill(iter.begin(),iter.end(),0);
    while(int f=dfs(s,t,INF)) maxflow+=f;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/18_dinic_max_flow.cpp`

```cpp file="Graph/Exercises/18_dinic_max_flow.cpp"
```

#### 🎤 Interview Q&A

**❓ Why is Dinic faster than Edmonds-Karp?**

Edmonds-Karp finds one shortest augmenting path per BFS, O(V·E²). Dinic runs one BFS to build a level graph and then sends a blocking flow with DFS, so many paths of the same length are used at once. The distance to the sink grows after each phase, so there are at most V phases, and with the current-edge pointer each needs O(V·E), in total O(V²·E). On graphs with unit capacities, such as bipartite matching, it is O(E·√V). The pointer that skips finished edges is essential; without it the bound is lost.

### 19. Hopcroft-Karp Algorithm

**Theory:** Max matching in bipartite graphs. Like Dinic's but specialized. BFS finds shortest augmenting paths, DFS augments along them. O(E√V). Much faster than repeated single-path augmentation for bipartite matching.

```cpp
// matchL[u] = match of left node u, matchR[v] = match of right node v
// BFS layers alternating unmatched left nodes
// DFS augments along layered paths
bool bfs(){ /* find layers of free left nodes */ }
bool dfs(int u){ /* augment along layer */ }
int matching=0;
while(bfs()) for(int u=0;u<L;u++) if(matchL[u]==-1 && dfs(u)) matching++;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/19_hopcroft_karp_bipartite_matching.cpp`

```cpp file="Graph/Exercises/19_hopcroft_karp_bipartite_matching.cpp"
```

#### 🎤 Interview Q&A

**❓ How is bipartite matching related to maximum flow and minimum vertex cover?**

Connect a source to all left nodes and all right nodes to a sink, with capacity 1 everywhere: the maximum flow is the maximum matching. By max-flow min-cut the minimum cut corresponds to a minimum vertex cover, so in bipartite graphs both have the same size (König's theorem), and the maximum independent set is V minus this number. Hopcroft-Karp finds many shortest augmenting paths per phase and needs O(√V) phases, so O(E·√V).

## 🟣 SPECIALIZED PROBLEMS

### 20. Chinese Postman Problem

**Theory:** Find shortest closed tour visiting every edge (Eulerian circuit). If graph already Eulerian (all even degrees) → just traverse. If not → find odd-degree vertices, add minimum weight perfect matching between them to make all degrees even. Then find Eulerian circuit. Combines matching + Euler tour.

```text
Steps:
1. Find all odd-degree vertices
2. Min weight perfect matching on them (add edges)
3. Now graph is Eulerian → find Euler circuit
Cost = sum of all edges + matching cost
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/20_chinese_postman_problem.cpp`

```cpp file="Graph/Exercises/20_chinese_postman_problem.cpp"
```

#### 🎤 Interview Q&A

**❓ Chinese postman versus travelling salesman: why is one easy and the other hard?**

The postman must use every edge at least once. If all degrees are even, an Euler circuit exists and its length is the sum of the edges. Otherwise the nodes of odd degree are paired by shortest paths with minimum total cost, and those paths are walked twice. A minimum matching is polynomial, and for up to about 20 odd nodes a bitmask DP is enough. The salesman must visit every node exactly once, and no such local condition as an even degree exists; the problem is NP-hard.

### 21. TSP — Held-Karp Algorithm

**Theory:** Travelling Salesman Problem — shortest closed tour visiting every vertex exactly once. NP-hard. Held-Karp uses bitmask DP: dp[mask][i] = min cost to visit nodes in mask, ending at node i. O(2^n · n²). Optimal but only feasible for n ≤ 20.

```cpp
// dp[mask][i] = min cost, visited set = mask, currently at i
vector<vector<int>> dp(1<<n, vector<int>(n, INF));
dp[1][0] = 0; // start at node 0
for(int mask=1; mask<(1<<n); mask++)
    for(int u=0; u<n; u++) if(mask>>u&1)
        for(int v=0; v<n; v++) if(!(mask>>v&1))
            dp[mask|(1<<v)][v] = min(dp[mask|(1<<v)][v], dp[mask][u]+dist[u][v]);
// Answer: min over all u of dp[(1<<n)-1][u] + dist[u][0]
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/21_tsp_held_karp_dp.cpp`

```cpp file="Graph/Exercises/21_tsp_held_karp_dp.cpp"
```

### 22. Prüfer Sequence Algorithm

**Theory:** Bijective encoding of labeled trees to sequences of length n-2.

- Tree → Prüfer: Repeatedly remove the leaf with smallest label, record its neighbor.
- Prüfer → Tree: The sequence encodes the tree uniquely.
- Proves Cayley's formula: there are n^(n-2) labeled trees on n nodes.

```cpp
// Tree to Prufer:
vector<int> prufer;
while(prufer.size() < n-2) {
    // find smallest leaf, append its neighbor, remove leaf
    int leaf = *leaves.begin(); leaves.erase(leaves.begin());
    prufer.push_back(parent[leaf]);
    // update degrees
}

// Prufer to Tree:
// degree[i] = count of i in sequence + 1
// repeatedly match smallest degree-1 node with sequence front
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Graph/Exercises/22_prufer_sequence_algorithm.cpp`

```cpp file="Graph/Exercises/22_prufer_sequence_algorithm.cpp"
```

## 🗺️ Quick Reference

| Category | Algorithms | Key Data Structure |
|---|---|---|
| 🟡 Traversal | BFS, DFS, FloodFill, IDDFS, A\* | Queue / Stack / PQ |
| 🟠 Shortest Path | Dijkstra, Bellman-Ford, SPFA, Floyd | Min-heap / DP table |
| 🟢 MST | Prim's, Kruskal's | Min-heap / DSU |
| 🔵 Connectivity | Topo Sort, Kahn's, Kosaraju, Tarjan | Stack / Queue / DFS |
| 🔴 Flow & Match | Ford-Fulkerson, Edmonds-Karp, Dinic's, Hopcroft-Karp | Residual Graph / BFS+DFS |
| 🟣 Specialized | Chinese Postman, TSP/Held-Karp, Prüfer | Bitmask DP / Matching |

## ⚡ Complexity Cheat Sheet

| Algorithm | Time | Space | Notes |
|---|---|---|---|
| BFS/DFS | O(V+E) | O(V) | Unweighted only (BFS for SP) |
| Dijkstra | O((V+E)logV) | O(V) | No negative edges |
| Bellman-Ford | O(VE) | O(V) | Negative edges ✅ |
| Floyd-Warshall | O(V³) | O(V²) | All-pairs |
| Prim's | O(E logV) | O(V) | Dense graphs |
| Kruskal's | O(E logE) | O(V) | Sparse graphs |
| Tarjan/Kosaraju | O(V+E) | O(V) | SCCs |
| Dinic's | O(V²E) | O(V+E) | Best max-flow |
| Hopcroft-Karp | O(E√V) | O(V) | Bipartite matching |
| Held-Karp (TSP) | O(2ⁿ·n²) | O(2ⁿ·n) | n ≤ 20 only |

