/*
 * Maximum Independent Set on Tree
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> dp;  // dp[node][0/1]
vector<vector<int>> adj;

void dfs(int node, int parent) {
    dp[node][0] = 0;
    dp[node][1] = 1;
    for (int child : adj[node]) {
        if (child == parent) continue;
        dfs(child, node);
        dp[node][0] += max(dp[child][0], dp[child][1]);
        dp[node][1] += dp[child][0];
    }
}

int maxIndependentSet(int n) {
    dp.assign(n, vector<int>(2, 0));
    dfs(0, -1);
    return max(dp[0][0], dp[0][1]);
}

int main() {
    adj = {{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    assert(maxIndependentSet(5) == 3);
    cout << "Maximum Independent Set on Tree: all checks passed\n";
    return 0;
}
