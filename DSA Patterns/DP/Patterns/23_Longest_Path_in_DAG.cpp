#include <bits/stdc++.h>
using namespace std;

int longestPathDAG(int n, vector<vector<pair<int, int>>>& adj) {
    // adj[u] = list of (v, weight) for an edge u -> v
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++)
        for (auto& [v, weight] : adj[u]) indegree[v]++;

    queue<int> topoQueue; // Kahn's algorithm
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0) topoQueue.push(i);

    // dp[v] = length of the longest path ending at v
    vector<int> dp(n, 0);

    while (!topoQueue.empty()) {
        int u = topoQueue.front();
        topoQueue.pop();

        for (auto& [v, weight] : adj[u]) {
            dp[v] = max(dp[v], dp[u] + weight);
            if (--indegree[v] == 0) topoQueue.push(v);
        }
    }
    return *max_element(dp.begin(), dp.end());
}

int main() {
    int n = 5;
    vector<vector<pair<int, int>>> adj(n);
    adj[0] = {{1, 2}, {2, 4}};
    adj[1] = {{3, 3}};
    adj[2] = {{3, 2}};
    adj[3] = {{4, 5}};

    cout << longestPathDAG(n, adj) << "\n"; // 11 (0 -> 2 -> 3 -> 4)
    return 0;
}

/*
🧠 INTUITION:
Topological order guarantees every predecessor of v is finalized before v is
processed, so dp[v] can safely take the best over its incoming edges.

⏱️ TC / SC:
Time O(V + E), Space O(V)
*/
