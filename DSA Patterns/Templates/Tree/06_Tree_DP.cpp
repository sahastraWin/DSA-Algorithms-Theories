/*
 * TREE DP (DYNAMIC PROGRAMMING ON TREES)
 * =======================================
 * Problems Covered:
 * 1. Diameter of Binary Tree
 * 2. Maximum Path Sum (any path)
 * 3. Height of Binary Tree
 * 4. Count Nodes
 * 5. Check if Balanced
 * 6. Maximum Sum of Non-Adjacent Nodes (Tree Robbery/DP)
 * 7. Longest Univalue Path
 *
 * INTUITION:
 * ----------
 * Tree DP = Postorder + return useful info from subtrees.
 * General template:
 *   1. Recurse on children first (postorder).
 *   2. Compute answer at current node using children's results.
 *   3. Return something useful to parent (often different from
 *      what you're computing globally).
 *
 * Diameter:
 *   At each node: diameter through it = leftHeight + rightHeight.
 *   Return: max(leftH, rightH) + 1 to parent (longest path UP).
 *   Global answer = max over all nodes.
 *
 * Max Path Sum:
 *   At each node: path through it = node + leftGain + rightGain.
 *   Return: node + max(leftGain, rightGain, 0) to parent.
 *   (Can only extend in one direction going up.)
 *
 * Tree Robbery (No Adjacent):
 *   For each node, return {robThis, skipThis}.
 *   robThis  = node->val + skipLeft + skipRight
 *   skipThis = max(robLeft, skipLeft) + max(robRight, skipRight)
 *
 * TC: O(N) for all problems - each node visited once
 * SC: O(H) recursion stack
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// -------------------------------------------------------
// 1. HEIGHT OF BINARY TREE
// -------------------------------------------------------
int height(TreeNode* root) {
    if (!root) return 0;
    return 1 + max(height(root->left), height(root->right));
}

// -------------------------------------------------------
// 2. DIAMETER OF BINARY TREE
// Longest path between any two nodes (in edges)
// -------------------------------------------------------
int diameter = 0;

int heightForDiameter(TreeNode* root) {
    if (!root) return 0;
    int lh = heightForDiameter(root->left);
    int rh = heightForDiameter(root->right);
    diameter = max(diameter, lh + rh); // path through this node
    return 1 + max(lh, rh);           // return height to parent
}

int diameterOfBinaryTree(TreeNode* root) {
    diameter = 0;
    heightForDiameter(root);
    return diameter;
}

// -------------------------------------------------------
// 3. MAXIMUM PATH SUM (any node to any node)
// -------------------------------------------------------
int maxSum = INT_MIN;

int maxGain(TreeNode* root) {
    if (!root) return 0;
    int leftGain  = max(0, maxGain(root->left));  // ignore negative
    int rightGain = max(0, maxGain(root->right));
    maxSum = max(maxSum, root->val + leftGain + rightGain);
    return root->val + max(leftGain, rightGain); // can only pick one path going up
}

int maxPathSum(TreeNode* root) {
    maxSum = INT_MIN;
    maxGain(root);
    return maxSum;
}

// -------------------------------------------------------
// 4. CHECK IF BALANCED
// Return height; -1 means unbalanced
// -------------------------------------------------------
int checkBalanced(TreeNode* root) {
    if (!root) return 0;
    int lh = checkBalanced(root->left);
    int rh = checkBalanced(root->right);
    if (lh == -1 || rh == -1) return -1;
    if (abs(lh - rh) > 1)    return -1;
    return 1 + max(lh, rh);
}

bool isBalanced(TreeNode* root) {
    return checkBalanced(root) != -1;
}

// -------------------------------------------------------
// 5. COUNT NODES
// -------------------------------------------------------
int countNodes(TreeNode* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Count nodes optimized for COMPLETE binary tree: O(log^2 N)
int countNodesComplete(TreeNode* root) {
    if (!root) return 0;
    int lh = 0, rh = 0;
    TreeNode* l = root, *r = root;
    while (l) { lh++; l = l->left;  }
    while (r) { rh++; r = r->right; }
    if (lh == rh) return (1 << lh) - 1; // perfect tree
    return 1 + countNodesComplete(root->left) + countNodesComplete(root->right);
}

// -------------------------------------------------------
// 6. TREE ROBBERY (Max sum, no two adjacent nodes)
// Return {robThis, skipThis}
// -------------------------------------------------------
pair<int,int> robHelper(TreeNode* root) {
    if (!root) return {0, 0};
    auto [robL, skipL] = robHelper(root->left);
    auto [robR, skipR] = robHelper(root->right);
    int robThis  = root->val + skipL + skipR;          // rob this, must skip children
    int skipThis = max(robL, skipL) + max(robR, skipR); // skip this, children are free
    return {robThis, skipThis};
}

int rob(TreeNode* root) {
    auto [robRoot, skipRoot] = robHelper(root);
    return max(robRoot, skipRoot);
}

// -------------------------------------------------------
// 7. LONGEST UNIVALUE PATH
// Longest path where all nodes have same value
// -------------------------------------------------------
int longestUnival = 0;

int univalHelper(TreeNode* root) {
    if (!root) return 0;
    int lLen = univalHelper(root->left);
    int rLen = univalHelper(root->right);
    int leftExtend  = (root->left  && root->left->val  == root->val) ? lLen + 1 : 0;
    int rightExtend = (root->right && root->right->val == root->val) ? rLen + 1 : 0;
    longestUnival = max(longestUnival, leftExtend + rightExtend);
    return max(leftExtend, rightExtend);
}

int longestUnivaluePath(TreeNode* root) {
    longestUnival = 0;
    univalHelper(root);
    return longestUnival;
}

// -------------------------------------------------------
// 8. MINIMUM DEPTH (distance to nearest leaf)
// -------------------------------------------------------
int minDepth(TreeNode* root) {
    if (!root) return 0;
    if (!root->left && !root->right) return 1;
    if (!root->left)  return 1 + minDepth(root->right);
    if (!root->right) return 1 + minDepth(root->left);
    return 1 + min(minDepth(root->left), minDepth(root->right));
}

// Helper
TreeNode* insertBST(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left  = insertBST(root->left, val);
    else                 root->right = insertBST(root->right, val);
    return root;
}

int main() {
    // Tree:   -10
    //         /  \
    //        9   20
    //            / \
    //           15   7
    TreeNode* root = new TreeNode(-10);
    root->left  = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left  = new TreeNode(15);
    root->right->right = new TreeNode(7);

    cout << "Height:        " << height(root) << "\n";
    cout << "Diameter:      " << diameterOfBinaryTree(root) << "\n";
    cout << "Max Path Sum:  " << maxPathSum(root) << "\n";
    cout << "Is Balanced:   " << isBalanced(root) << "\n";
    cout << "Count Nodes:   " << countNodes(root) << "\n";
    cout << "Min Depth:     " << minDepth(root) << "\n";

    // Tree for robbery: [3,2,3,null,3,null,1]
    TreeNode* robRoot = new TreeNode(3);
    robRoot->left  = new TreeNode(2);
    robRoot->right = new TreeNode(3);
    robRoot->left->right  = new TreeNode(3);
    robRoot->right->right = new TreeNode(1);
    cout << "Max Rob Sum:   " << rob(robRoot) << "\n"; // 7

    // Univalue path: [5,4,5,1,1,5]
    TreeNode* uRoot = new TreeNode(5);
    uRoot->left  = new TreeNode(4);
    uRoot->right = new TreeNode(5);
    uRoot->left->left  = new TreeNode(1);
    uRoot->left->right = new TreeNode(1);
    uRoot->right->right = new TreeNode(5);
    cout << "Longest Unival Path: " << longestUnivaluePath(uRoot) << "\n"; // 2

    return 0;
}

/*
 * TC ANALYSIS:
 * Height:                O(N)
 * Diameter:              O(N)
 * Max Path Sum:          O(N)
 * Is Balanced:           O(N)
 * Count Nodes (general): O(N)
 * Count Nodes (complete): O(log^2 N)
 * Tree Robbery:          O(N)
 * Longest Unival Path:   O(N)
 * Min Depth:             O(N)
 *
 * SC ANALYSIS:
 * All above: O(H) recursion stack
 *   Balanced: O(log N)
 *   Skewed:   O(N)
 */
