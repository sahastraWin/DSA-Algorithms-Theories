/*
=============================================================================
    RECURSION PATTERN 13: IDDFS (ITERATIVE DEEPENING DFS)
    Category: Advanced CP
    Type: Search Technique
=============================================================================
INTUITION:
  IDDFS combines the space efficiency of DFS with the optimality of BFS.
  Run DFS repeatedly with increasing depth limits: 0, 1, 2, 3, ...
  Stop when the goal is found.

  WHY IDDFS?
    BFS: finds shortest path, but uses O(b^d) MEMORY (b=branching, d=depth).
    DFS: uses O(d) memory but may go infinitely deep without finding solution.
    IDDFS: uses O(d) memory AND finds shortest path like BFS.

  IS IT WASTEFUL? Surprisingly no!
    Most nodes are at the deepest level. Redoing shallower levels is cheap.
    Total nodes visited ≈ O(b^d) same as BFS, just with a small constant.

  IDDFS vs BFS:
    IDDFS:  Space O(d),    Time O(b^d)   [finds optimal]
    BFS:    Space O(b^d),  Time O(b^d)   [finds optimal]
    DFS:    Space O(d),    Time O(b^d)   [NOT optimal]

  IDA* (IDDFS with heuristic):
    Instead of depth limit, use f(n) = g(n) + h(n) as the cutoff.
    g(n) = cost so far, h(n) = admissible heuristic.
    IDA* is memory-efficient A* — used in puzzle solving (15-puzzle, etc.)

  TC: O(b^d)   SC: O(d)
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// ========================================
// 1. BASIC IDDFS on a graph
// ========================================
bool dfsLimited(vector<vector<int>>& adj, int curr, int goal,
                int depth, vector<bool>& visited) {
    if (curr == goal) return true;
    if (depth == 0) return false;
    visited[curr] = true;
    for (int next : adj[curr]) {
        if (!visited[next]) {
            if (dfsLimited(adj, next, goal, depth-1, visited)) return true;
        }
    }
    visited[curr] = false; // unmark for other paths
    return false;
}

int iddfs(vector<vector<int>>& adj, int start, int goal, int n) {
    for (int limit = 0; limit <= n; limit++) {
        vector<bool> visited(n, false);
        if (dfsLimited(adj, start, goal, limit, visited)) return limit;
    }
    return -1; // not found
}

// ========================================
// 2. IDDFS to find shortest path and return path
// ========================================
bool dfsPath(vector<vector<int>>& adj, int curr, int goal, int depth,
             vector<bool>& visited, vector<int>& path) {
    path.push_back(curr);
    if (curr == goal) return true;
    if (depth == 0) { path.pop_back(); return false; }
    visited[curr] = true;
    for (int next : adj[curr]) {
        if (!visited[next]) {
            if (dfsPath(adj, next, goal, depth-1, visited, path)) return true;
        }
    }
    visited[curr] = false;
    path.pop_back();
    return false;
}

vector<int> iddfsPath(vector<vector<int>>& adj, int start, int goal, int n) {
    for (int limit = 0; limit <= n; limit++) {
        vector<bool> visited(n, false);
        vector<int> path;
        if (dfsPath(adj, start, goal, limit, visited, path)) return path;
    }
    return {}; // not found
}

// ========================================
// 3. IDA* (IDDFS with A* heuristic) — 8-puzzle demo
// ========================================
// State = array of 9 tiles, 0 = blank
// Heuristic = Manhattan distance

int manhattanDist(vector<int>& state) {
    int dist = 0;
    for (int i = 0; i < 9; i++) {
        if (state[i] == 0) continue;
        int goalR = (state[i]-1) / 3, goalC = (state[i]-1) % 3;
        int currR = i/3, currC = i%3;
        dist += abs(goalR - currR) + abs(goalC - currC);
    }
    return dist;
}

vector<int> goal8 = {1,2,3,4,5,6,7,8,0};
int idaStar_nodes = 0;

int idaSearch(vector<int>& state, int g, int limit, int blankPos) {
    int h = manhattanDist(state);
    int f = g + h;
    if (f > limit) return f;  // exceeded limit — return new threshold
    if (state == goal8) return -1; // FOUND
    idaStar_nodes++;

    int dx[] = {-3, 3, -1, 1}; // up, down, left, right for 1D index
    int minNext = INF;
    int r = blankPos/3, c = blankPos%3;

    // Valid moves for the blank
    vector<int> moves;
    if (r > 0) moves.push_back(blankPos - 3); // up
    if (r < 2) moves.push_back(blankPos + 3); // down
    if (c > 0) moves.push_back(blankPos - 1); // left
    if (c < 2) moves.push_back(blankPos + 1); // right

    for (int next : moves) {
        swap(state[blankPos], state[next]);
        int res = idaSearch(state, g+1, limit, next);
        if (res == -1) return -1; // found
        minNext = min(minNext, res);
        swap(state[blankPos], state[next]); // undo move
    }
    return minNext;
}

int solvePuzzleIDA(vector<int>& start) {
    int blankPos = find(start.begin(), start.end(), 0) - start.begin();
    int limit = manhattanDist(start);
    idaStar_nodes = 0;
    while (true) {
        int res = idaSearch(start, 0, limit, blankPos);
        if (res == -1) return limit; // not the true answer, but found
        if (res == INF) return -1;   // unsolvable
        limit = res;
    }
}

int main() {
    cout << "=== IDDFS on Graph ===\n";
    // Graph: 0-1-2-3-4-5 with some extra edges
    int n = 6;
    vector<vector<int>> adj(n);
    auto addEdge = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
    addEdge(0,1); addEdge(1,2); addEdge(2,3); addEdge(3,4); addEdge(4,5);
    addEdge(0,3); // shortcut

    cout << "Shortest path from 0 to 5: depth = " << iddfs(adj, 0, 5, n) << "\n"; // 2 via 0-3-4-5 ... or 3
    auto path = iddfsPath(adj, 0, 5, n);
    cout << "Path: ";
    for (int x : path) cout << x << " ";
    cout << "\n";

    cout << "\n=== IDDFS vs BFS (node counts) ===\n";
    // Demonstrate IDDFS finds optimal like BFS
    cout << "Both BFS and IDDFS find shortest path.\n";
    cout << "IDDFS advantage: O(d) space vs O(b^d) for BFS.\n";

    cout << "\n=== IDA* for 8-puzzle ===\n";
    // Easy puzzle (2 moves from goal)
    vector<int> easy = {1,2,3,4,5,6,7,0,8};
    cout << "Easy puzzle [1,2,3,4,5,6,7,_,8]: ";
    int moves = solvePuzzleIDA(easy);
    cout << "Solved! Steps: " << moves << ", Nodes visited: " << idaStar_nodes << "\n";

    // Harder puzzle
    vector<int> medium = {1,2,3,4,5,6,0,7,8};
    idaStar_nodes = 0;
    moves = solvePuzzleIDA(medium);
    cout << "Medium puzzle [1,2,3,4,5,6,_,7,8]: ";
    cout << "Solved! Steps: " << moves << ", Nodes: " << idaStar_nodes << "\n";

    return 0;
}
