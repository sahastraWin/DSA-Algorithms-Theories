#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

long long countPaths(int n, vector<vector<int>>& edges) {
    vector<vector<int>> adj(n);
    vector<int> indegree(n, 0);

    for (auto& edge : edges) {
        adj[edge[0]].push_back(edge[1]);
        indegree[edge[1]]++;
    }

    // dp[v] = number of paths from node 0 to node v
    vector<long long> dp(n, 0);
    dp[0] = 1;

    queue<int> topoQueue;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0) topoQueue.push(i);

    while (!topoQueue.empty()) {
        int u = topoQueue.front();
        topoQueue.pop();

        for (int v : adj[u]) {
            dp[v] = (dp[v] + dp[u]) % MOD;
            if (--indegree[v] == 0) topoQueue.push(v);
        }
    }
    return dp[n - 1];
}

int main() {
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 3}, {3, 4}};
    cout << countPaths(5, edges) << "\n"; // 3
    return 0;
}

/*
🧠 INTUITION:
Paths to v = sum of paths to each predecessor u. Topological order ensures
dp[u] is complete before it is pushed forward.

⏱️ TC / SC:
Time O(V + E), Space O(V + E)
*/
