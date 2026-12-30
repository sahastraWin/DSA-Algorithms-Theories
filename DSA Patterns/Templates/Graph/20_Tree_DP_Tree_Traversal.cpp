/*
===========================================================
PROBLEM:
Tree DP problems: compute values for each subtree and combine.

Problems covered:
1. Diameter of a tree (longest path between any two nodes)
2. Height of each subtree
3. Count nodes in each subtree
4. Maximum path sum in binary tree
5. Rerooting DP (compute answer for every node as root)
6. Tree traversal: preorder, inorder, postorder

Tree is given as adjacency list (0-indexed, undirected).
Root is node 0.

===========================================================
INTUITION (How to think):

TREE DP GENERAL PATTERN:
- DFS from root.
- At each node, first recurse into children (get their answers).
- Then combine children's results to compute current node's answer.
- Return the value needed by the parent.

DIAMETER:
- At each node, diameter passing through it = longest path to
  leaf in left subtree + longest path to leaf in right subtree.
- Return: max depth in subtree (for parent to use).
- Track global max of (left_depth + right_depth) across all nodes.

REROOTING DP:
- Round 1 (DFS down): compute dp[u] = answer for subtree of u.
- Round 2 (DFS up): recompute considering the "upward" direction too.
- Useful when the answer for each node depends on the full tree,
  not just its subtree.

===========================================================
TIME  COMPLEXITY: O(N) — each node visited once in DFS
SPACE COMPLEXITY: O(N) — dp arrays + recursion stack O(height)
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== TREE SETUP ==========
int N;
vector<vector<int>> adj;
vector<int> depth, subtreeSize, dp;
int diameter = 0;

// ========== 1. HEIGHT AND SUBTREE SIZE ==========
void dfsHeight(int u, int parent) {
    depth[u] = (parent == -1) ? 0 : depth[parent] + 1;
    subtreeSize[u] = 1;

    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v != parent) {
            dfsHeight(v, u);
            subtreeSize[u] += subtreeSize[v];
        }
    }
}

// ========== 2. DIAMETER ==========
// Returns: max depth (distance to farthest leaf in subtree)
int dfsDiameter(int u, int parent) {
    int maxDepth1 = 0, maxDepth2 = 0; // top 2 depths among children

    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v != parent) {
            int childDepth = dfsDiameter(v, u) + 1;
            if (childDepth >= maxDepth1) {
                maxDepth2 = maxDepth1;
                maxDepth1 = childDepth;
            } else if (childDepth > maxDepth2) {
                maxDepth2 = childDepth;
            }
        }
    }

    diameter = max(diameter, maxDepth1 + maxDepth2);
    return maxDepth1;
}

// ========== 3. MAX SUM PATH (any path, not just root-to-leaf) ==========
int maxPathSum = INT_MIN;

int dfsMaxPath(int u, int parent, vector<int>& val) {
    int best = val[u]; // path containing only this node

    int maxChild = 0; // best positive extension from any child
    int maxChild2 = 0;

    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v == parent) continue;
        int childGain = max(0, dfsMaxPath(v, u, val));
        if (childGain >= maxChild) { maxChild2 = maxChild; maxChild = childGain; }
        else if (childGain > maxChild2) maxChild2 = childGain;
    }

    maxPathSum = max(maxPathSum, val[u] + maxChild + maxChild2);
    return val[u] + maxChild; // return best single-direction extension
}

// ========== 4. REROOTING DP ==========
// Example: for each node as root, find sum of distances to all other nodes
vector<int> distSum; // distSum[u] = sum of distances from u to all other nodes (u as root)

// First pass: compute distSum[0] and subtree sizes
int dfsDown(int u, int par) {
    subtreeSize[u] = 1;
    distSum[u] = 0;
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v != par) {
            dfsDown(v, u);
            subtreeSize[u] += subtreeSize[v];
            distSum[u] += distSum[v] + subtreeSize[v]; // each node in v's subtree is 1 farther
        }
    }
    return distSum[u];
}

// Second pass: reroot from parent to child
void dfsUp(int u, int par) {
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v != par) {
            // When we move root from u to v:
            // nodes in v's subtree get 1 closer (subtreeSize[v] nodes)
            // nodes NOT in v's subtree get 1 farther (N - subtreeSize[v] nodes)
            distSum[v] = distSum[u] - subtreeSize[v] + (N - subtreeSize[v]);
            dfsUp(v, u);
        }
    }
}

// ========== 5. TREE TRAVERSALS (for rooted binary-ish tree via adj) ==========
void preorder(int u, int par, vector<int>& result) {
    result.push_back(u); // visit first
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v != par) preorder(v, u, result);
    }
}

void postorder(int u, int par, vector<int>& result) {
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v != par) postorder(v, u, result);
    }
    result.push_back(u); // visit last
}

// Level order (BFS)
vector<vector<int>> levelOrder(int root) {
    vector<vector<int>> levels;
    queue<pair<int,int>> q;
    q.push({root, -1});
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            auto [u, par] = q.front(); q.pop();
            level.push_back(u);
            for (int v : adj[u])
                if (v != par) q.push({v, u});
        }
        levels.push_back(level);
    }
    return levels;
}

int main() {
    N = 7;
    adj.resize(N);
    depth.resize(N); subtreeSize.resize(N); dp.resize(N); distSum.resize(N);

    auto addEdge = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(1,4); addEdge(2,5); addEdge(2,6);

    // Height and subtree size
    dfsHeight(0, -1);
    cout << "Subtree sizes: ";
    for (int i = 0; i < N; i++) cout << subtreeSize[i] << " ";
    cout << "\n";

    // Diameter
    diameter = 0;
    dfsDiameter(0, -1);
    cout << "Diameter: " << diameter << "\n";

    // Max path sum
    vector<int> val = {-10, 9, 20, -3, -4, 15, 7};
    maxPathSum = INT_MIN;
    dfsMaxPath(0, -1, val);
    cout << "Max path sum: " << maxPathSum << "\n";

    // Rerooting: sum of distances
    dfsDown(0, -1);
    dfsUp(0, -1);
    cout << "Sum of distances from each node: ";
    for (int i = 0; i < N; i++) cout << distSum[i] << " ";
    cout << "\n";

    // Preorder
    vector<int> pre;
    preorder(0, -1, pre);
    cout << "Preorder: ";
    for (int x : pre) cout << x << " ";
    cout << "\n";

    // Level order
    auto levels = levelOrder(0);
    cout << "Level order: ";
    for (auto& lvl : levels) { for (int x : lvl) cout << x << " "; cout << "| "; }
    cout << "\n";

    return 0;
}
