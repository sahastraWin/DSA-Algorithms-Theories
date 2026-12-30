#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// TARJAN'S SCC ALGORITHM
// disc[v] = discovery time of v
// low[v]  = lowest disc reachable from subtree of v
// onStack[v] = true if v is in current DFS stack
// ─────────────────────────────────────────────

struct TarjanSCC {
    int n, timer = 0, numSCC = 0;
    vector<vector<int>>& adj;
    vector<int> disc, low, sccId;
    vector<bool> onStack;
    stack<int> stk;

    TarjanSCC(vector<vector<int>>& adj, int n)
        : adj(adj), n(n), disc(n, -1), low(n, 0),
          sccId(n, -1), onStack(n, false) {}

    void dfs(int node) {
        disc[node] = low[node] = timer++;
        stk.push(node);
        onStack[node] = true;

        for (int neighbor : adj[node]) {
            if (disc[neighbor] == -1) {
                // Tree edge
                dfs(neighbor);
                low[node] = min(low[node], low[neighbor]);
            } else if (onStack[neighbor]) {
                // Back edge (only count if neighbor is ON stack)
                low[node] = min(low[node], disc[neighbor]);
            }
            // Cross edges (onStack[neighbor]=false, disc[neighbor]!=-1) → ignore
        }

        // SCC root condition: low[node] == disc[node]
        if (low[node] == disc[node]) {
            while (true) {
                int top = stk.top();
                stk.pop();
                onStack[top] = false;
                sccId[top] = numSCC;
                if (top == node) break;
            }
            numSCC++;
        }
    }

    int solve() {
        for (int i = 0; i < n; i++)
            if (disc[i] == -1)
                dfs(i);
        return numSCC;
    }

    // Get all SCCs as list of node groups
    vector<vector<int>> getSCCs() {
        solve();
        vector<vector<int>> sccs(numSCC);
        for (int i = 0; i < n; i++)
            sccs[sccId[i]].push_back(i);
        return sccs;
    }
};

// ─────────────────────────────────────────────
// KOSARAJU'S SCC ALGORITHM
// ─────────────────────────────────────────────

struct KosarajuSCC {
    int n;
    vector<vector<int>>& adj;
    vector<vector<int>> radj;  // reversed graph
    vector<bool> visited;
    vector<int> order, sccId;

    KosarajuSCC(vector<vector<int>>& adj, int n)
        : adj(adj), n(n), radj(n), visited(n, false), sccId(n, -1) {
        // Build reversed graph
        for (int u = 0; u < n; u++)
            for (int v : adj[u])
                radj[v].push_back(u);
    }

    void dfs1(int node) {  // forward DFS, record finish order
        visited[node] = true;
        for (int neighbor : adj[node])
            if (!visited[neighbor])
                dfs1(neighbor);
        order.push_back(node);
    }

    void dfs2(int node, int id) {  // reverse DFS, assign SCC
        sccId[node] = id;
        for (int neighbor : radj[node])
            if (sccId[neighbor] == -1)
                dfs2(neighbor, id);
    }

    int solve() {
        // Pass 1: DFS on original graph, get finish order
        for (int i = 0; i < n; i++)
            if (!visited[i])
                dfs1(i);

        // Pass 2: DFS on reversed graph in reverse finish order
        int numSCC = 0;
        for (int i = n - 1; i >= 0; i--) {
            int node = order[i];
            if (sccId[node] == -1) {
                dfs2(node, numSCC);
                numSCC++;
            }
        }
        return numSCC;
    }
};

// ─────────────────────────────────────────────
// CONDENSATION GRAPH (SCC → DAG)
// After finding SCCs, build graph where each SCC is a single node
// ─────────────────────────────────────────────

vector<vector<int>> buildCondensationGraph(
    vector<vector<int>>& adj, vector<int>& sccId, int numSCC, int n
) {
    set<pair<int,int>> edgeSet;  // avoid duplicate edges
    vector<vector<int>> dag(numSCC);

    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            int su = sccId[u], sv = sccId[v];
            if (su != sv && edgeSet.find({su, sv}) == edgeSet.end()) {
                edgeSet.insert({su, sv});
                dag[su].push_back(sv);
            }
        }
    }
    return dag;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);  // directed
    }

    // Tarjan's
    TarjanSCC tarjan(adj, n);
    auto sccs = tarjan.getSCCs();

    cout << "Number of SCCs: " << sccs.size() << "\n";
    for (int i = 0; i < (int)sccs.size(); i++) {
        cout << "SCC " << i << ": ";
        for (int node : sccs[i])
            cout << node << " ";
        cout << "\n";
    }

    return 0;
}

/*
TIME COMPLEXITY:
  Tarjan's SCC: O(V + E)  — single DFS pass
  Kosaraju's SCC: O(V + E) — two DFS passes + graph transposition

SPACE COMPLEXITY:
  Tarjan's: O(V) for disc/low/onStack + O(V) stack + O(V+E) adj
  Kosaraju's: O(V + E) for reversed graph + O(V) visited/order/sccId

  Condensation graph: O(numSCC + E)
*/
