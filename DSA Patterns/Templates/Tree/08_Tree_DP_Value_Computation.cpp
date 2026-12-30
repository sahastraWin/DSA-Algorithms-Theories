/*
 * TREE DP - RECURSIVE VALUE COMPUTATION
 * ======================================
 * Problems Covered:
 * 1. Sum of All Nodes
 * 2. Max/Min Value in Tree
 * 3. Second Minimum Node in Special Tree
 * 4. Sum of Left Leaves
 * 5. Sum of Nodes at Even/Odd Depth
 * 6. Subtree Sum equals Target (count subtrees)
 * 7. Find Tilt of Binary Tree (abs(leftSum - rightSum))
 * 8. Equal Tree Partition (can we split into two equal halves)
 * 9. Maximum Average Subtree
 *
 * INTUITION:
 * ----------
 * Most value-computation problems follow this template:
 *   computeSubtree(node) -> returns (value, auxInfo) from subtree
 *   At each node: combine results from left and right children.
 *   Update global answer if needed.
 *   Return something useful to parent.
 *
 * The key insight: what to RETURN vs what to UPDATE globally.
 *   - If answer requires combining info from both subtrees (like tilt),
 *     return subtree sum, update tilt globally.
 *   - If answer is purely bottom-up (like subtree sums), return directly.
 *
 * Equal Tree Partition:
 *   Total tree sum must be even. Then find if any subtree has sum = total/2.
 *   Collect all subtree sums in a set during postorder, then check.
 *
 * Max Average Subtree:
 *   At each node return {sum, count}.
 *   Average = sum / count. Track max globally.
 *
 * TC: O(N) for all - each node processed once in postorder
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
// 1. SUM OF ALL NODES
// -------------------------------------------------------
int treeSum(TreeNode* root) {
    if (!root) return 0;
    return root->val + treeSum(root->left) + treeSum(root->right);
}

// -------------------------------------------------------
// 2. MAX / MIN VALUE
// -------------------------------------------------------
int treeMax(TreeNode* root) {
    if (!root) return INT_MIN;
    return max({root->val, treeMax(root->left), treeMax(root->right)});
}

int treeMin(TreeNode* root) {
    if (!root) return INT_MAX;
    return min({root->val, treeMin(root->left), treeMin(root->right)});
}

// -------------------------------------------------------
// 3. SECOND MINIMUM IN SPECIAL BINARY TREE
// Each node's value = min(left->val, right->val) (if it has children)
// Root = global minimum. Find second minimum.
// -------------------------------------------------------
long long findSecondMin(TreeNode* root, long long rootMin) {
    if (!root) return -1;
    if (root->val > rootMin) return root->val; // found a candidate > min
    long long left  = findSecondMin(root->left,  rootMin);
    long long right = findSecondMin(root->right, rootMin);
    if (left == -1)  return right;
    if (right == -1) return left;
    return min(left, right);
}

long long findSecondMinimumValue(TreeNode* root) {
    if (!root) return -1;
    return findSecondMin(root, root->val);
}

// -------------------------------------------------------
// 4. SUM OF LEFT LEAVES
// -------------------------------------------------------
int sumOfLeftLeaves(TreeNode* root, bool isLeft = false) {
    if (!root) return 0;
    if (!root->left && !root->right) return isLeft ? root->val : 0;
    return sumOfLeftLeaves(root->left, true) +
           sumOfLeftLeaves(root->right, false);
}

// -------------------------------------------------------
// 5. SUM OF NODES AT EVEN / ODD DEPTH (0-indexed, root at 0)
// -------------------------------------------------------
void sumByDepth(TreeNode* root, int depth, int& evenSum, int& oddSum) {
    if (!root) return;
    if (depth % 2 == 0) evenSum += root->val;
    else                 oddSum  += root->val;
    sumByDepth(root->left,  depth + 1, evenSum, oddSum);
    sumByDepth(root->right, depth + 1, evenSum, oddSum);
}

// -------------------------------------------------------
// 6. COUNT SUBTREES WITH SUM = TARGET
// -------------------------------------------------------
int subtreeCount = 0;

int subtreeSum(TreeNode* root, int target) {
    if (!root) return 0;
    int s = root->val + subtreeSum(root->left, target)
                      + subtreeSum(root->right, target);
    if (s == target) subtreeCount++;
    return s;
}

// -------------------------------------------------------
// 7. TREE TILT
// Tilt of node = |sum(left subtree) - sum(right subtree)|
// Total tilt = sum of tilts of all nodes
// -------------------------------------------------------
int totalTilt = 0;

int subtreeSumForTilt(TreeNode* root) {
    if (!root) return 0;
    int leftSum  = subtreeSumForTilt(root->left);
    int rightSum = subtreeSumForTilt(root->right);
    totalTilt += abs(leftSum - rightSum);
    return root->val + leftSum + rightSum;
}

int findTilt(TreeNode* root) {
    totalTilt = 0;
    subtreeSumForTilt(root);
    return totalTilt;
}

// -------------------------------------------------------
// 8. EQUAL TREE PARTITION
// Can we remove one edge to create two equal subtrees?
// -------------------------------------------------------
bool equalPartition(TreeNode* root) {
    unordered_multiset<int> subtreeSums;

    function<int(TreeNode*)> dfs = [&](TreeNode* node) -> int {
        if (!node) return 0;
        int s = node->val + dfs(node->left) + dfs(node->right);
        subtreeSums.insert(s);
        return s;
    };

    int total = dfs(root);
    if (total % 2 != 0) return false;
    // Check if any subtree (excluding root itself) has sum = total/2
    auto it = subtreeSums.find(total / 2);
    if (it == subtreeSums.end()) return false;
    // If total/2 appears more than once, OR if total/2 != total, it's valid
    if (total / 2 == total) return subtreeSums.count(total / 2) >= 2;
    return true;
}

// -------------------------------------------------------
// 9. MAXIMUM AVERAGE SUBTREE
// -------------------------------------------------------
double maxAvg = 0.0;

pair<long long, int> avgHelper(TreeNode* root) {
    if (!root) return {0, 0};
    auto [lSum, lCnt] = avgHelper(root->left);
    auto [rSum, rCnt] = avgHelper(root->right);
    long long totalSum = root->val + lSum + rSum;
    int totalCnt = 1 + lCnt + rCnt;
    maxAvg = max(maxAvg, (double)totalSum / totalCnt);
    return {totalSum, totalCnt};
}

double maximumAverageSubtree(TreeNode* root) {
    maxAvg = 0.0;
    avgHelper(root);
    return maxAvg;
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
    // Tree:   4
    //        / \
    //       2   6
    //      / \ / \
    //     1  3 5  7
    vector<int> arr = {4, 2, 6, 1, 3, 5, 7};
    TreeNode* root = build(arr, 0);

    cout << "Tree Sum:        " << treeSum(root) << "\n";    // 28
    cout << "Tree Max:        " << treeMax(root) << "\n";    // 7
    cout << "Tree Min:        " << treeMin(root) << "\n";    // 1
    cout << "Sum Left Leaves: " << sumOfLeftLeaves(root) << "\n"; // 1+5=6

    int evenSum = 0, oddSum = 0;
    sumByDepth(root, 0, evenSum, oddSum);
    cout << "Even Depth Sum:  " << evenSum << "\n"; // 4+1+3+5+7=20
    cout << "Odd Depth Sum:   " << oddSum  << "\n"; // 2+6=8

    subtreeCount = 0;
    subtreeSum(root, 10);
    cout << "Subtrees summing to 10: " << subtreeCount << "\n";

    cout << "Tree Tilt:       " << findTilt(root) << "\n";

    cout << "Max Avg Subtree: " << maximumAverageSubtree(root) << "\n";

    // Equal partition: tree with total sum 20
    TreeNode* ep = new TreeNode(5);
    ep->left  = new TreeNode(10);
    ep->right = new TreeNode(10);
    ep->right->right = new TreeNode(-5);
    cout << "Equal Partition: " << equalPartition(ep) << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * treeSum / treeMax / treeMin:    O(N)
 * findSecondMinimumValue:         O(N)
 * sumOfLeftLeaves:                O(N)
 * sumByDepth:                     O(N)
 * subtreeSum (count):             O(N)
 * findTilt:                       O(N)
 * equalPartition:                 O(N)
 * maximumAverageSubtree:          O(N)
 *
 * SC ANALYSIS:
 * All recursive:                  O(H) stack
 * equalPartition multiset:        O(N)
 */
