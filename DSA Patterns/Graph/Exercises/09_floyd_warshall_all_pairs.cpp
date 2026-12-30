/*
=============================================================================
  FLOYD-WARSHALL ALGORITHM — All-Pairs Shortest Paths
=============================================================================
  Category      : Shortest Path
  Function      : Find shortest path between EVERY pair of nodes.
  Algorithm Type: Dynamic Programming

  INTUITION:
  dp[k][i][j] = shortest path from i to j using only nodes 0..k as intermediaries.

  RECURRENCE:
    dp[k][i][j] = min(dp[k-1][i][j],   // don't use node k
                      dp[k-1][i][k] + dp[k-1][k][j])  // route through k

  Space-optimized: use 2D array, update in-place (same result since
  dp[k][k][j] = dp[k-1][k][j] and dp[k][i][k] = dp[k-1][i][k]).

  NEGATIVE CYCLE: dist[i][i] < 0 after running → i is on a negative cycle.

  APPLICATIONS:
    - All-pairs shortest paths
    - Transitive closure (reachability)
    - Detecting negative cycles
    - Graph diameter (max of min distances)
    - Closeness centrality

  0-BASED node indexing.
  TC: O(V³)
  SC: O(V²)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// Floyd-Warshall — returns dist matrix and next matrix for path reconstruction
pair<vector<vector<int>>, vector<vector<int>>> floydWarshall(int n, vector<tuple<int,int,int>>& edges) {
    vector<vector<int>> dist(n, vector<int>(n, INF));
    vector<vector<int>> next(n, vector<int>(n, -1));

    // Initialize: dist[i][i] = 0
    for (int i = 0; i < n; i++) dist[i][i] = 0;

    // Initialize direct edges
    for (auto& [u, v, w] : edges) {
        if (w < dist[u][v]) {
            dist[u][v] = w;
            next[u][v] = v;
        }
    }

    // DP: try each node k as intermediate
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }

    return {dist, next};
}

// Reconstruct path from i to j
vector<int> getPath(vector<vector<int>>& next, int i, int j) {
    if (next[i][j] == -1) return {};
    vector<int> path = {i};
    while (i != j) { i = next[i][j]; path.push_back(i); }
    return path;
}

// Check for negative cycles: dist[i][i] < 0 for any i
bool hasNegativeCycle(vector<vector<int>>& dist, int n) {
    for (int i = 0; i < n; i++) if (dist[i][i] < 0) return true;
    return false;
}

// Transitive closure (reachability matrix)
vector<vector<bool>> transitiveClosure(int n, vector<pair<int,int>>& edges) {
    vector<vector<bool>> reach(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) reach[i][i] = true;
    for (auto& [u, v] : edges) reach[u][v] = true;
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                reach[i][j] = reach[i][j] || (reach[i][k] && reach[k][j]);
    return reach;
}

void printMatrix(vector<vector<int>>& mat, int n) {
    cout << "     ";
    for (int j=0;j<n;j++) cout << setw(5) << j;
    cout << "\n";
    for (int i=0;i<n;i++) {
        cout << setw(3) << i << ": ";
        for (int j=0;j<n;j++) {
            if (mat[i][j] == INF) cout << setw(5) << "INF";
            else cout << setw(5) << mat[i][j];
        }
        cout << "\n";
    }
}

int main() {
    cout << "===== Floyd-Warshall (0-based) =====\n";
    int n = 4;
    vector<tuple<int,int,int>> edges = {
        {0,1,3},{0,3,7},{1,0,8},{1,2,2},{2,0,5},{2,3,1},{3,0,2}
    };
    cout << "Edges: ";
    for (auto& [u,v,w] : edges) cout << u<<"→"<<v<<"("<<w<<") "; cout << "\n\n";

    auto [dist, next] = floydWarshall(n, edges);
    cout << "Distance Matrix:\n";
    printMatrix(dist, n);

    cout << "\n===== Path Reconstruction =====\n";
    for (int i=0;i<n;i++)
        for (int j=0;j<n;j++)
            if (i!=j && dist[i][j]!=INF) {
                auto path = getPath(next, i, j);
                cout << i<<"→"<<j<<" (dist="<<dist[i][j]<<"): ";
                for (int k=0;k<(int)path.size();k++){if(k)cout<<"→";cout<<path[k];}
                cout<<"\n";
            }

    cout << "\n===== Negative Cycle Detection =====\n";
    vector<tuple<int,int,int>> negEdges = {{0,1,1},{1,2,-3},{2,0,1}};
    auto [negDist, negNext] = floydWarshall(3, negEdges);
    cout << "Cycle (0→1=1, 1→2=-3, 2→0=1): negative cycle = "
         << (hasNegativeCycle(negDist, 3) ? "YES ✓" : "NO") << "\n";

    cout << "\n===== Transitive Closure =====\n";
    vector<pair<int,int>> tcEdges = {{0,1},{1,2},{2,3}};
    auto reach = transitiveClosure(4, tcEdges);
    cout << "Reachability (0→1→2→3 chain):\n     ";
    for (int j=0;j<4;j++) cout<<setw(4)<<j; cout<<"\n";
    for (int i=0;i<4;i++) {
        cout<<setw(3)<<i<<": ";
        for (int j=0;j<4;j++) cout<<setw(4)<<(reach[i][j]?1:0);
        cout<<"\n";
    }

    cout << "\n===== Graph Diameter =====\n";
    // Diameter = max over all pairs of shortest dist
    int diameter = 0;
    for (int i=0;i<n;i++)
        for (int j=0;j<n;j++)
            if (dist[i][j] != INF) diameter = max(diameter, dist[i][j]);
    cout << "Graph diameter = " << diameter << "\n";

    return 0;
}
