/*
 * LEAF-LEVEL PROBLEMS
 * ===================
 * Problems Covered:
 * 1. Count Leaf Nodes
 * 2. Sum of Leaf Nodes
 * 3. Leaf Similar Trees (same leaf sequence)
 * 4. Deepest Leaves Sum
 * 5. Minimum Leaf Depth
 * 6. Longest Path to Leaf
 * 7. Remove Leaf Nodes with Target Value
 * 8. Number of Good Leaf Node Pairs (distance <= d)
 *
 * INTUITION:
 * ----------
 * Leaf node = node with NO children (both left and right are null).
 * Always check: if (!root->left && !root->right) -> leaf.
 *
 * Leaf-Similar Trees:
 *   Collect leaf sequences of both trees using DFS,
 *   then compare the two sequences.
 *
 * Deepest Leaves Sum:
 *   BFS: last level's sum. OR DFS with max depth tracking:
 *   If we reach a leaf at a deeper depth, reset the sum.
 *   If same depth as max, add to sum.
 *
 * Remove Leaf Nodes with Target:
 *   Postorder: process children before parent.
 *   After removing target leaves from children, the parent
 *   might itself become a leaf with target value -> remove it too.
 *
 * Good Leaf Pairs:
 *   At each node, return list of distances from that node to leaves below.
 *   For each pair (one from left, one from right), if distance <= d, count it.
 *   Distance between two leaves through LCA =
 *     dist(leaf1, LCA) + dist(leaf2, LCA)
 *
 * TC: O(N) for most leaf problems, O(N*d) for good leaf pairs
 * SC: O(H) for DFS stack, O(L) for leaf sequence (L = #leaves)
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
// 1. COUNT LEAF NODES
// -------------------------------------------------------
int countLeaves(TreeNode* root) {
    if (!root) return 0;
    if (!root->left && !root->right) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

// -------------------------------------------------------
// 2. SUM OF LEAF NODES
// -------------------------------------------------------
int sumLeaves(TreeNode* root) {
    if (!root) return 0;
    if (!root->left && !root->right) return root->val;
    return sumLeaves(root->left) + sumLeaves(root->right);
}

// -------------------------------------------------------
// 3. LEAF-SIMILAR TREES
// DFS to collect leaf sequence
// -------------------------------------------------------
void collectLeaves(TreeNode* root, vector<int>& leaves) {
    if (!root) return;
    if (!root->left && !root->right) { leaves.push_back(root->val); return; }
    collectLeaves(root->left,  leaves);
    collectLeaves(root->right, leaves);
}

bool leafSimilar(TreeNode* root1, TreeNode* root2) {
    vector<int> l1, l2;
    collectLeaves(root1, l1);
    collectLeaves(root2, l2);
    return l1 == l2;
}

// -------------------------------------------------------
// 4. DEEPEST LEAVES SUM
// DFS: track max depth seen so far
// -------------------------------------------------------
int maxDepthSeen = 0;
int deepestSum   = 0;

void deepestLeavesDFS(TreeNode* root, int depth) {
    if (!root) return;
    if (!root->left && !root->right) {
        if (depth > maxDepthSeen) {
            maxDepthSeen = depth;
            deepestSum   = root->val; // reset: new deepest level
        } else if (depth == maxDepthSeen) {
            deepestSum += root->val;  // same level: accumulate
        }
        return;
    }
    deepestLeavesDFS(root->left,  depth + 1);
    deepestLeavesDFS(root->right, depth + 1);
}

int deepestLeavesSum(TreeNode* root) {
    maxDepthSeen = 0; deepestSum = 0;
    deepestLeavesDFS(root, 0);
    return deepestSum;
}

// Alternative: BFS - last level sum
int deepestLeavesSumBFS(TreeNode* root) {
    if (!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    int levelSum = 0;
    while (!q.empty()) {
        int sz = q.size();
        levelSum = 0;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            levelSum += node->val;
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return levelSum;
}

// -------------------------------------------------------
// 5. REMOVE LEAF NODES WITH TARGET VALUE
// Postorder: after removing target leaves, parent might become leaf
// -------------------------------------------------------
TreeNode* removeLeafNodes(TreeNode* root, int target) {
    if (!root) return nullptr;
    root->left  = removeLeafNodes(root->left,  target);
    root->right = removeLeafNodes(root->right, target);
    // After cleanup, is this node now a leaf with target value?
    if (!root->left && !root->right && root->val == target)
        return nullptr;
    return root;
}

// -------------------------------------------------------
// 6. COUNT GOOD LEAF NODE PAIRS (distance <= d)
// Return vector of distances from current node to its leaves
// -------------------------------------------------------
int goodPairsCount = 0;

vector<int> countGoodLeafPairs(TreeNode* root, int d) {
    if (!root) return {};
    if (!root->left && !root->right) return {1}; // distance 1 to itself from parent

    vector<int> leftDists  = countGoodLeafPairs(root->left,  d);
    vector<int> rightDists = countGoodLeafPairs(root->right, d);

    // Check all pairs (one from left, one from right)
    for (int ld : leftDists)
        for (int rd : rightDists)
            if (ld + rd <= d) goodPairsCount++;

    // Increment all distances by 1 (going up one level)
    vector<int> result;
    for (int x : leftDists)  if (x + 1 <= d) result.push_back(x + 1);
    for (int x : rightDists) if (x + 1 <= d) result.push_back(x + 1);
    return result;
}

int countPairs(TreeNode* root, int distance) {
    goodPairsCount = 0;
    countGoodLeafPairs(root, distance);
    return goodPairsCount;
}

// -------------------------------------------------------
// 7. LONGEST PATH FROM ROOT TO A LEAF
// -------------------------------------------------------
int longestRootToLeaf(TreeNode* root) {
    if (!root) return 0;
    if (!root->left && !root->right) return 1;
    if (!root->left)  return 1 + longestRootToLeaf(root->right);
    if (!root->right) return 1 + longestRootToLeaf(root->left);
    return 1 + max(longestRootToLeaf(root->left), longestRootToLeaf(root->right));
}

// Helper
TreeNode* build(vector<int>& a, int i) {
    if (i >= (int)a.size() || a[i] == -1) return nullptr;
    TreeNode* r = new TreeNode(a[i]);
    r->left  = build(a, 2*i+1);
    r->right = build(a, 2*i+2);
    return r;
}

int main() {
    // Tree:   1
    //        / \
    //       2   3
    //      / \   \
    //     4   5   6
    vector<int> arr = {1, 2, 3, 4, 5, -1, 6};
    TreeNode* root = build(arr, 0);

    cout << "Leaf Count:       " << countLeaves(root) << "\n";  // 3
    cout << "Leaf Sum:         " << sumLeaves(root) << "\n";    // 4+5+6=15
    cout << "Deepest Sum DFS:  " << deepestLeavesSum(root) << "\n"; // 4+5+6=15
    cout << "Deepest Sum BFS:  " << deepestLeavesSumBFS(root) << "\n";
    cout << "Longest to Leaf:  " << longestRootToLeaf(root) << "\n"; // 3

    // Leaf-similar
    TreeNode* r1 = build(arr, 0);
    TreeNode* r2 = build(arr, 0);
    cout << "Leaf Similar:     " << leafSimilar(r1, r2) << "\n"; // 1

    // Remove leaves with value 1
    // Tree: 1 -> 1 -> 1 -> 2
    TreeNode* remRoot = new TreeNode(1);
    remRoot->right = new TreeNode(1);
    remRoot->right->left  = new TreeNode(1);
    remRoot->right->right = new TreeNode(2);
    TreeNode* removed = removeLeafNodes(remRoot, 1);
    cout << "After removing 1-leaves, root: " << (removed ? removed->val : -1) << "\n"; // 1
    cout << "  right: " << (removed && removed->right ? removed->right->val : -1) << "\n"; // 2 only

    // Good leaf pairs
    // Tree: 1, left=2, right=3, 2's left=4, 2's right=5
    TreeNode* pairRoot = new TreeNode(1);
    pairRoot->left  = new TreeNode(2);
    pairRoot->right = new TreeNode(3);
    pairRoot->left->left  = new TreeNode(4);
    pairRoot->left->right = new TreeNode(5);
    cout << "Good Leaf Pairs (d=3): " << countPairs(pairRoot, 3) << "\n"; // 1

    return 0;
}

/*
 * TC ANALYSIS:
 * countLeaves:          O(N)
 * sumLeaves:            O(N)
 * leafSimilar:          O(N) each tree
 * deepestLeavesSum:     O(N)
 * removeLeafNodes:      O(N)
 * countGoodLeafPairs:   O(N * d) - at most d distances per node
 * longestRootToLeaf:    O(N)
 *
 * SC ANALYSIS:
 * All recursive:        O(H) stack space
 * leafSimilar:          O(L) where L = number of leaves
 * countGoodLeafPairs:   O(d) per node for distance vectors
 */
