/*
 * TREE PATH PROBLEMS
 * ==================
 * Problems Covered:
 * 1. Path Sum (root to leaf, check if sum = target)
 * 2. Path Sum II (all root-to-leaf paths with target sum)
 * 3. Path Sum III (count paths from any node summing to target)
 * 4. Binary Tree Paths (all root-to-leaf paths as strings)
 * 5. Sum Root to Leaf Numbers
 * 6. Maximum Path Sum (covered in DP, here as path variant)
 * 7. Pseudo-Palindromic Paths (leaf paths)
 *
 * INTUITION:
 * ----------
 * Root-to-Leaf Path:
 *   DFS from root; carry accumulated sum / partial path.
 *   At leaf (no children), check your condition.
 *   Backtrack (undo changes) after each recursive call.
 *
 * Path Sum III (any node to any node downward):
 *   Prefix Sum technique (like subarray sum = k).
 *   At each node, check if (currentSum - target) is in prefixSumMap.
 *   This counts how many ancestors had exactly (currentSum - target)
 *   as their prefix, meaning the path from that ancestor to current = target.
 *   Add currentSum to map, recurse, then REMOVE it (backtrack).
 *
 * Sum Root to Leaf Numbers:
 *   At each node, running number = prev * 10 + node->val.
 *   At leaf, add running number to total.
 *
 * Pseudo-Palindromic Paths:
 *   A path can form a palindrome if at most one digit has odd count.
 *   Use a bitmask: XOR the digit bit at each node.
 *   At leaf: if mask == 0 or mask is power of 2 -> palindromic.
 *
 * TC: O(N) for prefix sum approach, O(N*H) for all-paths
 * SC: O(H) for stack + O(N) for prefix map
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
// 1. PATH SUM (root to leaf, does any path = targetSum?)
// -------------------------------------------------------
bool hasPathSum(TreeNode* root, int target) {
    if (!root) return false;
    if (!root->left && !root->right) return root->val == target;
    return hasPathSum(root->left,  target - root->val) ||
           hasPathSum(root->right, target - root->val);
}

// -------------------------------------------------------
// 2. PATH SUM II (all root-to-leaf paths summing to target)
// -------------------------------------------------------
void dfsPathSumII(TreeNode* root, int remain, vector<int>& curr,
                  vector<vector<int>>& res) {
    if (!root) return;
    curr.push_back(root->val);
    if (!root->left && !root->right && remain == root->val) {
        res.push_back(curr); // valid path found
    }
    dfsPathSumII(root->left,  remain - root->val, curr, res);
    dfsPathSumII(root->right, remain - root->val, curr, res);
    curr.pop_back(); // backtrack
}

vector<vector<int>> pathSumII(TreeNode* root, int target) {
    vector<vector<int>> res;
    vector<int> curr;
    dfsPathSumII(root, target, curr, res);
    return res;
}

// -------------------------------------------------------
// 3. PATH SUM III (count paths from ANY node summing to target)
// Prefix sum technique
// -------------------------------------------------------
int pathSumIIIHelper(TreeNode* root, long long currSum, long long target,
                     unordered_map<long long, int>& prefixCount) {
    if (!root) return 0;
    currSum += root->val;
    int count = prefixCount.count(currSum - target) ?
                prefixCount[currSum - target] : 0;
    prefixCount[currSum]++;
    count += pathSumIIIHelper(root->left,  currSum, target, prefixCount);
    count += pathSumIIIHelper(root->right, currSum, target, prefixCount);
    prefixCount[currSum]--; // backtrack: remove this node's contribution
    return count;
}

int pathSumIII(TreeNode* root, int target) {
    unordered_map<long long, int> prefixCount;
    prefixCount[0] = 1; // empty path (sum = 0) exists once
    return pathSumIIIHelper(root, 0, target, prefixCount);
}

// -------------------------------------------------------
// 4. BINARY TREE PATHS (all root-to-leaf as strings)
// -------------------------------------------------------
void dfsAllPaths(TreeNode* root, string curr, vector<string>& res) {
    if (!root) return;
    curr += to_string(root->val);
    if (!root->left && !root->right) {
        res.push_back(curr); return;
    }
    curr += "->";
    dfsAllPaths(root->left,  curr, res);
    dfsAllPaths(root->right, curr, res);
}

vector<string> binaryTreePaths(TreeNode* root) {
    vector<string> res;
    dfsAllPaths(root, "", res);
    return res;
}

// -------------------------------------------------------
// 5. SUM ROOT TO LEAF NUMBERS
// Each root-to-leaf path forms a number
// -------------------------------------------------------
int sumNumbersDFS(TreeNode* root, int curr) {
    if (!root) return 0;
    curr = curr * 10 + root->val;
    if (!root->left && !root->right) return curr;
    return sumNumbersDFS(root->left, curr) + sumNumbersDFS(root->right, curr);
}

int sumNumbers(TreeNode* root) {
    return sumNumbersDFS(root, 0);
}

// -------------------------------------------------------
// 6. PSEUDO-PALINDROMIC PATHS
// Paths where nodes can be rearranged into palindrome
// -------------------------------------------------------
int pseudoPalindromicPaths(TreeNode* root, int mask = 0) {
    if (!root) return 0;
    mask ^= (1 << root->val);  // toggle bit for this digit
    if (!root->left && !root->right) {
        // Palindromic if at most one bit set (at most one odd-count digit)
        return (mask == 0 || (mask & (mask - 1)) == 0) ? 1 : 0;
    }
    return pseudoPalindromicPaths(root->left,  mask) +
           pseudoPalindromicPaths(root->right, mask);
}

// -------------------------------------------------------
// 7. PATH TO ROOT (find path from root to a node)
// -------------------------------------------------------
bool findPathToNode(TreeNode* root, int target, vector<int>& path) {
    if (!root) return false;
    path.push_back(root->val);
    if (root->val == target) return true;
    if (findPathToNode(root->left,  target, path) ||
        findPathToNode(root->right, target, path)) return true;
    path.pop_back();
    return false;
}

int main() {
    // Tree:       5
    //            / \
    //           4   8
    //          /   / \
    //         11  13   4
    //        / \      / \
    //       7   2    5   1
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(4);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(11);
    root->right->left = new TreeNode(13);
    root->right->right = new TreeNode(4);
    root->left->left->left = new TreeNode(7);
    root->left->left->right = new TreeNode(2);
    root->right->right->left = new TreeNode(5);
    root->right->right->right = new TreeNode(1);

    cout << "Has Path Sum 22: " << hasPathSum(root, 22) << "\n";

    cout << "All paths sum 22:\n";
    for (auto& path : pathSumII(root, 22)) {
        for (int x : path) cout << x << " "; cout << "\n";
    }

    cout << "Path Sum III (target=8): " << pathSumIII(root, 8) << "\n";

    cout << "All Paths:\n";
    for (auto& s : binaryTreePaths(root)) cout << s << "\n";

    // Sum Numbers tree: [1,2,3] -> 12 + 13 = 25
    TreeNode* numRoot = new TreeNode(1);
    numRoot->left  = new TreeNode(2);
    numRoot->right = new TreeNode(3);
    cout << "Sum Numbers: " << sumNumbers(numRoot) << "\n"; // 25

    // Pseudo-palindromic paths
    TreeNode* pRoot = new TreeNode(2);
    pRoot->left  = new TreeNode(3);
    pRoot->right = new TreeNode(1);
    pRoot->left->left  = new TreeNode(3);
    pRoot->left->right = new TreeNode(1);
    pRoot->right->right = new TreeNode(1);
    cout << "Pseudo-Palindromic Paths: " << pseudoPalindromicPaths(pRoot) << "\n"; // 2

    vector<int> pathToNode;
    findPathToNode(root, 2, pathToNode);
    cout << "Path to node 2: ";
    for (int x : pathToNode) cout << x << " "; cout << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * hasPathSum:              O(N)
 * pathSumII:               O(N*H) - copying path at each leaf
 * pathSumIII:              O(N) with prefix sum map
 * binaryTreePaths:         O(N*H) - string copy at each leaf
 * sumNumbers:              O(N)
 * pseudoPalindromicPaths:  O(N)
 * findPathToNode:          O(N)
 *
 * SC ANALYSIS:
 * pathSumIII prefix map:   O(N) - stores one entry per ancestor
 * pathSumII current path:  O(H) - path vector
 * All recursive calls:     O(H) stack
 */
