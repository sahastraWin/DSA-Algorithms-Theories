/*
=============================================================================
    DP PATTERN 21: TREE DIAMETER
    Category: Tree DP
    State: dp[u] = max depth/height from node u
=============================================================================
INTUITION:
  Find the longest path between any two nodes in a tree (this path is
  the "diameter"). The path may or may not pass through the root.

  TREE DP APPROACH (single DFS):
    For each node u, compute:
      height[u] = max height of u's subtree
    At each node, the diameter THROUGH u = top1 + top2
      where top1 and top2 are the two largest child heights.
    Track global maximum diameter.

  RETURNS: dp[u] = max height from node u (1 + max child height).
  The diameter is updated at each internal node.

  TWO-BFS APPROACH (alternative):
    BFS from any node, find the farthest node u.
    BFS from u, find the farthest node v.
    Distance(u, v) = diameter.

  TC: O(n)   SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

// Tree Diameter using Tree DP (adjacency list, 0-indexed)
int diameter;

int dfs(int u, int parent, vector<vector<int>>& adj) {
    int top1 = 0, top2 = 0; // two largest depths among children
    for (int v : adj[u]) {
        if (v == parent) continue;
        int childDepth = dfs(v, u, adj);
        if (childDepth > top1) { top2 = top1; top1 = childDepth; }
        else if (childDepth > top2) { top2 = childDepth; }
    }
    diameter = max(diameter, top1 + top2); // path through u
    return 1 + top1; // height of u's subtree
}

int treeDiameter(int n, vector<pair<int,int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto& [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    diameter = 0;
    dfs(0, -1, adj);
    return diameter;
}

// Diameter of Binary Tree (LeetCode-style)
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

int diameterBT;
int heightBT(TreeNode* node) {
    if (!node) return 0;
    int L = heightBT(node->left);
    int R = heightBT(node->right);
    diameterBT = max(diameterBT, L + R);
    return 1 + max(L, R);
}

int diameterOfBinaryTree(TreeNode* root) {
    diameterBT = 0;
    heightBT(root);
    return diameterBT;
}

int main() {
    cout << "Tree Diameter (adjacency list):\n";

    // Tree: 0-1-2-3-4, and 1-5
    vector<pair<int,int>> edges1 = {{0,1},{1,2},{2,3},{3,4},{1,5}};
    cout << "  Star+path tree (6 nodes): " << treeDiameter(6, edges1) << "\n"; // Expected: 4

    // Linear tree: 0-1-2-3-4
    vector<pair<int,int>> edges2 = {{0,1},{1,2},{2,3},{3,4}};
    cout << "  Linear 5-node tree: " << treeDiameter(5, edges2) << "\n"; // Expected: 4

    cout << "\nBinary Tree Diameter:\n";
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    cout << "  BT [1,2,3,4,5]: " << diameterOfBinaryTree(root) << "\n"; // Expected: 3

    return 0;
}
