#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> adj[100005];
int val[100005];
int dp[100005][2]; // dp[v][0/1] = max IS value in v's subtree

void dfs(int v, int parent) {
    dp[v][0] = 0;
    dp[v][1] = val[v];

    for (int child : adj[v]) {
        if (child == parent) continue;
        dfs(child, v);

        dp[v][0] += max(dp[child][0], dp[child][1]); // v skipped: child is free
        dp[v][1] += dp[child][0];                    // v taken: child must be skipped
    }
}

int maxIndependentSetOnTree() {
    dfs(0, -1);
    return max(dp[0][0], dp[0][1]);
}

int main() {
    n = 5;
    int edges[4][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}};
    for (auto& edge : edges) {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]);
    }
    int values[5] = {3, 2, 1, 10, 5};
    for (int i = 0; i < n; i++) val[i] = values[i];

    cout << maxIndependentSetOnTree() << "\n"; // 18 (nodes 0, 3, 4)
    return 0;
}

/*
🧠 INTUITION:
Each node is either selected or not. If selected, all its children must be
unselected. If not selected, each child independently picks its better state.
Combine child answers on the way back up.

⏱️ TC / SC:
Time O(n), Space O(n)
*/
