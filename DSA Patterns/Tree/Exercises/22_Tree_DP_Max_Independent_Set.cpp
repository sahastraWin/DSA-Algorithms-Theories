#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 22. TREE DP — MAX INDEPENDENT SET ON TREE
// ============================================================================
/*
INTUITION:
  A classic Tree DP where we maintain TWO states per node:
    dp[u][0] = max independent set in subtree of u when u is NOT selected.
    dp[u][1] = max independent set in subtree of u when u IS selected.

  RECURRENCE:
    dp[u][0]: u is not selected → each child can be either selected or not.
      dp[u][0] = sum over children v of max(dp[v][0], dp[v][1])
    dp[u][1]: u is selected → no child can be selected (independent set condition).
      dp[u][1] = 1 + sum over children v of dp[v][0]

  Answer = max(dp[root][0], dp[root][1]).

  GENERALIZATION: this "include/exclude" two-state DP works for many tree problems:
    - Minimum vertex cover: dp[u][0/1] with min instead of max.
    - Maximum matching on tree.
    - Maximum subset with constraints.

  Think: you're hiring people from a company hierarchy (tree). You can't
  hire both a manager and their direct report. At each node, decide:
  "include this person (blocking their manager and direct reports) or
  exclude them (allowing more flexibility for the rest of the subtree)?"
*/
vector<int> treeDP0, treeDP1;

void treeDPSolve(int u, int parent, vector<vector<int>>& adj, vector<int>& val) {
    treeDP0[u] = 0;       // don't include u
    treeDP1[u] = val[u];  // include u

    for (int v : adj[u]) {
        if (v == parent) continue;
        treeDPSolve(v, u, adj, val);
        treeDP0[u] += max(treeDP0[v], treeDP1[v]); // child can go either way
        treeDP1[u] += treeDP0[v];                   // child must NOT be included
    }
}

int maxIndependentSetTree(int n, vector<vector<int>>& adj, vector<int>& val) {
    treeDP0.assign(n, 0); treeDP1.assign(n, 0);
    treeDPSolve(0, -1, adj, val);
    return max(treeDP0[0], treeDP1[0]);
}
/*
  TC: O(n)  — each node and edge processed once
  SC: O(n)  — dp arrays + O(h) recursion stack
*/

int main() {
    cout << "===== 22. TREE DP (MAX INDEPENDENT SET) =====\n";
    int tdn=5; vector<vector<int>> tdadj(tdn);
    auto addTD=[&](int u,int v){tdadj[u].push_back(v);tdadj[v].push_back(u);};
    addTD(0,1);addTD(0,2);addTD(1,3);addTD(1,4);
    vector<int> nodeVals={1,2,3,4,5};
    cout << "Max independent set: " << maxIndependentSetTree(tdn,tdadj,nodeVals) << "\n"; // 12
    return 0;
}
