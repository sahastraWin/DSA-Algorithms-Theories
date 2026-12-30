/*
=============================================================================
  CHINESE POSTMAN PROBLEM
=============================================================================
  Category      : Specialized Problems
  Function      : Find the shortest closed tour visiting every edge at least once.
  Algorithm Type: Eulerian / Matching

  INTUITION:
  An Eulerian circuit visits every EDGE exactly once. It exists iff all
  nodes have even degree (undirected) or in-degree==out-degree (directed).

  If some nodes have ODD degree, we must REPEAT some edges.
  KEY: pair up all odd-degree nodes to make all degrees even.
  Optimal pairing = minimum weight perfect matching on odd-degree nodes.

  ALGORITHM (Undirected):
    1. Find all odd-degree nodes.
    2. Find shortest paths between all pairs of odd nodes (Floyd-Warshall).
    3. Minimum weight perfect matching on odd nodes (DP bitmask for small n).
    4. Add the matching edges to the graph (duplicate them).
    5. Find Eulerian circuit on the modified graph (Hierholzer's algorithm).
    6. Total cost = original edge sum + matching cost.

  DIRECTED VERSION:
    Nodes where out-degree > in-degree are "sources" (need more incoming).
    Nodes where in-degree > out-degree are "sinks" (need more outgoing).
    Find min-cost flow to balance all degrees.

  0-BASED indexing.
  TC: O(V³) for Floyd-Warshall + O(2^k * k²) for matching (k = #odd nodes)
  SC: O(V²)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// Floyd-Warshall for all-pairs shortest paths
vector<vector<int>> floydWarshall(int n, vector<tuple<int,int,int>>& edges) {
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dist[i][i] = 0;
    for (auto& [u,v,w] : edges) { dist[u][v] = min(dist[u][v],w); dist[v][u] = min(dist[v][u],w); }
    for (int k=0;k<n;k++) for(int i=0;i<n;i++) for(int j=0;j<n;j++)
        if (dist[i][k]!=INF && dist[k][j]!=INF)
            dist[i][j] = min(dist[i][j], dist[i][k]+dist[k][j]);
    return dist;
}

// Minimum weight perfect matching on odd nodes (bitmask DP)
int minPerfectMatching(vector<int>& oddNodes, vector<vector<int>>& dist) {
    int k = oddNodes.size();
    vector<int> dp(1<<k, INF);
    dp[0] = 0;
    for (int mask = 0; mask < (1<<k); mask++) {
        if (dp[mask] == INF) continue;
        // Find lowest unmatched bit
        int i = -1;
        for (int b = 0; b < k; b++) if (!(mask >> b & 1)) { i = b; break; }
        if (i == -1) continue; // all matched
        for (int j = i+1; j < k; j++) {
            if (!(mask >> j & 1)) {
                int newMask = mask | (1<<i) | (1<<j);
                int cost = dist[oddNodes[i]][oddNodes[j]];
                if (cost != INF) dp[newMask] = min(dp[newMask], dp[mask] + cost);
            }
        }
    }
    return dp[(1<<k)-1];
}

// Eulerian circuit using Hierholzer's algorithm
vector<int> eulerianCircuit(int n, vector<vector<pair<int,int>>>& adj) {
    // adj[u] = {v, edge_index}; uses edge_used to mark used edges
    int totalEdges = 0;
    for (int u = 0; u < n; u++) totalEdges += adj[u].size();
    totalEdges /= 2;

    vector<bool> usedEdge(totalEdges*2, false); // each directed half
    vector<int> cur(n, 0);
    vector<int> circuit;
    stack<int>  stk;
    stk.push(0);
    while (!stk.empty()) {
        int u = stk.top();
        bool found = false;
        while (cur[u] < (int)adj[u].size()) {
            auto [v, eid] = adj[u][cur[u]++];
            if (!usedEdge[eid]) {
                usedEdge[eid] = true;
                stk.push(v);
                found = true;
                break;
            }
        }
        if (!found) { circuit.push_back(u); stk.pop(); }
    }
    reverse(circuit.begin(), circuit.end());
    return circuit;
}

// Full Chinese Postman solver (undirected)
int chinesePostman(int n, vector<tuple<int,int,int>>& edges) {
    // Total edge weight
    int totalWeight = 0;
    for (auto& [u,v,w] : edges) totalWeight += w;

    // Count degrees
    vector<int> degree(n, 0);
    for (auto& [u,v,w] : edges) { degree[u]++; degree[v]++; }

    // Find odd-degree nodes
    vector<int> oddNodes;
    for (int i = 0; i < n; i++) if (degree[i] % 2 == 1) oddNodes.push_back(i);

    if (oddNodes.empty()) {
        cout << "  Graph has an Eulerian circuit — no extra edges needed.\n";
        return totalWeight;
    }

    cout << "  Odd-degree nodes (" << oddNodes.size() << "): ";
    for (int x : oddNodes) cout << x << " "; cout << "\n";

    // All-pairs shortest paths
    auto dist = floydWarshall(n, edges);

    // Min perfect matching
    int matchingCost = minPerfectMatching(oddNodes, dist);
    cout << "  Min matching cost (extra edges): " << matchingCost << "\n";

    return totalWeight + matchingCost;
}

int main() {
    cout << "===== Chinese Postman Problem (0-based) =====\n";

    cout << "\n--- Example 1: Graph with 2 odd nodes ---\n";
    int n1 = 4;
    vector<tuple<int,int,int>> e1 = {
        {0,1,1},{1,2,1},{2,3,1},{3,0,1},{0,2,2}
    };
    int total1 = chinesePostman(n1, e1);
    int rawW1 = 0; for (auto&[u,v,w]:e1) rawW1+=w;
    cout << "  Edge sum = " << rawW1 << "\n";
    cout << "  Min closed tour = " << total1 << "\n";

    cout << "\n--- Example 2: All-even degree (Eulerian) ---\n";
    int n2 = 4;
    vector<tuple<int,int,int>> e2 = {
        {0,1,2},{1,2,3},{2,3,4},{3,0,5},{0,2,1},{1,3,6}
    };
    int total2 = chinesePostman(n2, e2);
    int rawW2 = 0; for (auto&[u,v,w]:e2) rawW2+=w;
    cout << "  Edge sum = Min tour = " << total2 << "\n";

    cout << "\n--- Example 3: 4 odd nodes ---\n";
    int n3 = 5;
    vector<tuple<int,int,int>> e3 = {
        {0,1,3},{0,2,2},{1,3,4},{2,3,1},{2,4,2},{3,4,5},{1,2,6}
    };
    int total3 = chinesePostman(n3, e3);
    int rawW3 = 0; for(auto&[u,v,w]:e3) rawW3+=w;
    cout << "  Edge sum = " << rawW3 << "  Min tour = " << total3 << "\n";

    cout << "\n===== Eulerian Circuit (Hierholzer) =====\n";
    // Make a graph with Eulerian circuit (all even degrees)
    int n4 = 4;
    int eid = 0;
    vector<vector<pair<int,int>>> adj4(n4);
    auto addE = [&](int u, int v) {
        adj4[u].push_back({v, eid*2});
        adj4[v].push_back({u, eid*2+1});
        eid++;
    };
    addE(0,1); addE(1,2); addE(2,0); addE(0,3); addE(3,1);
    auto circuit = eulerianCircuit(n4, adj4);
    cout << "Eulerian circuit: ";
    for (int x : circuit) cout << x << " "; cout << "\n";

    return 0;
}
