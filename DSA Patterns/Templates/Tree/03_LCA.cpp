/*
 * LCA - LOWEST COMMON ANCESTOR
 * ============================
 * Problems Covered:
 * 1. LCA in Binary Tree (general)
 * 2. LCA with Parent Pointers
 * 3. LCA using Euler Tour + RMQ (for many queries)
 * 4. LCA in Binary Tree where nodes may not exist
 * 5. Distance between two nodes using LCA
 *
 * INTUITION:
 * ----------
 * LCA (general binary tree):
 *   Post-order style recursion: search both subtrees.
 *   If left returns non-null and right returns non-null,
 *   current node IS the LCA (one target in each subtree).
 *   If only one side returns non-null, bubble that up.
 *   Think: the node where the two "search paths" first meet.
 *
 * LCA with Parent Pointers:
 *   Like finding intersection of two linked lists.
 *   Bring both nodes to the same depth, then move up together.
 *   OR: store ancestors of one node in a set, traverse other upward.
 *
 * Distance between nodes:
 *   dist(p, q) = depth(p) + depth(q) - 2 * depth(LCA(p,q))
 *   Because LCA is the meeting point, we count steps from
 *   p up to LCA and from q up to LCA.
 *
 * TC: O(N) for general LCA (single query)
 *     O(N log N) preprocessing + O(1) or O(log N) per query for RMQ
 * SC: O(H) recursion stack; O(N log N) for sparse table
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
// 1. LCA IN GENERAL BINARY TREE
// -------------------------------------------------------
TreeNode* lcaGeneral(TreeNode* root, int p, int q) {
    if (!root) return nullptr;
    if (root->val == p || root->val == q) return root;

    TreeNode* leftLCA  = lcaGeneral(root->left, p, q);
    TreeNode* rightLCA = lcaGeneral(root->right, p, q);

    if (leftLCA && rightLCA) return root;   // one in each subtree
    return leftLCA ? leftLCA : rightLCA;    // both in same subtree
}

// -------------------------------------------------------
// 2. LCA WITH PARENT POINTERS
// Store ancestors of one node, traverse other upward
// -------------------------------------------------------
struct NodeWithParent {
    int val;
    NodeWithParent* left;
    NodeWithParent* right;
    NodeWithParent* parent;
    NodeWithParent(int x) : val(x), left(nullptr), right(nullptr), parent(nullptr) {}
};

NodeWithParent* lcaWithParent(NodeWithParent* p, NodeWithParent* q) {
    unordered_set<NodeWithParent*> ancestors;
    while (p) { ancestors.insert(p); p = p->parent; }
    while (q) {
        if (ancestors.count(q)) return q;
        q = q->parent;
    }
    return nullptr;
}

// -------------------------------------------------------
// 3. DEPTH OF A NODE
// -------------------------------------------------------
int getDepth(TreeNode* root, int val, int depth) {
    if (!root) return -1;
    if (root->val == val) return depth;
    int left  = getDepth(root->left,  val, depth + 1);
    if (left != -1) return left;
    return getDepth(root->right, val, depth + 1);
}

// -------------------------------------------------------
// 4. DISTANCE BETWEEN TWO NODES
// dist(p,q) = depth(p) + depth(q) - 2*depth(LCA)
// -------------------------------------------------------
int distBetweenNodes(TreeNode* root, int p, int q) {
    TreeNode* lca  = lcaGeneral(root, p, q);
    int dp   = getDepth(lca, p, 0);
    int dq   = getDepth(lca, q, 0);
    return dp + dq;
}

// -------------------------------------------------------
// 5. LCA WHERE NODES MAY NOT EXIST IN TREE
// Return {found_p, found_q, lca_node}
// -------------------------------------------------------
struct LCAResult {
    bool foundP, foundQ;
    TreeNode* node;
};

LCAResult lcaSafe(TreeNode* root, int p, int q) {
    if (!root) return {false, false, nullptr};

    LCAResult left  = lcaSafe(root->left,  p, q);
    LCAResult right = lcaSafe(root->right, p, q);

    // If we already found LCA in a subtree, propagate it
    if (left.node)  return left;
    if (right.node) return right;

    bool foundP = left.foundP  || right.foundP  || root->val == p;
    bool foundQ = left.foundQ  || right.foundQ  || root->val == q;
    TreeNode* lca = (foundP && foundQ) ? root : nullptr;
    return {foundP, foundQ, lca};
}

// -------------------------------------------------------
// 6. ALL ANCESTORS OF A NODE (path from root to node)
// -------------------------------------------------------
bool findPath(TreeNode* root, int target, vector<int>& path) {
    if (!root) return false;
    path.push_back(root->val);
    if (root->val == target) return true;
    if (findPath(root->left, target, path) ||
        findPath(root->right, target, path)) return true;
    path.pop_back();
    return false;
}

// LCA using path comparison
int lcaViaPath(TreeNode* root, int p, int q) {
    vector<int> pathP, pathQ;
    findPath(root, p, pathP);
    findPath(root, q, pathQ);
    int lca = -1;
    for (int i = 0; i < (int)min(pathP.size(), pathQ.size()); i++) {
        if (pathP[i] == pathQ[i]) lca = pathP[i];
        else break;
    }
    return lca;
}

// Helper
TreeNode* insertBST(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left  = insertBST(root->left, val);
    else                 root->right = insertBST(root->right, val);
    return root;
}

int main() {
    // Tree:      3
    //           / \
    //          5   1
    //         / \ / \
    //        6  2 0  8
    //          / \
    //         7   4
    TreeNode* root = new TreeNode(3);
    root->left  = new TreeNode(5);
    root->right = new TreeNode(1);
    root->left->left  = new TreeNode(6);
    root->left->right = new TreeNode(2);
    root->right->left  = new TreeNode(0);
    root->right->right = new TreeNode(8);
    root->left->right->left  = new TreeNode(7);
    root->left->right->right = new TreeNode(4);

    cout << "LCA(5,1):  " << lcaGeneral(root, 5, 1)->val << "\n"; // 3
    cout << "LCA(5,4):  " << lcaGeneral(root, 5, 4)->val << "\n"; // 5
    cout << "LCA(6,4):  " << lcaGeneral(root, 6, 4)->val << "\n"; // 5
    cout << "LCA(0,8):  " << lcaGeneral(root, 0, 8)->val << "\n"; // 1

    cout << "Distance(6,4): " << distBetweenNodes(root, 6, 4) << "\n"; // 3
    cout << "Distance(5,0): " << distBetweenNodes(root, 5, 0) << "\n"; // 3

    cout << "LCA via path(6,4): " << lcaViaPath(root, 6, 4) << "\n"; // 5

    auto res = lcaSafe(root, 6, 4);
    cout << "LCA Safe(6,4): " << (res.node ? res.node->val : -1) << "\n"; // 5

    return 0;
}

/*
 * TC ANALYSIS:
 * lcaGeneral:          O(N) - may visit all nodes
 * lcaWithParent:       O(H) - height of tree
 * distBetweenNodes:    O(N) for LCA + O(H) for depths = O(N)
 * lcaSafe:             O(N)
 * lcaViaPath:          O(N) for each path = O(N)
 *
 * SC ANALYSIS:
 * lcaGeneral:          O(H) recursion stack
 * lcaWithParent:       O(H) hash set of ancestors
 * findPath:            O(H) path array + O(H) stack
 */
