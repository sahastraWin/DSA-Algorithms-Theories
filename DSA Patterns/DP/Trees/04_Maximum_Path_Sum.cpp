/*
 * Problem: Given a weighted tree (node values, can be negative),
 * find the maximum sum path between any two nodes.
 *
 * Input:
 * 5
 * Node values: -3 2 4 -1 3
 * Edges (0-indexed):
 * 0 1
 * 0 2
 * 1 3
 * 1 4
 *
 * Output: 6  (path 2-0-1-4: 4 + (-3) + 2 + 3 = 6)
 * Compare: node 2 alone = 4, path 3-1-4 = -1+2+3 = 4, path 1-4 = 5
 *
 * Intuition:
 * - Same idea as diameter but with weights
 * - dp[node] = max sum path starting AT node going downward
 * - dp[node] = val[node] + max(0, max(dp[child]))
 *   (take 0 if all children give negative contribution)
 * - At each node: ans candidate = val[node] + top1_child + top2_child
 *   where top child contribution = max(0, dp[child])
 * - Global answer = max over all such candidates
 *
 * EDGE CASE: Path can be a single node (when all paths give negative sum)
 * EDGE CASE: dp contributions from children should be clamped to 0 (don't take negative paths)
 *
 * TC: O(N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int val[MAXN];
long long dp[MAXN];  // max downward path sum from node
long long ans;
int n;

void dfs(int node, int par) {
    dp[node] = val[node];

    long long top1 = 0, top2 = 0;  // best two child contributions (clamped to 0)

    for (int child : adj[node]) {
        if (child == par) continue;
        dfs(child, node);

        long long contrib = max(0LL, dp[child]);  // don't take negative paths

        if (contrib >= top1) {
            top2 = top1;
            top1 = contrib;
        } else if (contrib > top2) {
            top2 = contrib;
        }
    }

    dp[node] = val[node] + top1;  // best downward path from this node
    ans = max(ans, val[node] + top1 + top2);  // path through this node
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> val[i];
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    ans = LLONG_MIN;
    dfs(0, -1);
    cout << ans << "\n";
}
