#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// DP ON DAG
// Count number of paths from src to dst in a DAG
// ─────────────────────────────────────────────

long long countPaths(
    vector<vector<int>>& adj, int src, int dst, int n
) {
    // Get topological order
    vector<int> inDegree(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            inDegree[v]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (inDegree[i] == 0) q.push(i);

    vector<int> topoOrder;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        topoOrder.push_back(node);
        for (int v : adj[node])
            if (--inDegree[v] == 0) q.push(v);
    }

    vector<long long> dp(n, 0);
    dp[src] = 1;

    for (int node : topoOrder) {
        for (int neighbor : adj[node]) {
            dp[neighbor] = (dp[neighbor] + dp[node]);
        }
    }

    return dp[dst];
}

// ─────────────────────────────────────────────
// LONGEST INCREASING PATH IN MATRIX (DP + DFS Memoization)
// ─────────────────────────────────────────────

int longestIncreasingPath(vector<vector<int>>& matrix) {
    int rows = matrix.size(), cols = matrix[0].size();
    vector<vector<int>> memo(rows, vector<int>(cols, 0));

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    function<int(int, int)> dfs = [&](int r, int c) -> int {
        if (memo[r][c]) return memo[r][c];  // cached

        memo[r][c] = 1;  // path of length 1 (just this cell)
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols
                && matrix[nr][nc] > matrix[r][c]) {
                memo[r][c] = max(memo[r][c], 1 + dfs(nr, nc));
            }
        }
        return memo[r][c];
    };

    int ans = 0;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            ans = max(ans, dfs(r, c));

    return ans;
}

// ─────────────────────────────────────────────
// TREE DP — DIAMETER OF TREE
// Diameter = longest path between any two nodes
// dp[node] = longest path going DOWN from node
// ─────────────────────────────────────────────

int treeDiameter;

int dpDiameter(vector<vector<int>>& adj, int node, int parent) {
    int best1 = 0, best2 = 0;  // top 2 longest paths from children

    for (int child : adj[node]) {
        if (child == parent) continue;
        int childDist = 1 + dpDiameter(adj, child, node);

        if (childDist > best1) {
            best2 = best1;
            best1 = childDist;
        } else if (childDist > best2) {
            best2 = childDist;
        }
    }

    treeDiameter = max(treeDiameter, best1 + best2);
    return best1;
}

int findTreeDiameter(vector<vector<int>>& adj, int n) {
    treeDiameter = 0;
    dpDiameter(adj, 0, -1);
    return treeDiameter;
}

// ─────────────────────────────────────────────
// TREE DP — SUBTREE SIZES
// dp[node] = number of nodes in subtree rooted at node
// ─────────────────────────────────────────────

vector<int> subtreeSize;

int computeSubtreeSize(vector<vector<int>>& adj, int node, int parent) {
    subtreeSize[node] = 1;
    for (int child : adj[node]) {
        if (child == parent) continue;
        subtreeSize[node] += computeSubtreeSize(adj, child, node);
    }
    return subtreeSize[node];
}

// ─────────────────────────────────────────────
// BITMASK DP ON GRAPH — TSP (Traveling Salesman)
// dp[mask][node] = min cost to visit all nodes in mask, ending at node
// mask is a bitmask of visited nodes
// ─────────────────────────────────────────────

const int INF = 1e9;   // "no path yet"; must be defined before tsp()

int tsp(vector<vector<int>>& dist, int n) {
    // dp[mask][node]
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0;  // start at node 0, visited = {0}

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int node = 0; node < n; node++) {
            if (!(mask & (1 << node))) continue;  // node not in mask
            if (dp[mask][node] == INF) continue;

            for (int next = 0; next < n; next++) {
                if (mask & (1 << next)) continue;  // already visited
                if (dist[node][next] == INF) continue;

                int newMask = mask | (1 << next);
                dp[newMask][next] = min(
                    dp[newMask][next],
                    dp[mask][node] + dist[node][next]
                );
            }
        }
    }

    // Return to start (node 0)
    int fullMask = (1 << n) - 1;
    int ans = INF;
    for (int node = 0; node < n; node++)
        if (dist[node][0] != INF)
            ans = min(ans, dp[fullMask][node] + dist[node][0]);

    return ans == INF ? -1 : ans;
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
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    subtreeSize.assign(n, 0);
    computeSubtreeSize(adj, 0, -1);

    cout << "Subtree sizes:\n";
    for (int i = 0; i < n; i++)
        cout << "node " << i << ": " << subtreeSize[i] << "\n";

    cout << "Tree diameter: " << findTreeDiameter(adj, n) << "\n";

    return 0;
}

/*
TIME COMPLEXITY:
  Count paths in DAG: O(V + E)
  Longest Increasing Path (memoized DFS): O(rows * cols)
  Tree Diameter DP: O(V)
  Subtree Size DP: O(V)
  TSP Bitmask DP: O(2^n * n^2) — only feasible for n ≤ 20

SPACE COMPLEXITY:
  DAG path count: O(V) for dp + O(V+E) adj
  Longest increasing path memo: O(rows * cols)
  Tree DP: O(V) for dp arrays + O(V) recursion stack
  TSP: O(2^n * n) for dp table
*/
