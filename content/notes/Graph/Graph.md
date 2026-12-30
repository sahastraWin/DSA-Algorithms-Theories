# 📘 Graphs — Complete Theory (12 Patterns)

> 🎯 After these notes you can model a problem as a graph, choose the right traversal or shortest-path algorithm from the wording, and explain cycles, SCCs, bridges, MST, flows and Euler paths.

> ⚠️ Corrected in this edition: The "cheapest route within K stops" trace was recalculated (answer 400 with one stop), and `INF` is now defined in the TSP program.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["1. Traversal"] --> B["2. DSU"]
  A --> C["3, 10. Shortest paths"]
  B --> D["4. MST"]
  A --> E["5-6. Topological order, cycles"]
  A --> F["7. Bipartite"]
  E --> G["8-9. SCC, bridges"]
  E --> H["11. Graph DP"]
  G --> I["12. Euler, flow"]
```

## PATTERN 1: Graph Representation & Traversal

### 1. INTUITION

A graph is a set of nodes (vertices) connected by edges. Before solving any graph problem, you must decide how to store it and how to traverse it.

**Three storage formats:**

| Format | Best For | Space |
|---|---|---|
| Adjacency List | Sparse graphs (most real problems) | O(V + E) |
| Adjacency Matrix | Dense graphs, quick edge lookup | O(V²) |
| Edge List | MST algorithms (Kruskal's) | O(E) |

**Golden Rule:** Competitive programming → almost always use adjacency list.

### 2. EXAMPLE

```text
Nodes: 0, 1, 2, 3, 4
Edges (undirected): 0-1, 0-2, 1-3, 2-3, 3-4

Visual:
    0
   / \
  1   2
   \ /
    3
    |
    4
```

**Adjacency List:**

```text
0 → [1, 2]
1 → [0, 3]
2 → [0, 3]
3 → [1, 2, 4]
4 → [3]
```

Adjacency Matrix (5×5):

```text
  0 1 2 3 4
0[0,1,1,0,0]
1[1,0,0,1,0]
2[1,0,0,1,0]
3[0,1,1,0,1]
4[0,0,0,1,0]
```

### 3. DFS — Theory

**Core idea:** Go as deep as possible before backtracking. Uses a stack (implicit via recursion, or explicit).

**DFS gives you:**

- Cycle detection
- Topological order
- Connected components
- Tree structure (DFS tree, back edges, cross edges)

DFS Tree Edge Types (directed graphs):

- Tree edge: Normal discovery edge
- Back edge: Points to ancestor → cycle exists
- Forward edge: Points to descendant (not tree edge)
- Cross edge: Points to unrelated node

### 4. BFS — Theory

**Core idea:** Explore level by level. Uses a queue.

**BFS gives you:**

- Shortest path in unweighted graphs
- Level/distance information
- Bipartite checking
- Multi-source shortest path

**Key invariant:** When a node is first dequeued, its distance is finalized (for unweighted graphs).

### 5. EDGE CASES

- Disconnected graph: Loop over all nodes, call BFS/DFS on unvisited ones
- Self-loop: Node 3→3, handle by checking neighbor != node if needed
- Parallel edges: Adjacency list handles naturally; matrix collapses them
- Empty graph: 0 nodes or 0 edges — always check n == 0

### 6. CODE

```cpp file="Graph/Theory/01_Graph_Representation_Traversal.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/01_Graph_Representation_Traversal.cpp`

### 🎤 Interview Q&A

**❓ How do you choose between BFS and DFS?**

Both visit every node and edge once, O(V + E). BFS explores by distance, so it gives shortest paths in unweighted graphs and is best when the answer is near the start. DFS follows one path to its end, so it fits cycle detection, topological order, components, bridges and all problems that need information from the subtree. BFS may hold a whole level in memory, DFS a whole path; on a deep graph recursive DFS can overflow the stack, so I use an explicit stack or BFS there.

**❓ Adjacency list or adjacency matrix?**

A list needs O(V + E) memory and lets me iterate over the neighbours of a node directly, so it is the default, since most graphs are sparse. A matrix needs O(V²) memory but tests an edge in O(1). It is useful for V up to about 2000, for dense graphs and for Floyd-Warshall. For Kruskal and Bellman-Ford a plain list of edges is enough.

## PATTERN 2: Connected Components & Union-Find (DSU)

### 1. INTUITION

**Problem:** Given a graph, find how many disconnected groups exist, or answer queries like *"Are nodes A and B in the same group?"*

**Two approaches:**
- **BFS/DFS:** Good for static graphs, gives you actual component membership
- **DSU (Disjoint Set Union):** Good for *dynamic* union queries, extremely fast

**DSU Core Idea:**
Every node points to a **representative (root)** of its set. To union two sets, make one root point to the other. Two nodes are connected iff they share the same root.

**Two critical optimizations:**
1. **Path Compression:** When finding root, make every node on the path point directly to root. Flattens the tree.
2. **Union by Rank:** Always attach smaller tree under larger tree. Prevents degeneration into a chain.

With both: nearly **O(1)** per operation (amortized O(α(n)), inverse Ackermann).

### 2. EXAMPLE

```text
Nodes: 0, 1, 2, 3, 4, 5
Operations: union(0,1), union(1,2), union(3,4)

After unions:
  Component 1: {0, 1, 2}   root = 0
  Component 2: {3, 4}       root = 3
  Component 3: {5}           root = 5

parent array: [0, 0, 0, 3, 3, 5]
rank array:   [2, 0, 0, 1, 0, 0]

find(2) → 2→0 → returns 0  (path compressed: parent[2]=0 already)
find(4) → 4→3 → returns 3
isSameSet(2, 4) → find(2)=0, find(4)=3 → false ✓
```

### 3. ALGORITHM

find(x):

1. If parent[x] == x, return x (x is root)
2. Else, recursively find root of parent[x]
3. Path compress: set parent[x] = root directly
4. Return root

union(x, y):

1. Find roots: rx = find(x), ry = find(y)
2. If rx == ry: already same set, return false
3. Union by rank: attach lower rank under higher rank
4. If equal rank, pick one and increment its rank

### 4. EDGE CASES

- Self-loop: union(x, x) → find(x) == find(x) → no-op, correct
- Already connected: union returns false, components count unchanged
- All isolated: n components initially
- Complete graph: 1 component after all unions

### 5. CODE

```cpp file="Graph/Theory/02_Connected_Components_Union_Find_DSU.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/02_Connected_Components_Union_Find_DSU.cpp`

### 🎤 Interview Q&A

**❓ Why is a DSU nearly O(1) per operation?**

Two improvements work together. Union by size or rank attaches the smaller tree to the larger one, so the height is at most log N. Path compression makes every visited node point directly to the root, so later finds are short. Together M operations cost O(M·α(N)), and the inverse Ackermann function α is below 5 for any realistic N. A DSU can only merge, not split. If edges are removed, I process the operations in reverse order or use a DSU with rollback.

## PATTERN 3: Shortest Path Algorithms

### 1. INTUITION

| Algorithm | Graph Type | Weights | Complexity |
|-----------|-----------|---------|------------|
| BFS | Unweighted | All = 1 | O(V+E) |
| Dijkstra | Weighted | Non-negative | O((V+E) log V) |
| Bellman-Ford | Weighted | Any (neg OK) | O(V·E) |
| Floyd-Warshall | Weighted | Any | O(V³) |
| 0-1 BFS | Weighted | Only 0 or 1 | O(V+E) |

**Key insight — Why Dijkstra fails with negative edges:** Dijkstra is greedy — once a node is "settled" (popped from min-heap), its distance is final. A negative edge discovered later could give a shorter path, violating this assumption.

**Dijkstra intuition:** Always expand the currently closest unvisited node. Like a wavefront expanding outward — closer nodes are always settled first.

**Bellman-Ford intuition:** Relax ALL edges V-1 times. After k iterations, shortest paths using at most k edges are correct. If distance still improves on the Vth pass → negative cycle.

**Floyd-Warshall intuition:** `dp[i][j][k]` = shortest path from i to j using only nodes {0..k} as intermediaries. For each new intermediate node k, check if going through k improves i→j.

**0-1 BFS intuition:** Use a **deque**. Weight-0 edges push to **front** (free move), weight-1 edges push to **back** (costs one step). Maintains the BFS level invariant.

### 2. EXAMPLE — Dijkstra

```text
Nodes: 0, 1, 2, 3, 4
Edges (directed, weighted):
  0→1 (w=4), 0→2 (w=1), 2→1 (w=2), 1→3 (w=1), 2→3 (w=5), 3→4 (w=3)

Visual:
   0 --4--> 1 --1--> 3 --3--> 4
   |        ^
   1        |
   ↓        2
   2 -------+
   |
   5
   ↓
   3

Start = 0:
Init:  dist = [0, ∞, ∞, ∞, ∞]
Heap:  [(0, node=0)]

Pop (0,0): relax 0→1(4), 0→2(1)
  dist = [0, 4, 1, ∞, ∞]
  Heap: [(1,2), (4,1)]

Pop (1,2): relax 2→1(1+2=3), 2→3(1+5=6)
  dist = [0, 3, 1, 6, ∞]   ← dist[1] updated 4→3
  Heap: [(3,1), (4,1-stale), (6,3)]

Pop (3,1): relax 1→3(3+1=4)
  dist = [0, 3, 1, 4, ∞]   ← dist[3] updated 6→4
  Heap: [(4,3), (4,1-stale), (6,3-stale)]

Pop (4,3): relax 3→4(4+3=7)
  dist = [0, 3, 1, 4, 7]
  Heap: [(4,1-stale), (6,3-stale), (7,4)]

Final dist: [0, 3, 1, 4, 7]
```

### 3. EDGE CASES

- Disconnected node: dist stays INT\_MAX/INF → check before using
- Self-loop: u→u with any weight — Dijkstra never improves dist[u] via itself
- Multiple edges u→v: All get relaxed; min naturally wins
- Negative cycle (Bellman-Ford): If V-th relaxation improves anything → cycle exists
- Source = destination: dist = 0 by initialization

### 4. CODE

```cpp file="Graph/Theory/03_Shortest_Path_Algorithms.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/03_Shortest_Path_Algorithms.cpp`

### 🎤 Interview Q&A

**❓ Give a decision rule for shortest-path algorithms.**

No weights: BFS, O(V + E). Weights 0 and 1: 0-1 BFS with a deque. Non-negative weights: Dijkstra, O(E log V). Negative edges: Bellman-Ford, O(V·E), which also detects negative cycles. All pairs with V ≤ 400 or 500: Floyd-Warshall, O(V³). A DAG: relax in topological order, O(V + E), even with negative weights. If there is a heuristic to a single target, A* can be faster than Dijkstra. I always ask about negative weights and the size of V and E first.

## PATTERN 4: Minimum Spanning Tree (MST)

### 1. INTUITION

**Problem:** Connect all n nodes with minimum total edge weight, using exactly n-1 edges, no cycles.

**MST properties:**
- Always has exactly **V-1 edges**
- **Cut property:** The minimum weight edge crossing any cut (partition of nodes) must be in the MST
- **Cycle property:** The maximum weight edge in any cycle is never in the MST

**Kruskal's:** Sort all edges by weight. Greedily add edges if they don't form a cycle (use DSU to check). O(E log E)

**Prim's:** Start from any node. Greedily add the cheapest edge connecting the current tree to a new node. O((V+E) log V) with priority queue.

**When to use which:**
- **Kruskal:** Sparse graphs (E ≈ V), easier to implement with edge list
- **Prim:** Dense graphs (E ≈ V²), faster with adjacency matrix O(V²)

### 2. EXAMPLE — Kruskal's

```text
Nodes: 0, 1, 2, 3, 4
Edges: 0-1(10), 0-2(6), 0-3(5), 1-3(15), 2-3(4), 3-4(8), 1-4(12)

Sorted edges: (2-3,4), (0-3,5), (0-2,6), (3-4,8), (0-1,10), (1-4,12), (1-3,15)

Step 1: Add (2-3, w=4)  → {2,3} united. MST cost=4
Step 2: Add (0-3, w=5)  → {0,2,3} united. MST cost=9
Step 3: Add (0-2, w=6)  → find(0)=find(2)? YES → SKIP (cycle!)
Step 4: Add (3-4, w=8)  → {0,2,3,4} united. MST cost=17
Step 5: Add (0-1, w=10) → {0,1,2,3,4} united. MST cost=27
All n-1=4 edges added → DONE

MST edges: (2-3), (0-3), (3-4), (0-1)  Total = 27
```

### 3. EDGE CASES

- Disconnected graph: MST doesn't exist (spanning forest instead). Track if all V nodes connected.
- Parallel edges: Fine — Kruskal will pick the minimum one (sorted order)
- Single node: MST cost = 0, 0 edges
- All same weights: Any spanning tree is an MST

### 4. CODE

```cpp file="Graph/Theory/04_Minimum_Spanning_Tree_MST.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/04_Minimum_Spanning_Tree_MST.cpp`

## PATTERN 5: Topological Sort & DAG Problems

### 1. INTUITION

**Topological sort:** Linear ordering of nodes in a **Directed Acyclic Graph (DAG)** such that for every edge u→v, u comes before v.

**Only exists for DAGs** — any cycle makes it impossible.

**Think of it as:** Task scheduling — if task A must happen before task B, A appears first.

**Two algorithms:**

**Kahn's (BFS-based):**
- Track **in-degree** of every node
- Start with all nodes of in-degree 0 (no prerequisites)
- Process them, reduce neighbors' in-degree, add new 0-in-degree nodes to queue
- If processed nodes < V → cycle detected

**DFS-based:**
- Do DFS, add node to result **after** all its descendants are processed
- Reverse the result at the end
- If back edge found during DFS → cycle

### 2. EXAMPLE

```text
Nodes: 0 (Math), 1 (Physics), 2 (CS), 3 (Algorithms), 4 (ML)
Directed edges (prerequisite → course):
  0→2, 0→3, 1→2, 2→4, 3→4

Visual:
  0 (Math) → 2 (CS) → 4 (ML)
           ↗        ↗
  1 (Phy) →  3 (Algo)
  0 (Math) ↗

In-degrees: [0, 0, 2, 1, 2]
Queue starts with: [0, 1]  ← in-degree 0

Process 0: reduce in-degree of 2,3 → [0,0,1,0,2]. Add 3 to queue.
Process 1: reduce in-degree of 2 → [0,0,0,0,2]. Add 2 to queue.
Process 3: reduce in-degree of 4 → [0,0,0,0,1].
Process 2: reduce in-degree of 4 → [0,0,0,0,0]. Add 4 to queue.
Process 4: done.

Topological order: [0, 1, 3, 2, 4]  ✓ (or [1, 0, 2, 3, 4] etc.)
```

### 3. EDGE CASES

- Cycle in graph: Kahn's → processed count < n. DFS → back edge found.
- Multiple valid orders: Any valid topological order is acceptable unless problem specifies lexicographic order (use set instead of queue)
- Disconnected DAG: Both algorithms handle naturally
- Single node: Trivial — just that node

### 4. CODE

```cpp file="Graph/Theory/05_Topological_Sort_DAG_Problems.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/05_Topological_Sort_DAG_Problems.cpp`

### 📊 Diagram

➕ Kahn's algorithm in one picture:

```mermaid
flowchart LR
  A["compute in-degrees"] --> B["queue all nodes with 0"]
  B --> C["pop u, add to order"]
  C --> D["decrease in-degree of neighbours"]
  D --> E{"became 0?"}
  E -->|"yes"| B
  E -->|"no"| C
```

### 🎤 Interview Q&A

**❓ How do you know that a topological order exists, and is it unique?**

It exists exactly when the directed graph has no cycle. In Kahn's algorithm a cycle shows up because its nodes never reach in-degree 0, so the order contains fewer than V nodes. The order is unique if the queue never holds more than one node, which means that consecutive nodes in the order are always connected by an edge. If the smallest order in alphabetical sense is required, I replace the queue by a min-heap.

## PATTERN 6: Cycle Detection

### 1. INTUITION

**Undirected graph cycle:**
A cycle exists if DFS finds an edge to an already-visited node (that isn't the parent). Or equivalently, DSU finds a union between two nodes already in the same set.

**Directed graph cycle:**
An edge to a node **currently in the DFS stack** (gray node) indicates a back edge → cycle. An edge to a **completed** node (black) is a cross/forward edge → no cycle.

**The key distinction:**
In undirected graphs, every edge is seen twice (u→v and v→u), so we must ignore the edge back to our direct parent. In directed graphs, each edge has one direction, so gray = in-stack = cycle.

**Color coding for directed graphs:**
- **White (0):** Unvisited
- **Gray (1):** Currently in DFS stack (being processed)
- **Black (2):** Fully processed, all descendants explored

### 2. EXAMPLE

```text
DIRECTED (has cycle):
Nodes: 0, 1, 2, 3
Edges: 0→1, 1→2, 2→3, 3→1  ← cycle: 1→2→3→1

DFS from 0:
  Visit 0 (gray), go to 1
  Visit 1 (gray), go to 2
  Visit 2 (gray), go to 3
  Visit 3 (gray), go to 1
  1 is GRAY → back edge found → CYCLE DETECTED ✓

UNDIRECTED (has cycle):
Nodes: 0, 1, 2, 3
Edges: 0-1, 1-2, 2-3, 3-1

DFS from 0 (parent tracking):
  Visit 0 (par=-1), go to 1
  Visit 1 (par=0), go to 2
  Visit 2 (par=1), go to 3
  Visit 3 (par=2), go to 1
  1 is visited AND 1 ≠ parent(2) → CYCLE DETECTED ✓
```

### 3. EDGE CASES

- Self-loop: Node with edge to itself → cycle. Handle by checking neighbor != node
- Parallel edges (undirected): Two edges between u-v. If storing parent as int, revisiting u from v looks like cycle but isn't. Fix: store parent edge index, not parent node.
- Disconnected graph: Loop over all unvisited nodes
- DAG: No cycle by definition; DFS coloring confirms this

### 4. CODE

```cpp file="Graph/Theory/06_Cycle_Detection.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/06_Cycle_Detection.cpp`

### 🎤 Interview Q&A

**❓ Why does cycle detection differ between directed and undirected graphs?**

In an undirected graph, reaching a visited node that is not the parent means a cycle. In a directed graph that is not enough: two paths can lead to the same finished node, as in a diamond, without a cycle. There we need three colours: white, not visited; grey, on the current path; black, finished. Only an edge to a grey node closes a cycle. With multiple edges in undirected graphs, compare the edge id and not the parent node.

## PATTERN 7: Bipartite Graphs & 2-Coloring

### 1. INTUITION

**Bipartite graph:** Nodes can be split into two groups (A and B) such that every edge goes between groups — **no edge within the same group**.

**Key theorem:** A graph is bipartite **if and only if it contains no odd-length cycle**.

**2-coloring approach:** Try to color every node with one of two colors such that adjacent nodes always have different colors. If you ever need to give two adjacent nodes the same color → not bipartite.

**Applications:**
- Scheduling (students/exams, workers/shifts)
- Matching problems (job assignments, stable matching)
- Conflict detection ("are these two people on the same team?")
- Any problem asking "can we divide into 2 groups with no internal conflict?"

### 2. EXAMPLE

```text
Bipartite Example:
Nodes: 0, 1, 2, 3
Edges: 0-1, 0-3, 1-2, 2-3

Visual:
  0 --- 1
  |     |
  3 --- 2

BFS from 0:
  color[0] = 0
  Process 0: color neighbors 1,3 with color 1
  Process 1: color neighbor 2 with color 0
  Process 3: color neighbor 2 with color 0
  color[2] already = 0, matches required color 0 ✓

Groups: A={0,2}, B={1,3}  → Bipartite ✓

Non-Bipartite (odd cycle):
Nodes: 0, 1, 2
Edges: 0-1, 1-2, 0-2  (triangle)

BFS from 0:
  color[0] = 0
  Process 0: color 1→1, color 2→1
  Process 1: try to color 2→0, but color[2]=1 ≠ 0 → CONFLICT → Not Bipartite ✓
```

### 3. EDGE CASES

- Disconnected graph: Check each component separately
- Single node: Bipartite (trivially)
- Self-loop: Immediately not bipartite (node must differ from itself)
- Even cycle: Always bipartite
- Odd cycle: Never bipartite

### 4. CODE

```cpp file="Graph/Theory/07_Bipartite_Graphs_2_Coloring.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/07_Bipartite_Graphs_2_Coloring.cpp`

## PATTERN 8: Strongly Connected Components (SCC)

### 1. INTUITION

**SCC:** A maximal set of nodes in a **directed** graph where every node is reachable from every other node.

**Why useful:**
- Condense a complex directed graph into a DAG of SCCs
- Solve 2-SAT (each variable + its negation form SCC structure)
- Dependency analysis, compiler optimization

**Kosaraju's Algorithm (2-pass DFS):**
1. Run DFS on original graph, record **finish times** (push to stack when done)
2. **Transpose** the graph (reverse all edges)
3. Process nodes in **decreasing finish time** order, run DFS on transposed graph
4. Each DFS tree in step 3 = one SCC

**Intuition behind Kosaraju's:** If u can reach v and v can reach u, they're in same SCC. Finish time ordering ensures we start each DFS from the "root" of an SCC in the transposed graph.

**Tarjan's Algorithm (1-pass DFS):**
Uses `disc[]` (discovery time) and `low[]` (lowest discovery time reachable). An SCC root is a node where `low[node] == disc[node]`. Maintains a stack of current DFS path.

**Tarjan's is generally preferred** in competitive programming (single pass, no graph transposition needed).

### 2. EXAMPLE — Tarjan's

```text
Nodes: 0, 1, 2, 3, 4, 5
Directed edges: 0→1, 1→2, 2→0, 1→3, 3→4, 4→5, 5→3

Visual:
  0 → 1 → 3 → 4
  ↑   ↓       ↓
  2 ←-+   5 ←-+
           ↑
           3

SCC 1: {0, 1, 2}  (0→1→2→0 cycle)
SCC 2: {3, 4, 5}  (3→4→5→3 cycle)

Condensed DAG:
  SCC{0,1,2} → SCC{3,4,5}
```

### 3. EDGE CASES

- Single node (no edges): It's its own SCC
- Tree (no back edges): Every node is its own SCC
- Complete directed graph: All nodes form one SCC
- Self-loop: Node with self-loop is its own SCC

### 4. CODE

```cpp file="Graph/Theory/08_Strongly_Connected_Components_SCC.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/08_Strongly_Connected_Components_SCC.cpp`

### 🎤 Interview Q&A

**❓ Explain Tarjan's SCC algorithm in a few sentences.**

One DFS assigns discovery times. low[v] is the smallest discovery time reachable from v's subtree with tree edges and edges to nodes that are still on the stack. Nodes stay on the stack until their component is complete. When low[v] equals disc[v], v is the first visited node of its component, so everything above v on the stack belongs to it and is popped. It runs in O(V + E). Components come out in reverse topological order of the condensed graph, which is useful for DP or 2-SAT.

## PATTERN 9: Bridges & Articulation Points

### 1. INTUITION

**Bridge:** An edge whose removal increases the number of connected components. Critical connection in a network.

**Articulation Point:** A node whose removal increases the number of connected components. Single point of failure.

**Algorithm (Tarjan-based):**
- During DFS, track `disc[v]` (discovery time) and `low[v]` (lowest disc reachable without using parent edge)
- `low[v]` updates:
  - From tree children: `low[u] = min(low[u], low[v])`
  - From back edges: `low[u] = min(low[u], disc[v])`

**Bridge condition:** Edge u→v is a bridge if `low[v] > disc[u]`
(v cannot reach u or anything above u without using the edge u-v)

**Articulation point conditions:**
- Root of DFS tree with ≥ 2 children → removing it disconnects those subtrees
- Non-root node u: has a child v where `low[v] >= disc[u]` → v cannot bypass u

### 2. EXAMPLE

```text
Nodes: 0, 1, 2, 3, 4
Undirected edges: 0-1, 1-2, 2-0, 1-3, 3-4

Visual:
    0
   / \
  1   2
  |\
  3 +--> (back edge 2→0)
  |
  4

DFS from 0:
  disc: [0, 1, 2, 3, 4]
  low:  [0, 0, 0, 3, 4]
  (low[2]=0 because 2→0 back edge, low[1]=0 inherited from low[2])

Bridges: edge(1,3) → low[3]=3 > disc[1]=1 ✓
         edge(3,4) → low[4]=4 > disc[3]=3 ✓

Articulation Points:
  Node 1: child 3 has low[3]=3 >= disc[1]=1 → AP ✓
  Node 3: child 4 has low[4]=4 >= disc[3]=3 → AP ✓
```

### 3. EDGE CASES

- Parallel edges (multigraph): u-v exists twice; traversing back to u via second edge is NOT a back edge. Fix: track parent edge index, not parent node.
- Root node: Special case for AP — root is AP iff it has ≥ 2 DFS children
- Single edge graph: That edge is a bridge; neither endpoint is an AP (unless they're the only nodes)
- Complete graph: No bridges, no articulation points

### 4. CODE

```cpp file="Graph/Theory/09_Bridges_Articulation_Points.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/09_Bridges_Articulation_Points.cpp`

### 🎤 Interview Q&A

**❓ What is the difference between the bridge and articulation point conditions?**

An edge u–v, with v the child, is a bridge if low[v] > disc[u]: the subtree of v cannot reach u or anything above it in another way. A node u is an articulation point if it has a child v with low[v] ≥ disc[u]; equality is enough, because reaching u itself does not help when u is removed. The root is special: it is an articulation point exactly when it has at least two DFS children.

## PATTERN 10: Advanced Shortest Path (Dijkstra Variants)

### 1. INTUITION

Real problems often add **constraints** on top of basic shortest path:

| Variant | Extra Constraint | Technique |
|---------|-----------------|-----------|
| Multi-source BFS | Multiple starting points | Initialize all sources in queue |
| Dijkstra + state | Extra state (stops, fuel, etc.) | `dist[node][state]` |
| 0-1 BFS | Weights are only 0 or 1 | Deque |
| K stops Dijkstra | At most K intermediate nodes | `dist[node][stops]` |
| Bidirectional Dijkstra | Find path between two nodes faster | Run from both ends |

**State-space Dijkstra:** The key insight is to **expand the state space**. Instead of `dist[node]`, use `dist[node][extra_state]`. This transforms constrained shortest path into a regular shortest path on a larger graph.

**Multi-source BFS:** When you have multiple "sources" that all start simultaneously (e.g., multiple fires starting at once, multiple treasure chests). Initialize all source nodes with distance 0 and push them all into the queue/heap before starting.

### 2. EXAMPLE — State Dijkstra (K Stops)

```text
Cheapest Flights Within K Stops
Nodes: 0, 1, 2, 3
Edges: 0→1(100), 0→2(500), 1→2(100), 1→3(300), 2→3(100)
src=0, dst=3, maxStops=1

State: (cost, node, stopsUsed)
dist[node][stops] = min cost to reach node using 'stops' intermediate hops

Init: dist[0][0] = 0, push (0, 0, 0)

Pop (0, node=0, stops=0):
  → 0→1(100): dist[1][1] = 100, push (100, 1, 1)
  → 0→2(500): dist[2][1] = 500, push (500, 2, 1)

maxStops = 1 means one intermediate node, so a path may use at most 2 edges.
Therefore a state may still take an edge when stops <= maxStops.

Pop (100, node=1, stops=1):      (1 edge used so far)
  → 1→2(100+100=200): dist[2][2] = 200, push (200, 2, 2)
  → 1→3(100+300=400): dist[3][2] = 400, push (400, 3, 2)

Pop (200, node=2, stops=2):
  2 edges already used → cannot continue

Pop (400, node=3, stops=2):
  node 3 is the destination → answer = 400

Path: 0→1→3, cost 400, one intermediate stop (node 1) ✓
The cheaper path 0→1→2→3 (cost 300) needs 2 stops, so it is not allowed.
```

### 3. CODE

```cpp file="Graph/Theory/10_Advanced_Shortest_Path_Dijkstra_Variants.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/10_Advanced_Shortest_Path_Dijkstra_Variants.cpp`

## PATTERN 11: Graph DP

### 1. INTUITION

Graph DP combines **graph structure** with **dynamic programming**. The graph structure gives you an ordering or subproblem decomposition; DP fills in optimal values.

**Three main flavors:**

**DP on DAG:** Natural fit — topological order gives dependency order. No cycles means no circular dependencies.

**DP on Trees:** Trees are DAGs (rooted). Process bottom-up (leaves → root) or use re-rooting technique for all-root queries.

**DP on General Graphs:** Requires memoization + cycle handling. Often requires SCC condensation first (convert to DAG).

**Key patterns:**
- `dp[node]` = answer for subtree rooted at node
- `dp[node][state]` = answer at node with extra constraint
- Process in topological / post-order

### 2. EXAMPLE — Longest Increasing Path in Matrix

```text
Grid:
  9 9 4
  6 6 8
  2 1 1

Treat as DAG: edge from cell A to cell B if B is adjacent and B > A
dp[r][c] = length of longest increasing path starting at (r,c)

dp[2][1] = 1 (value=1, no smaller neighbors)
dp[2][2] = 1 (value=1, no smaller neighbors)
dp[2][0] = 1 (value=2, no path)
dp[1][0] = 2 (value=6, can go to 9→9: dp[1][0]=1+max(dp[0][0])=1+1=2)
...

Answer = max of all dp[r][c]
```

### 3. CODE

```cpp file="Graph/Theory/11_Graph_DP.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/11_Graph_DP.cpp`

## PATTERN 12: Advanced Graph Techniques

### 1. EULER PATH / CIRCUIT

**Euler Circuit:** Visit every edge exactly once and return to start. Euler Path: Visit every edge exactly once (start ≠ end allowed).

**Existence conditions (undirected):**

- Euler Circuit: All vertices have even degree (and graph is connected)
- Euler Path: Exactly 2 vertices have odd degree (those are start/end)

**Existence conditions (directed):**

- Euler Circuit: Every vertex has in-degree == out-degree
- Euler Path: Exactly one vertex with out - in = 1 (start), one with in - out = 1 (end)

Hierholzer's Algorithm: Start from valid node, keep walking edges (mark used), when stuck at a dead-end with remaining edges somewhere → splice in a detour from that node.

### 2. CODE

```cpp file="Graph/Theory/12_Advanced_Graph_Techniques.cpp"
```

> 📁 Runnable file: `DSA Patterns/Graph/Theory/12_Advanced_Graph_Techniques.cpp`

## QUICK REFERENCE: Pattern Recognition Cheat Sheet

```text
TRIGGER PHRASE                          → ALGORITHM
─────────────────────────────────────────────────────
"minimum steps" + unweighted            → BFS
"minimum cost" + non-neg weights        → Dijkstra
"minimum cost" + negative weights       → Bellman-Ford
"all pairs shortest"                    → Floyd-Warshall
"edges weight 0 or 1"                   → 0-1 BFS (deque)
"connect all nodes cheaply"             → MST (Kruskal/Prim)
"order tasks / prerequisites"           → Topological Sort (Kahn's)
"detect cycle in directed"              → DFS 3-coloring
"detect cycle in undirected"            → DFS parent-check / DSU
"number of islands / groups"            → BFS/DFS components / DSU
"critical connection / bridge"          → Tarjan's Bridges
"removal disconnects graph"             → Articulation Points
"every node reachable from every other" → SCC (Tarjan's)
"2-colorable / no conflict groups"      → Bipartite BFS "traverse every edge exactly once"      → Euler Path (Hierholzer)
"visit all nodes min cost"              → TSP (Bitmask DP)
"maximum flow / min cut"                → Max Flow (Edmonds-Karp)
"assignment problem"                    → Bipartite Matching
"multiple sources simultaneously"       → Multi-source BFS
"shortest path with K stops"            → Dijkstra + state space
```

## DECISION FLOWCHART

```text
Is graph WEIGHTED?
├── NO  → BFS (shortest path) / DFS (connectivity)
└── YES → Negative weights?
          ├── YES → Bellman-Ford (single src)
          │         Floyd-Warshall (all pairs)
          └── NO  → Dijkstra (single src)
                    Floyd-Warshall (all pairs)
                    0-1 BFS (if weights only 0 or 1)

Is graph DIRECTED?
├── YES → Need ordering?          → Topological Sort (Kahn's)
│         Detect cycles?          → DFS 3-coloring
│         Find SCCs?              → Tarjan's / Kosaraju's
│         Maximum flow?           → Edmonds-Karp
└── NO  → Find components?        → DSU / BFS
          Critical edges/nodes?  → Bridges & APs (Tarjan)
          2-colorable?            → Bipartite BFS
          Connect all cheaply?    → MST (Kruskal / Prim)
          Every edge once?        → Euler Path (Hierholzer)

Has EXTRA CONSTRAINTS?
├── K stops / limited moves       → State-space Dijkstra ├── Visit all nodes               → Bitmask DP (TSP)
├── Tree structure                → Tree DP
└── DAG + optimization            → DP on DAG (topo order)
```

Graph theory is a massive field, especially when you're diving into competitive programming and placement prep. To help you organize these, I’ve categorized the essential terms into structural properties, traversal types, and special graph types.

### 1. Traversal & Path Terms

These terms describe how you "move" through a graph and the specific constraints on those movements.

- Walk: A sequence of vertices and edges where you can repeat both.
- Path: A walk where no vertices (and thus no edges) are repeated.
- Circuit: A walk that starts and ends at the same vertex.
- Cycle: A circuit where no vertices are repeated except for the start/end.
- Eulerian Path: A path that visits every edge exactly once.
- Eulerian Circuit: A cycle that visits every edge exactly once.
- Hamiltonian Path: A path that visits every vertex exactly once.
- Hamiltonian Cycle: A cycle that visits every vertex exactly once.

### 2. Special Graph Types

Beyond Bipartite graphs, these are the common structures you'll encounter in DSA problems.

- Complete Graph (): A graph where every pair of distinct vertices is connected by a unique edge.
- Directed Acyclic Graph (DAG): A directed graph with no cycles; essential for problems involving topological sorting.
- Planar Graph: A graph that can be drawn in a plane without any edges crossing each other.
- Tree: A connected graph with no cycles.
- Forest: A collection of disjoint trees (an acyclic graph that isn't necessarily connected).
- Tournament Graph: A directed graph formed by assigning a direction for each edge in an undirected complete graph.

### 3. Connectivity & Components

These terms help define how "reachable" parts of the graph are from one another.

- Connected Component: A subgraph in which any two vertices are connected to each other by paths.
- Strongly Connected Component (SCC): In a directed graph, a maximal subgraph where every vertex is reachable from every other vertex.
- Articulation Point (Cut Vertex): A vertex which, if removed, increases the number of connected components.
- Bridge (Cut Edge): An edge which, if removed, increases the number of connected components.
- Biconnected Component: A maximal subgraph such that any two vertices can be connected by at least two vertex-disjoint paths.

### 4. Advanced Structural Terms

For higher-level competitive programming, these properties often define the constraints of the problem.

- Clique: A subset of vertices where every two distinct vertices are adjacent (a complete subgraph).
- Independent Set: A set of vertices where no two vertices are adjacent. (Note: A Bipartite graph is a graph whose vertices can be divided into two independent sets).
- Matching: A set of edges without common vertices.
- Degree (Valency): The number of edges incident to a vertex. In directed graphs, we split this into In-degree and Out-degree.
- Eccentricity: The maximum distance from a vertex to any other vertex in the graph.
- Radius and Diameter: The minimum and maximum eccentricity in the graph, respectively.

### Quick Reference Table

| Term | Focus | Key Constraint |
|---|---|---|
| Bipartite | Vertices | Two sets, no edges within a set. |
| Eulerian | Edges | Use every edge exactly once. |
| Hamiltonian | Vertices | Use every vertex exactly once. |
| Planar | Layout | No edges cross. |
| Acyclic | Structure | No cycles allowed. |

## ⚡ Cheat Sheet

| Problem | Algorithm | Time |
|---|---|---|
| Shortest path, no weights | BFS | O(V + E) |
| Shortest path, non-negative | Dijkstra | O(E log V) |
| Negative edges | Bellman-Ford | O(V·E) |
| All pairs | Floyd-Warshall | O(V³) |
| Minimum spanning tree | Kruskal / Prim | O(E log V) |
| Ordering with dependencies | Kahn / DFS | O(V + E) |
| Components that merge | DSU | O(α(N)) per operation |
| Strong components | Tarjan / Kosaraju | O(V + E) |
| Bridges, cut nodes | DFS with low values | O(V + E) |
| Two groups | BFS colouring | O(V + E) |
| Use every edge once | Hierholzer | O(V + E) |

> 🔑 First decide: directed? weighted? negative? cyclic? disconnected? Then choose the algorithm.
