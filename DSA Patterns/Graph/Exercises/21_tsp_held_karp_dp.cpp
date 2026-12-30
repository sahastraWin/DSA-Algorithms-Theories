/*
=============================================================================
  TSP — TRAVELLING SALESMAN PROBLEM (Held-Karp DP)
=============================================================================
  Category      : Specialized Problems
  Function      : Find the shortest closed tour visiting every vertex once.
  Algorithm Type: NP-hard / Dynamic Programming (Bitmask DP)

  INTUITION:
  TSP is NP-hard. Held-Karp solves it exactly in O(2^n * n²) — exponential
  but far better than brute force O(n!).

  STATE: dp[mask][u] = minimum cost to have visited exactly the set of nodes
  in `mask`, ending at node u.

  RECURRENCE:
    dp[mask | (1<<v)][v] = min(dp[mask][v], dp[mask][u] + dist[u][v])
    for all unvisited v not in mask.

  BASE CASE: dp[1<<src][src] = 0 (start at src, only src visited)

  ANSWER: min over all u of (dp[(1<<n)-1][u] + dist[u][src])
  (complete the tour by returning to start)

  PATH RECONSTRUCTION: track parent[mask][u] = previous node.

  NOTE: Only feasible for n ≤ ~20 nodes due to 2^n states.
  For large n: use heuristics (nearest neighbor, 2-opt, genetic algorithms).

  0-BASED node indexing.
  TC: O(2^n * n²)
  SC: O(2^n * n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

struct TSP {
    int n;
    vector<vector<int>> dist;
    vector<vector<int>> dp;
    vector<vector<int>> parent;

    TSP(int n, vector<vector<int>>& d) : n(n), dist(d),
        dp(1<<n, vector<int>(n, INF)),
        parent(1<<n, vector<int>(n, -1)) {}

    // Held-Karp DP — returns min tour cost starting and ending at src
    int solve(int src = 0) {
        dp[1<<src][src] = 0;

        for (int mask = 0; mask < (1<<n); mask++) {
            for (int u = 0; u < n; u++) {
                if (!(mask >> u & 1)) continue;     // u must be in mask
                if (dp[mask][u] == INF) continue;
                for (int v = 0; v < n; v++) {
                    if (mask >> v & 1) continue;    // v must NOT be in mask
                    if (dist[u][v] == INF) continue;
                    int newMask = mask | (1<<v);
                    int newCost = dp[mask][u] + dist[u][v];
                    if (newCost < dp[newMask][v]) {
                        dp[newMask][v] = newCost;
                        parent[newMask][v] = u;
                    }
                }
            }
        }

        int fullMask = (1<<n) - 1;
        int best = INF;
        for (int u = 0; u < n; u++) {
            if (dp[fullMask][u] != INF && dist[u][src] != INF) {
                int cost = dp[fullMask][u] + dist[u][src];
                best = min(best, cost);
            }
        }
        return best;
    }

    // Reconstruct optimal tour
    vector<int> getPath(int src = 0) {
        int fullMask = (1<<n) - 1;
        int best = INF, last = -1;
        for (int u = 0; u < n; u++) {
            if (dp[fullMask][u] != INF && dist[u][src] != INF) {
                int cost = dp[fullMask][u] + dist[u][src];
                if (cost < best) { best = cost; last = u; }
            }
        }
        if (last == -1) return {};

        vector<int> path;
        int mask = fullMask, u = last;
        while (u != -1) {
            path.push_back(u);
            int prev = parent[mask][u];
            mask ^= (1<<u);
            u = prev;
        }
        reverse(path.begin(), path.end());
        path.push_back(src);
        return path;
    }
};

// Nearest Neighbor Heuristic (greedy, fast but not optimal)
pair<int, vector<int>> nearestNeighbor(int n, vector<vector<int>>& dist, int src = 0) {
    vector<bool> visited(n, false);
    vector<int> path = {src};
    visited[src] = true;
    int cost = 0, cur = src;
    for (int step = 1; step < n; step++) {
        int next = -1, best = INF;
        for (int v = 0; v < n; v++)
            if (!visited[v] && dist[cur][v] < best) { best = dist[cur][v]; next = v; }
        cost += best;
        visited[next] = true;
        path.push_back(next);
        cur = next;
    }
    cost += dist[cur][src];
    path.push_back(src);
    return {cost, path};
}

// 2-opt improvement (swap pairs of edges to reduce cost)
int twoOpt(vector<int>& path, vector<vector<int>>& dist) {
    int n = path.size() - 1; // path[0..n-1] + path[0] at end
    bool improved = true;
    while (improved) {
        improved = false;
        for (int i = 1; i < n - 1; i++) {
            for (int j = i+1; j < n; j++) {
                int d1 = dist[path[i-1]][path[i]] + dist[path[j]][path[j+1<n?j+1:0]];
                int d2 = dist[path[i-1]][path[j]] + dist[path[i]][path[j+1<n?j+1:0]];
                if (d2 < d1) {
                    reverse(path.begin()+i, path.begin()+j+1);
                    improved = true;
                }
            }
        }
    }
    int cost = 0;
    for (int i = 0; i < n; i++) cost += dist[path[i]][path[(i+1)%n]];
    return cost;
}

int main() {
    cout << "===== TSP Held-Karp DP (0-based) =====\n";
    int n = 5;
    vector<vector<int>> dist = {
        {  0, 10,  8, 9,  7},
        { 10,  0,  5, 3,  6},
        {  8,  5,  0, 2,  9},
        {  9,  3,  2, 0,  1},
        {  7,  6,  9, 1,  0}
    };

    TSP tsp(n, dist);
    int optCost = tsp.solve(0);
    auto optPath = tsp.getPath(0);
    cout << "Optimal tour cost = " << optCost << "\n";
    cout << "Optimal tour: ";
    for (int i=0;i<(int)optPath.size();i++){if(i)cout<<"→";cout<<optPath[i];}
    cout << "\n";

    cout << "\n===== Nearest Neighbor Heuristic =====\n";
    auto [nnCost, nnPath] = nearestNeighbor(n, dist, 0);
    cout << "NN tour cost = " << nnCost << "\n";
    cout << "NN tour: ";
    for (int i=0;i<(int)nnPath.size();i++){if(i)cout<<"→";cout<<nnPath[i];}
    cout << "\n";

    cout << "\n===== 2-opt Improvement =====\n";
    auto twoOptPath = nnPath; twoOptPath.pop_back();
    int improved = twoOpt(twoOptPath, dist);
    cout << "After 2-opt: cost = " << improved << "\n";

    cout << "\n===== Small TSP (n=4) Brute Force Verification =====\n";
    int n2 = 4;
    vector<vector<int>> d2 = {{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}};
    TSP tsp2(n2, d2);
    int c2 = tsp2.solve(0);
    auto p2 = tsp2.getPath(0);
    cout << "Optimal cost = " << c2 << " (expect 80)\n";
    cout << "Tour: "; for(int i=0;i<(int)p2.size();i++){if(i)cout<<"→";cout<<p2[i];}cout<<"\n";

    // Brute force to verify
    vector<int> perm = {1,2,3};
    int bfMin = INF;
    do {
        int cost = d2[0][perm[0]];
        for (int i=0;i<2;i++) cost += d2[perm[i]][perm[i+1]];
        cost += d2[perm[2]][0];
        bfMin = min(bfMin, cost);
    } while (next_permutation(perm.begin(), perm.end()));
    cout << "Brute force min = " << bfMin << (bfMin==c2?" ✓":" ✗") << "\n";

    return 0;
}
