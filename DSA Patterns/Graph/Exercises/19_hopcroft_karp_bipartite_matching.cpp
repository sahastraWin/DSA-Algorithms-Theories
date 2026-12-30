/*
=============================================================================
  HOPCROFT-KARP ALGORITHM — Maximum Bipartite Matching
=============================================================================
  Category      : Maximum Flow & Matching
  Function      : Maximum matching in bipartite graphs in O(E√V).
  Algorithm Type: Augmenting Path (Specialized)

  INTUITION:
  Like Dinic's for unit-capacity bipartite flow, but tailored for matching.
  In each PHASE: find ALL shortest augmenting paths simultaneously using BFS+DFS.

  KEY IDEAS:
    Augmenting path: alternating path of free→matched→free edges ending
    at a free right-node. Augmenting along it increases matching by 1.

    BFS phase: find shortest augmenting path length, layer all free left nodes.
    DFS phase: greedily find a MAXIMUM SET of vertex-disjoint augmenting paths of that length.

  After O(√V) phases, no more augmenting paths exist → matching is maximum.

  TERMINOLOGY:
    Left nodes: 0 .. L-1
    Right nodes: 0 .. R-1 (stored internally with offset)
    matchL[u] = which right node u is matched to (-1 = free)
    matchR[v] = which left node v is matched to (-1 = free)

  0-BASED indexing for both sides.
  TC: O(E * √V)
  SC: O(V + E)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

struct HopcroftKarp {
    int L, R;  // number of left and right nodes (0-indexed each side)
    vector<vector<int>> adj; // adj[left_node] = list of right_nodes
    vector<int> matchL, matchR, dist;

    HopcroftKarp(int L, int R) : L(L), R(R), adj(L), matchL(L,-1), matchR(R,-1), dist(L) {}

    void addEdge(int u, int v) { adj[u].push_back(v); } // left u, right v

    // BFS: layer free left nodes, return true if any augmenting path exists
    bool bfs() {
        queue<int> q;
        for (int u = 0; u < L; u++) {
            if (matchL[u] == -1) { dist[u] = 0; q.push(u); }
            else dist[u] = INF;
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                int w = matchR[v]; // who is v matched to?
                if (w == -1) {
                    found = true; // free right node found
                } else if (dist[w] == INF) {
                    dist[w] = dist[u] + 1;
                    q.push(w);
                }
            }
        }
        return found;
    }

    // DFS: try to find augmenting path from u
    bool dfs(int u) {
        for (int v : adj[u]) {
            int w = matchR[v];
            if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = INF; // block this node for future DFS in this phase
        return false;
    }

    int maxMatching() {
        int matching = 0;
        while (bfs())
            for (int u = 0; u < L; u++)
                if (matchL[u] == -1 && dfs(u))
                    matching++;
        return matching;
    }

    void printMatching() {
        cout << "Matching pairs (left→right):\n";
        for (int u = 0; u < L; u++)
            if (matchL[u] != -1) cout << "  L" << u << " → R" << matchL[u] << "\n";
    }
};

// Minimum Vertex Cover (König's theorem: in bipartite, max matching = min vertex cover)
pair<vector<int>,vector<int>> minVertexCover(HopcroftKarp& hk) {
    // From unmatched left nodes, find alternating paths via BFS
    vector<bool> visitL(hk.L, false), visitR(hk.R, false);
    queue<int> q;
    for (int u = 0; u < hk.L; u++)
        if (hk.matchL[u] == -1) { q.push(u); visitL[u] = true; }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : hk.adj[u]) {
            if (!visitR[v]) {
                visitR[v] = true;
                int w = hk.matchR[v];
                if (w != -1 && !visitL[w]) { visitL[w] = true; q.push(w); }
            }
        }
    }
    // Cover = unvisited left + visited right
    vector<int> coverL, coverR;
    for (int u = 0; u < hk.L; u++) if (!visitL[u]) coverL.push_back(u);
    for (int v = 0; v < hk.R; v++) if (visitR[v])  coverR.push_back(v);
    return {coverL, coverR};
}

int main() {
    cout << "===== Hopcroft-Karp Bipartite Matching (0-based) =====\n";
    // Left: 0,1,2  Right: 0,1,2
    // Edges: 0→0,1  1→1,2  2→0,2
    HopcroftKarp hk(3, 3);
    hk.addEdge(0,0); hk.addEdge(0,1);
    hk.addEdge(1,1); hk.addEdge(1,2);
    hk.addEdge(2,0); hk.addEdge(2,2);

    int m = hk.maxMatching();
    cout << "Max matching = " << m << " (expect 3)\n";
    hk.printMatching();

    cout << "\n===== Partial Matching Example =====\n";
    HopcroftKarp hk2(3, 3);
    hk2.addEdge(0,0); hk2.addEdge(1,0); hk2.addEdge(1,1); hk2.addEdge(2,1);
    cout << "Max matching = " << hk2.maxMatching() << " (expect 2)\n";
    hk2.printMatching();

    cout << "\n===== Minimum Vertex Cover (König's Theorem) =====\n";
    HopcroftKarp hk3(3, 3);
    hk3.addEdge(0,0); hk3.addEdge(0,1);
    hk3.addEdge(1,1); hk3.addEdge(1,2);
    hk3.addEdge(2,0); hk3.addEdge(2,2);
    hk3.maxMatching();
    auto [coverL, coverR] = minVertexCover(hk3);
    cout << "Min vertex cover (size=" << coverL.size()+coverR.size() << "):\n";
    cout << "  Left nodes:  "; for (int x : coverL) cout << x << " "; cout << "\n";
    cout << "  Right nodes: "; for (int x : coverR) cout << x << " "; cout << "\n";
    cout << "  = max matching (König's theorem) ✓\n";

    cout << "\n===== Job Assignment Problem =====\n";
    // 4 workers (left), 4 jobs (right)
    HopcroftKarp jobs(4, 4);
    jobs.addEdge(0,0); jobs.addEdge(0,1);
    jobs.addEdge(1,1); jobs.addEdge(1,2);
    jobs.addEdge(2,2); jobs.addEdge(2,3);
    jobs.addEdge(3,0); jobs.addEdge(3,3);
    cout << "Max job assignment = " << jobs.maxMatching() << " (expect 4)\n";
    jobs.printMatching();

    return 0;
}
