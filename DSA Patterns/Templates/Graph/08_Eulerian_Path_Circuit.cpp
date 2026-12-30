/*
===========================================================
PROBLEM:
Given an undirected or directed graph, find:
  1. Whether an Eulerian Circuit exists (visits every EDGE exactly once, returns to start).
  2. Whether an Eulerian Path exists (visits every edge exactly once).
  3. Output the actual Eulerian path/circuit.

EULERIAN CIRCUIT conditions:
  - Undirected: every vertex has EVEN degree, graph is connected.
  - Directed:  every vertex has in-degree == out-degree, graph is connected.

EULERIAN PATH conditions:
  - Undirected: exactly 0 or 2 vertices have ODD degree.
                (0 odd → circuit; 2 odd → path from one odd to other)
  - Directed:  exactly one vertex has (out - in) = +1 (start),
               exactly one has (in - out) = +1 (end),
               all others balanced.

===========================================================
INTUITION (How to think):
- Naively trying all paths is exponential. Hierholzer's algorithm
  is O(E).
- HIERHOLZER's ALGORITHM:
  1. Start from a valid start node.
  2. Follow edges greedily (like DFS), removing each edge as used.
  3. When stuck (no more edges), push current node to result.
  4. Backtrack and continue from the previous node.
  5. Result (reversed) = Eulerian path/circuit.
- Why does it work? When you get stuck, you've formed a sub-circuit.
  Inserting it into the main path gives you the full Eulerian path.
- Use adjacency list with index pointer (ptr[]) to avoid O(E) edge deletion.

===========================================================
TIME  COMPLEXITY: O(V + E) — Hierholzer's visits each edge once
SPACE COMPLEXITY: O(V + E) — adjacency list + result path
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== UNDIRECTED EULERIAN ==========
struct EulerUndirected {
    int n;
    vector<multiset<int>> adj; // multiset allows duplicate edges and easy deletion

    EulerUndirected(int n) : n(n), adj(n) {}

    void addEdge(int u, int v) {
        adj[u].insert(v);
        adj[v].insert(u);
    }

    // 0 = no euler, 1 = euler circuit, 2 = euler path
    int check() {
        // Check connectivity (ignore degree-0 nodes)
        vector<bool> vis(n, false);
        int start = -1;
        for (int i = 0; i < n; i++) if (!adj[i].empty()) { start = i; break; }
        if (start == -1) return 0;

        // BFS connectivity
        queue<int> q;
        q.push(start); vis[start] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) if (!vis[v]) { vis[v] = true; q.push(v); }
        }
        for (int i = 0; i < n; i++) if (!adj[i].empty() && !vis[i]) return 0;

        int oddCount = 0;
        for (int i = 0; i < n; i++) if (adj[i].size() % 2 != 0) oddCount++;
        if (oddCount == 0) return 1; // circuit
        if (oddCount == 2) return 2; // path
        return 0;
    }

    vector<int> hierholzer(int start) {
        vector<int> path;
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int u = st.top();
            if (adj[u].empty()) {
                path.push_back(u);
                st.pop();
            } else {
                int v = *adj[u].begin();
                adj[u].erase(adj[u].begin());
                adj[v].erase(adj[v].find(u));
                st.push(v);
            }
        }
        reverse(path.begin(), path.end());
        return path;
    }

    vector<int> solve() {
        int type = check();
        if (type == 0) return {}; // no eulerian

        int start = 0;
        if (type == 2) { // path: start from an odd-degree node
            for (int i = 0; i < n; i++)
                if (adj[i].size() % 2 != 0) { start = i; break; }
        } else {
            for (int i = 0; i < n; i++) if (!adj[i].empty()) { start = i; break; }
        }
        return hierholzer(start);
    }
};

// ========== DIRECTED EULERIAN ==========
struct EulerDirected {
    int n;
    vector<vector<int>> adj;
    vector<int> inDeg, outDeg;

    EulerDirected(int n) : n(n), adj(n), inDeg(n, 0), outDeg(n, 0) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        outDeg[u]++;
        inDeg[v]++;
    }

    // 0=none, 1=circuit, 2=path
    int check() {
        int startNodes = 0, endNodes = 0;
        for (int i = 0; i < n; i++) {
            int diff = outDeg[i] - inDeg[i];
            if (diff == 1) startNodes++;
            else if (diff == -1) endNodes++;
            else if (diff != 0) return 0;
        }
        if (startNodes == 0 && endNodes == 0) return 1;
        if (startNodes == 1 && endNodes == 1) return 2;
        return 0;
    }

    vector<int> solve() {
        int type = check();
        if (type == 0) return {};

        vector<int> ptr(n, 0);
        int start = 0;
        if (type == 2)
            for (int i = 0; i < n; i++)
                if (outDeg[i] - inDeg[i] == 1) { start = i; break; }
        else
            for (int i = 0; i < n; i++) if (outDeg[i] > 0) { start = i; break; }

        stack<int> st;
        vector<int> path;
        st.push(start);

        while (!st.empty()) {
            int u = st.top();
            if (ptr[u] == (int)adj[u].size()) {
                path.push_back(u);
                st.pop();
            } else {
                st.push(adj[u][ptr[u]++]);
            }
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

int main() {
    // Undirected: circuit
    {
        EulerUndirected g(4);
        g.addEdge(0,1); g.addEdge(1,2); g.addEdge(2,3); g.addEdge(3,0); g.addEdge(0,2);
        auto path = g.solve();
        cout << "Undirected Euler: ";
        for (int x : path) cout << x << " ";
        cout << "\n";
    }

    // Directed: path
    {
        EulerDirected g(4);
        g.addEdge(0,1); g.addEdge(1,2); g.addEdge(2,0);
        g.addEdge(0,3); g.addEdge(3,0);
        auto path = g.solve();
        cout << "Directed Euler: ";
        for (int x : path) cout << x << " ";
        cout << "\n";
    }

    return 0;
}
