/*
=============================================================================
  IDDFS — ITERATIVE DEEPENING DEPTH-FIRST SEARCH
=============================================================================
  Category      : Traversal & Search
  Function      : Complete, memory-efficient search combining BFS + DFS.
  Algorithm Type: Uninformed Search

  INTUITION:
  BFS is memory-heavy (O(b^d) queue). DFS is memory-efficient (O(d) stack)
  but may go down infinite paths. IDDFS combines both:
    - Run DFS with depth limit 0, then 1, then 2, ... until goal found.
    - Each iteration is complete DFS up to limit → memory = O(d).
    - Finds optimal (shallowest) solution like BFS.

  ALGORITHM:
    for limit = 0, 1, 2, ...:
      result = DLS(root, goal, limit)
      if result found: return result

  DLS (Depth-Limited Search):
    if node == goal: return found
    if limit == 0: return not-found (cutoff)
    for each child: recurse with limit-1

  WHY NOT WASTEFUL?
    Most nodes are at the DEEPEST level: O(b^d) nodes at depth d vs
    O(b^(d-1)) at depth d-1. The total overhead is only a constant factor.

  0-BASED indexing.
  TC: O(b^d) where b=branching factor, d=solution depth
  SC: O(d) — only current path in memory
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct Graph {
    int n;
    vector<vector<int>> adj;
    Graph(int n) : n(n), adj(n) {}
    void addEdge(int u, int v, bool directed = false) {
        adj[u].push_back(v);
        if (!directed) adj[v].push_back(u);
    }
};

// Depth-Limited Search (DLS) — returns true if goal found within depth limit
bool dls(Graph& g, int node, int goal, int limit, vector<bool>& visited, vector<int>& path) {
    visited[node] = true;
    path.push_back(node);
    if (node == goal) return true;
    if (limit == 0) {
        path.pop_back();
        visited[node] = false;
        return false;
    }
    for (int v : g.adj[node]) {
        if (!visited[v]) {
            if (dls(g, v, goal, limit-1, visited, path)) return true;
        }
    }
    path.pop_back();
    visited[node] = false;
    return false;
}

// IDDFS — finds goal reachable from src using increasing depth limits
pair<bool, vector<int>> iddfs(Graph& g, int src, int goal, int maxDepth = 100) {
    for (int limit = 0; limit <= maxDepth; limit++) {
        vector<bool> visited(g.n, false);
        vector<int>  path;
        if (dls(g, src, goal, limit, visited, path))
            return {true, path};
    }
    return {false, {}};
}

// IDDFS on a tree (no need for visited — trees have no cycles)
bool dlsTree(vector<vector<int>>& adj, int node, int goal, int limit, vector<int>& path) {
    path.push_back(node);
    if (node == goal) return true;
    if (limit == 0) { path.pop_back(); return false; }
    for (int v : adj[node]) {
        if (path.empty() || path.back() != v) { // avoid parent revisit
            if (dlsTree(adj, v, goal, limit-1, path)) return true;
        }
    }
    path.pop_back();
    return false;
}

// Count nodes visited at each depth limit (shows redundant work is small)
int countVisited(Graph& g, int src, int limit) {
    int count = 0;
    vector<bool> visited(g.n, false);
    function<void(int,int)> dls_count = [&](int u, int depth) {
        visited[u] = true;
        count++;
        if (depth == 0) { visited[u] = false; return; }
        for (int v : g.adj[u])
            if (!visited[v]) dls_count(v, depth-1);
        visited[u] = false;
    };
    dls_count(src, limit);
    return count;
}

// IDDFS for grid-based path finding (8-puzzle / maze)
struct GridIDDFS {
    vector<vector<int>> grid;
    int R, C;
    int dr[4] = {1,-1,0,0};
    int dc[4] = {0,0,1,-1};

    GridIDDFS(vector<vector<int>>& g) : grid(g), R(g.size()), C(g[0].size()) {}

    bool dls(int r, int c, int gr, int gc, int limit, vector<pair<int,int>>& path) {
        path.push_back({r,c});
        if (r==gr && c==gc) return true;
        if (limit == 0) { path.pop_back(); return false; }
        for (int d = 0; d < 4; d++) {
            int nr = r+dr[d], nc = c+dc[d];
            if (nr>=0&&nr<R&&nc>=0&&nc<C&&grid[nr][nc]!=-1) {
                // Avoid revisiting cells in current path
                bool inPath = false;
                for (auto& [pr,pc] : path) if (pr==nr&&pc==nc) { inPath=true; break; }
                if (!inPath && dls(nr,nc,gr,gc,limit-1,path)) return true;
            }
        }
        path.pop_back();
        return false;
    }

    vector<pair<int,int>> findPath(int sr, int sc, int gr, int gc) {
        for (int limit = 0; limit <= R*C; limit++) {
            vector<pair<int,int>> path;
            if (dls(sr,sc,gr,gc,limit,path)) return path;
        }
        return {};
    }
};

int main() {
    cout << "===== IDDFS (0-based) =====\n";
    Graph g(8);
    g.addEdge(0,1); g.addEdge(0,2); g.addEdge(1,3); g.addEdge(1,4);
    g.addEdge(2,5); g.addEdge(2,6); g.addEdge(5,7);

    for (int goal : {3, 7, 6, 0}) {
        auto [found, path] = iddfs(g, 0, goal);
        cout << "0→" << goal << ": " << (found ? "found" : "not found");
        if (found) {
            cout << " path=";
            for (int i=0;i<(int)path.size();i++){if(i)cout<<"→";cout<<path[i];}
            cout << " depth=" << path.size()-1;
        }
        cout << "\n";
    }

    cout << "\n===== Nodes Visited per Depth Limit =====\n";
    cout << "Shows that repeated work is bounded:\n";
    for (int d = 0; d <= 4; d++)
        cout << "  limit=" << d << " → visited=" << countVisited(g, 0, d) << " nodes\n";

    cout << "\n===== IDDFS vs BFS: Same Shortest Path Length =====\n";
    Graph g2(6);
    g2.addEdge(0,1); g2.addEdge(0,2); g2.addEdge(1,3); g2.addEdge(2,4); g2.addEdge(4,5);
    auto [found, path] = iddfs(g2, 0, 5);
    cout << "IDDFS path 0→5: ";
    for (int i=0;i<(int)path.size();i++){if(i)cout<<"→";cout<<path[i];}
    cout << " (depth=" << path.size()-1 << ")\n";
    // BFS comparison
    vector<int> dist(6,-1); queue<int> q;
    dist[0]=0; q.push(0);
    while(!q.empty()){int u=q.front();q.pop();for(int v:g2.adj[u])if(dist[v]==-1){dist[v]=dist[u]+1;q.push(v);}}
    cout << "BFS  dist 0→5: " << dist[5] << " (same? " << (path.size()-1==(size_t)dist[5]?"YES ✓":"NO ✗") << ")\n";

    cout << "\n===== Grid Path Finding with IDDFS =====\n";
    // -1 = wall, 0 = open
    vector<vector<int>> maze = {
        { 0, 0,-1, 0},
        {-1, 0,-1, 0},
        { 0, 0, 0, 0},
        { 0,-1,-1, 0}
    };
    GridIDDFS grid_iddfs(maze);
    auto gridPath = grid_iddfs.findPath(0, 0, 3, 3);
    cout << "Maze path (0,0)→(3,3): ";
    for (auto& [r,c] : gridPath) cout << "(" << r << "," << c << ") ";
    cout << "\n";

    return 0;
}
