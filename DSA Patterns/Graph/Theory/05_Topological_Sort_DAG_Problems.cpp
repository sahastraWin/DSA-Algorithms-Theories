#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// KAHN'S ALGORITHM (BFS-based topological sort)
// Returns topological order, or empty if cycle
// ─────────────────────────────────────────────

vector<int> kahnTopoSort(vector<vector<int>>& adj, int n) {
    vector<int> inDegree(n, 0);

    // Calculate in-degrees
    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            inDegree[v]++;

    // Add all 0 in-degree nodes
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (inDegree[i] == 0)
            q.push(i);

    vector<int> topoOrder;

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        topoOrder.push_back(node);

        for (int neighbor : adj[node]) {
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0)
                q.push(neighbor);
        }
    }

    // If not all nodes processed → cycle exists
    if ((int)topoOrder.size() != n)
        return {};  // cycle detected

    return topoOrder;
}

// ─────────────────────────────────────────────
// DFS-BASED TOPOLOGICAL SORT
// Color states: 0=unvisited, 1=in-stack, 2=done
// ─────────────────────────────────────────────

vector<int> topoResult;
bool hasCycle = false;

void dfsTopoSort(vector<vector<int>>& adj, vector<int>& color, int node) {
    color[node] = 1;  // mark as in current DFS path

    for (int neighbor : adj[node]) {
        if (color[neighbor] == 1) {
            hasCycle = true;  // back edge → cycle
            return;
        }
        if (color[neighbor] == 0) {
            dfsTopoSort(adj, color, neighbor);
            if (hasCycle) return;
        }
    }

    color[node] = 2;  // fully processed
    topoResult.push_back(node);  // add AFTER processing all descendants
}

vector<int> dfsTopologicalSort(vector<vector<int>>& adj, int n) {
    vector<int> color(n, 0);
    topoResult.clear();
    hasCycle = false;

    for (int i = 0; i < n; i++)
        if (color[i] == 0)
            dfsTopoSort(adj, color, i);

    if (hasCycle) return {};

    reverse(topoResult.begin(), topoResult.end());
    return topoResult;
}

// ─────────────────────────────────────────────
// LONGEST PATH IN DAG (DP on DAG)
// dp[node] = longest path starting from node
// ─────────────────────────────────────────────

int longestPathInDAG(vector<vector<int>>& adj, int n) {
    vector<int> topoOrder = kahnTopoSort(adj, n);
    if (topoOrder.empty()) return -1;  // cycle

    vector<int> dp(n, 0);  // dp[i] = longest path from i

    // Process in REVERSE topological order
    for (int i = n - 1; i >= 0; i--) {
        int node = topoOrder[i];
        for (int neighbor : adj[node]) {
            dp[node] = max(dp[node], 1 + dp[neighbor]);
        }
    }

    return *max_element(dp.begin(), dp.end());
}

// ─────────────────────────────────────────────
// LEXICOGRAPHICALLY SMALLEST TOPOLOGICAL ORDER
// Use priority_queue (min-heap) instead of queue
// ─────────────────────────────────────────────

vector<int> lexiTopoSort(vector<vector<int>>& adj, int n) {
    vector<int> inDegree(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            inDegree[v]++;

    priority_queue<int, vector<int>, greater<int>> minHeap;
// min-heap
    for (int i = 0; i < n; i++)
        if (inDegree[i] == 0)
            minHeap.push(i);

    vector<int> result;
    while (!minHeap.empty()) {
        int node = minHeap.top();
        minHeap.pop();
        result.push_back(node);

        for (int neighbor : adj[node]) {
            if (--inDegree[neighbor] == 0)
                minHeap.push(neighbor);
        }
    }

    return ((int)result.size() == n) ? result : vector<int>{};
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
        adj[u].push_back(v);  // directed edge
    }

    vector<int> order = kahnTopoSort(adj, n);
    if (order.empty()) {
        cout << "Cycle detected — no topological order\n";
    } else {
        for (int node : order)
            cout << node << " ";
        cout << "\n";
    }

    return 0;
}

/*
TIME COMPLEXITY:
  Kahn's Algorithm:
    In-degree computation: O(V + E)
    BFS processing: O(V + E)
    Total: O(V + E)

  DFS Topological Sort:
    DFS traversal: O(V + E)
    Total: O(V + E)

  Longest Path in DAG:
    Topo sort + DP: O(V + E)

  Lexicographic Topo Sort:
    O((V + E) log V) due to priority queue

SPACE COMPLEXITY:
  All variants: O(V + E) for adj + O(V) for in- degree/color/dp arrays
  DFS recursion stack: O(V) worst case
*/
