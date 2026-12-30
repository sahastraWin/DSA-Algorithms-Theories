/*
=============================================================================
  BITMASK DP — DP Over Subsets
=============================================================================
  INTUITION:
  When n ≤ 20, a BITMASK can represent the "state" of which elements have
  been chosen/visited. We do DP over all 2^n states.

  Classic example: ASSIGNMENT PROBLEM
    State: mask = "which tasks have been assigned so far"
    Worker index = popcount(mask)  (we assign tasks in order of workers)
    Transition: assign any unassigned task to the current worker.

  Classic example: TSP (Travelling Salesman Problem)
    State: (mask, v) = "visited the nodes in mask, currently at v"
    Transition: dp[mask|(1<<u)][u] = min(dp[mask][v] + dist[v][u])

  The key insight: a bitmask IS the DP state.
  Instead of exponential enumeration, we fill a table of size 2^n × n.

  Think: the bitmask is a "snapshot" — which elements have been processed.
  Build the DP table from smaller subsets to larger ones.

  Assignment DP: TC: O(2^n * n), SC: O(2^n)
  TSP:           TC: O(2^n * n^2), SC: O(2^n * n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// Assignment Problem: minimum cost to assign n tasks to n workers
// cost[i][j] = cost of assigning task j to worker i
int assignmentDP(vector<vector<int>>& cost) {
    int n = cost.size();
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INF) continue;
        int worker = __builtin_popcount(mask); // next worker index
        if (worker == n) continue;
        for (int task = 0; task < n; task++) {
            if (!((mask >> task) & 1)) { // task not yet assigned
                int newMask = mask | (1 << task);
                dp[newMask] = min(dp[newMask], dp[mask] + cost[worker][task]);
            }
        }
    }
    return dp[(1 << n) - 1];
}

// TSP: minimum cost Hamiltonian cycle starting and ending at node 0
int tsp(vector<vector<int>>& dist) {
    int n = dist.size();
    // dp[mask][v] = min cost to visit all nodes in mask, ending at v
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0; // start at node 0, visited = {0}
    for (int mask = 1; mask < (1 << n); mask++) {
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] == INF) continue;
            if (!((mask >> v) & 1)) continue; // v must be in mask
            for (int u = 0; u < n; u++) {
                if ((mask >> u) & 1) continue; // u already visited
                if (dist[v][u] == INF) continue;
                int newMask = mask | (1 << u);
                dp[newMask][u] = min(dp[newMask][u], dp[mask][v] + dist[v][u]);
            }
        }
    }
    int full = (1 << n) - 1;
    int ans = INF;
    for (int v = 1; v < n; v++)
        if (dist[v][0] != INF)
            ans = min(ans, dp[full][v] + dist[v][0]);
    return ans;
}

// Maximum XOR of any subset — brute force bitmask
int maxSubsetXOR(vector<int>& arr) {
    int n = arr.size();
    int maxXOR = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int xorVal = 0;
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) xorVal ^= arr[i];
        maxXOR = max(maxXOR, xorVal);
    }
    return maxXOR;
}

// Maximum number of tasks achievable with available time
// dp[mask] = minimum time to complete all tasks in mask
int maxTasksCover(vector<int>& time, int T) {
    int n = time.size();
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INF) continue;
        for (int i = 0; i < n; i++) {
            if (!((mask >> i) & 1)) {
                int nm = mask | (1 << i);
                if (dp[mask] + time[i] <= T)
                    dp[nm] = min(dp[nm], dp[mask] + time[i]);
            }
        }
    }
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++)
        if (dp[mask] != INF)
            best = max(best, __builtin_popcount(mask));
    return best;
}

int main() {
    cout << "===== Assignment Problem =====\n";
    // Workers 0,1,2 assigned to tasks 0,1,2
    // cost[worker][task]
    vector<vector<int>> cost = {{9,2,7},{6,4,3},{5,8,1}};
    cout << "Cost matrix:\n";
    for (auto& row : cost) { for (int x : row) cout << x << " "; cout << "\n"; }
    cout << "Min assignment cost = " << assignmentDP(cost) << "\n"; // 7: 0→1, 1→2, 2→0

    cout << "\n===== TSP (Travelling Salesman) =====\n";
    // 4 cities, distances (INF = no direct path)
    vector<vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    cout << "Min Hamiltonian cycle = " << tsp(dist) << "\n"; // 80

    cout << "\n===== Max Subset XOR =====\n";
    vector<int> arr = {1, 2, 3};
    cout << "Max XOR from {1,2,3} = " << maxSubsetXOR(arr) << "\n"; // 3
    vector<int> arr2 = {3, 5, 6, 7};
    cout << "Max XOR from {3,5,6,7} = " << maxSubsetXOR(arr2) << "\n"; // 7

    cout << "\n===== Max Tasks in Time Budget =====\n";
    vector<int> times = {3, 1, 4, 2, 5};
    int budget = 7;
    cout << "Task times: 3 1 4 2 5, budget=" << budget << "\n";
    cout << "Max tasks completable = " << maxTasksCover(times, budget) << "\n"; // 3 (1+2+4)

    return 0;
}
