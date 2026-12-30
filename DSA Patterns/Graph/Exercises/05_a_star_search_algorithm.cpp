/*
=============================================================================
  A* SEARCH ALGORITHM
=============================================================================
  Category      : Traversal & Search
  Function      : Optimal pathfinding on weighted graphs/grids using heuristics.
  Algorithm Type: Informed Search (Heuristic)

  INTUITION:
  Dijkstra explores all reachable nodes by cost. A* GUIDES the search
  toward the goal using a HEURISTIC estimate h(n) = estimated cost to goal.

  f(n) = g(n) + h(n)
    g(n) = actual cost from start to n
    h(n) = heuristic estimate from n to goal
    f(n) = estimated total cost through n

  Always expand the node with the LOWEST f(n) (min-heap by f).

  HEURISTIC REQUIREMENTS:
    Admissible: h(n) ≤ actual cost  → guarantees optimal path
    Consistent: h(n) ≤ cost(n,m) + h(m) for all edges → no reopening

  COMMON HEURISTICS:
    Grid (4-way):  Manhattan distance |dx| + |dy|
    Grid (8-way):  Chebyshev distance max(|dx|, |dy|)
    Euclidean:     sqrt(dx² + dy²)

  A* is optimal and complete if h is admissible.
  Dijkstra = A* with h(n) = 0.

  0-BASED grid indexing.
  TC: O(E log V) in worst case — often much faster in practice
  SC: O(V)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ---- A* on a 2D Grid ----
struct Cell {
    int r, c;
    bool operator==(const Cell& o) const { return r==o.r && c==o.c; }
};

struct AStarGrid {
    vector<vector<int>> grid; // 0=open, 1=wall
    int R, C;
    int dr[4] = {1,-1,0,0};
    int dc[4] = {0,0,1,-1};
    int dw[4] = {1,1,1,1}; // uniform cost

    AStarGrid(vector<vector<int>>& g) : grid(g), R(g.size()), C(g[0].size()) {}

    // Manhattan distance heuristic (admissible for 4-way movement)
    int heuristic(int r, int c, int gr, int gc) {
        return abs(r-gr) + abs(c-gc);
    }

    // Returns path as list of (row,col) from start to goal, or empty if none
    vector<pair<int,int>> findPath(int sr, int sc, int gr, int gc) {
        if (grid[sr][sc] || grid[gr][gc]) return {};
        auto idx = [&](int r, int c){ return r*C + c; };
        int n = R * C;
        vector<int>  gCost(n, INT_MAX), parent(n, -1);
        vector<bool> closed(n, false);
        // {f, r, c}
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
        gCost[idx(sr,sc)] = 0;
        pq.push({heuristic(sr,sc,gr,gc), sr, sc});

        while (!pq.empty()) {
            auto [f, r, c] = pq.top(); pq.pop();
            int u = idx(r,c);
            if (closed[u]) continue;
            closed[u] = true;
            if (r==gr && c==gc) {
                // Reconstruct path
                vector<pair<int,int>> path;
                for (int cur = u; cur != -1; cur = parent[cur])
                    path.push_back({cur/C, cur%C});
                reverse(path.begin(), path.end());
                return path;
            }
            for (int d = 0; d < 4; d++) {
                int nr = r+dr[d], nc = c+dc[d];
                if (nr<0||nr>=R||nc<0||nc>=C||grid[nr][nc]) continue;
                int v = idx(nr,nc);
                int newG = gCost[u] + dw[d];
                if (newG < gCost[v]) {
                    gCost[v] = newG;
                    parent[v] = u;
                    pq.push({newG + heuristic(nr,nc,gr,gc), nr, nc});
                }
            }
        }
        return {};
    }
};

// ---- A* on a General Weighted Graph ----
struct AStarGraph {
    int n;
    vector<vector<pair<int,int>>> adj; // adj[u] = {weight, v}
    vector<int> hVal; // precomputed heuristic per node

    AStarGraph(int n, vector<int> h) : n(n), adj(n), hVal(h) {}

    void addEdge(int u, int v, int w, bool directed = false) {
        adj[u].push_back({w, v});
        if (!directed) adj[v].push_back({w, u});
    }

    vector<int> findPath(int src, int goal) {
        vector<int>  gCost(n, INT_MAX), parent(n, -1);
        vector<bool> closed(n, false);
        gCost[src] = 0;
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.push({hVal[src], src});

        while (!pq.empty()) {
            auto [f, u] = pq.top(); pq.pop();
            if (closed[u]) continue;
            closed[u] = true;
            if (u == goal) {
                vector<int> path;
                for (int v = u; v != -1; v = parent[v]) path.push_back(v);
                reverse(path.begin(), path.end());
                return path;
            }
            for (auto [w, v] : adj[u]) {
                int newG = gCost[u] + w;
                if (newG < gCost[v]) {
                    gCost[v] = newG;
                    parent[v] = u;
                    pq.push({newG + hVal[v], v});
                }
            }
        }
        return {};
    }
};

void printGrid(vector<vector<int>>& g) {
    for (auto& row : g) { for (int x : row) cout << (x ? "#" : "."); cout << "\n"; }
}

int main() {
    cout << "===== A* Grid Pathfinding (0-based) =====\n";
    vector<vector<int>> maze = {
        {0,0,0,0,0},
        {0,1,1,1,0},
        {0,0,0,1,0},
        {1,1,0,1,0},
        {0,0,0,0,0}
    };
    cout << "Maze (. = open, # = wall):\n"; printGrid(maze);

    AStarGrid astar(maze);
    auto path = astar.findPath(0, 0, 4, 4);
    cout << "\nPath (0,0)→(4,4) [length=" << path.size()-1 << " steps]:\n";

    // Show path on grid
    vector<vector<char>> display(5, vector<char>(5, '.'));
    for (auto& [r,c] : path) display[r][c] = '*';
    display[0][0]='S'; display[4][4]='G';
    for (int r=0;r<5;r++){for(int c=0;c<5;c++) cout<<(maze[r][c]?'#':display[r][c]);cout<<"\n";}

    cout << "\nPath coordinates: ";
    for (auto& [r,c] : path) cout << "(" << r << "," << c << ") ";
    cout << "\n";

    cout << "\n===== A* vs Dijkstra Node Expansion =====\n";
    // A* expands fewer nodes because heuristic guides it toward goal
    vector<vector<int>> openMaze(6, vector<int>(6, 0));
    AStarGrid astar2(openMaze);
    auto path2 = astar2.findPath(0, 0, 5, 5);
    cout << "Open 6x6 grid, (0,0)→(5,5): " << path2.size()-1 << " steps\n";

    cout << "\n===== A* on Weighted Graph =====\n";
    // Nodes 0..5, goal=5. Heuristic = estimated dist to goal
    vector<int> h = {10, 8, 5, 7, 3, 0}; // node 5 is goal (h=0)
    AStarGraph ag(6, h);
    ag.addEdge(0,1,2); ag.addEdge(0,2,4); ag.addEdge(1,3,7);
    ag.addEdge(1,2,1); ag.addEdge(2,4,3); ag.addEdge(3,5,1);
    ag.addEdge(4,5,5);
    auto gpath = ag.findPath(0, 5);
    cout << "Graph path 0→5: ";
    for (int i=0;i<(int)gpath.size();i++){if(i)cout<<"→";cout<<gpath[i];}
    cout << "\n";

    cout << "\n===== Different Heuristics on Same Grid =====\n";
    cout << "Manhattan  (admissible, 4-way): |Δr| + |Δc|\n";
    cout << "Chebyshev  (admissible, 8-way): max(|Δr|,|Δc|)\n";
    cout << "Euclidean  (admissible, both):  sqrt(Δr²+Δc²)\n";
    cout << "Zero heuristic                : Degenerates to Dijkstra\n";
    cout << "Overestimate (inadmissible)   : Faster but may not be optimal\n";

    return 0;
}
