/*
 * ============================================================
 * QUESTION: Maximum Weighted Independent Set on a Tree
 * ============================================================
 * Given a tree with n nodes (0-indexed) and a weight val[i] for
 * each node, select a SUBSET of nodes such that:
 *   1. No two adjacent (directly connected) nodes are selected.
 *   2. The SUM OF WEIGHTS of selected nodes is MAXIMIZED.
 *
 * Example:
 *   n = 7, values = [1, 2, 3, 4, 5, 6, 7]
 *   Edges: 0-1, 0-2, 1-3, 1-4, 2-5, 2-6
 *   Tree:
 *         0(1)
 *        / \
 *      1(2) 2(3)
 *      / \   / \
 *    3(4)4(5)5(6)6(7)
 *   Output: 22  (select nodes 3,4,5,6 and 0 → 4+5+6+7+1=23 NO, check adjacency)
 *   (Select 3,4,5,6 = leaves = 4+5+6+7=22; or select 1,2 = 2+3=5, with 3,4,5,6 no)
 *   (Actually select 3,4,5,6 (non-adj) + 0 → 0 is adj to 1,2 not 3,4,5,6 → valid! = 23)
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - For each node u, two choices: TAKE it or SKIP it.
 * - dp[u][1] = max sum in subtree of u, TAKING node u.
 * - dp[u][0] = max sum in subtree of u, NOT taking node u.
 *
 * - If we TAKE u (state 1):
 *     → We CANNOT take any child v.
 *     dp[u][1] = val[u] + sum over children v: dp[v][0]
 *
 * - If we DON'T take u (state 0):
 *     → For each child v, we CAN choose either option (whichever is better).
 *     dp[u][0] = sum over children v: max(dp[v][0], dp[v][1])
 *
 * - Root the tree at node 0. Run DFS.
 * - Process children BEFORE the parent (post-order DFS).
 * - Answer = max(dp[0][0], dp[0][1]).
 *
 * - Key insight: The choice for parent u constrains children,
 *   but not grandchildren. This is why DP with 2 states suffices.
 *
 * ============================================================
 * TC: O(n)   — each node visited once in DFS
 * SC: O(n)   — dp array + adjacency list + recursion stack depth O(n)
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<int> adj[MAXN];
long long val[MAXN];
long long dp[MAXN][2]; // dp[u][0] = skip u, dp[u][1] = take u

void dfs(int u, int parent)
{
    dp[u][0] = 0;
    dp[u][1] = val[u];

    for (int v : adj[u])
    {
        if (v == parent)
            continue; // avoid going back to parent

        dfs(v, u);

        // Take u → must skip all children
        dp[u][1] += dp[v][0];

        // Skip u → take best of each child independently
        dp[u][0] += max(dp[v][0], dp[v][1]);
    }
}

int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> val[i];

    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(0, -1); // root at node 0

    cout << max(dp[0][0], dp[0][1]) << "\n";
    return 0;
}
