/*
=============================================================================
    DP PATTERN 22: MAXIMUM PATH SUM (TREE)
    Category: Tree DP
    State: max(left_gain + right_gain + node.val)
=============================================================================
INTUITION:
  Find the maximum sum path between any two nodes in a binary tree.
  The path can go up and then down (does not need to pass through root).
  Node values can be negative.

  TREE DP APPROACH:
    For each node, compute the "gain" going downward into one subtree:
      gain(node) = max(0, node.val + max(gain(left), gain(right)))
      (0 means we don't continue into a negative subtree)

    At each node, candidate path through it = node.val + gain(left) + gain(right)
    Update global max with this candidate.

    Return gain(node) to parent (only one arm, not both — can't branch up).

  NOTE: gain returns 0 if subtree would decrease our sum (ignore bad branches).

  TC: O(n)   SC: O(n) recursion stack
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

int globalMax;

// Returns max gain going DOWN from this node (single path)
int maxGain(TreeNode* node) {
    if (!node) return 0;
    int leftGain  = max(0, maxGain(node->left));  // ignore if negative
    int rightGain = max(0, maxGain(node->right));
    // Path through this node uses both arms
    globalMax = max(globalMax, node->val + leftGain + rightGain);
    // Return only one arm (can't branch when returning to parent)
    return node->val + max(leftGain, rightGain);
}

int maxPathSum(TreeNode* root) {
    globalMax = INT_MIN;
    maxGain(root);
    return globalMax;
}

// For a general tree (not binary), same approach
int globalMaxGeneral;
int maxGainGeneral(int u, int parent, vector<vector<pair<int,int>>>& adj) {
    // adj[u] = {child, weight}
    vector<int> gains;
    for (auto [v, w] : adj[u]) {
        if (v == parent) continue;
        gains.push_back(max(0, w + maxGainGeneral(v, u, adj)));
    }
    // Sort descending, take top two for path through u
    sort(gains.rbegin(), gains.rend());
    int pathVal = 0; // value of node u (if nodes have values, add here)
    for (int i = 0; i < min(2, (int)gains.size()); i++) pathVal += gains[i];
    globalMaxGeneral = max(globalMaxGeneral, pathVal);
    return gains.empty() ? 0 : gains[0];
}

int main() {
    cout << "Maximum Path Sum in Binary Tree:\n";

    // Tree: -10 -> {9, 20->{15,7}}
    TreeNode* root1 = new TreeNode(-10);
    root1->left = new TreeNode(9);
    root1->right = new TreeNode(20);
    root1->right->left = new TreeNode(15);
    root1->right->right = new TreeNode(7);
    cout << "  [-10, 9, 20, null, null, 15, 7]: " << maxPathSum(root1) << "\n"; // Expected: 42

    // Tree: 1 -> {2, 3}
    TreeNode* root2 = new TreeNode(1);
    root2->left = new TreeNode(2);
    root2->right = new TreeNode(3);
    cout << "  [1, 2, 3]: " << maxPathSum(root2) << "\n"; // Expected: 6

    // Single negative node
    TreeNode* root3 = new TreeNode(-3);
    cout << "  [-3]: " << maxPathSum(root3) << "\n"; // Expected: -3

    return 0;
}
