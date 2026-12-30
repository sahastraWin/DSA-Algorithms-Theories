/*
 * TREE SYMMETRY & STRUCTURAL COMPARISON
 * ======================================
 * Problems Covered:
 * 1. Symmetric Tree (mirror of itself)
 * 2. Same Tree (structurally identical, same values)
 * 3. Subtree of Another Tree
 * 4. Flip Equivalent Trees
 * 5. Invert / Mirror Binary Tree
 * 6. Check if Two Trees are Mirrors
 * 7. Univalued Binary Tree
 * 8. Cousins in Binary Tree (same depth, different parents)
 *
 * INTUITION:
 * ----------
 * Symmetric Tree:
 *   Compare left subtree with MIRROR of right subtree.
 *   Two nodes match symmetrically if:
 *     their values match AND
 *     left->left mirrors right->right AND
 *     left->right mirrors right->left.
 *
 * Same Tree:
 *   Simplest recursion: both null -> true,
 *   one null / values differ -> false,
 *   recurse on both children.
 *
 * Subtree Check:
 *   At each node of the main tree, check if it equals the subtree root.
 *   If yes, verify both trees are identical (isSameTree).
 *   Else recurse on children.
 *
 * Invert Tree:
 *   Swap left and right children at every node (postorder or preorder).
 *
 * Cousins:
 *   BFS level-by-level. For each node, track its parent.
 *   At the target level: both nodes must be on same level,
 *   but have DIFFERENT parents.
 *
 * TC: O(N) for most; O(N*M) for subtree check naive (M = subtree size)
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
// 1. SYMMETRIC TREE
// -------------------------------------------------------
bool isMirror(TreeNode* l, TreeNode* r) {
    if (!l && !r) return true;
    if (!l || !r) return false;
    return (l->val == r->val) &&
           isMirror(l->left,  r->right) &&
           isMirror(l->right, r->left);
}

bool isSymmetric(TreeNode* root) {
    if (!root) return true;
    return isMirror(root->left, root->right);
}

// Iterative symmetric using queue
bool isSymmetricIter(TreeNode* root) {
    if (!root) return true;
    queue<TreeNode*> q;
    q.push(root->left);
    q.push(root->right);
    while (!q.empty()) {
        TreeNode* l = q.front(); q.pop();
        TreeNode* r = q.front(); q.pop();
        if (!l && !r) continue;
        if (!l || !r || l->val != r->val) return false;
        q.push(l->left);  q.push(r->right);
        q.push(l->right); q.push(r->left);
    }
    return true;
}

// -------------------------------------------------------
// 2. SAME TREE
// -------------------------------------------------------
bool isSameTree(TreeNode* p, TreeNode* q) {
    if (!p && !q) return true;
    if (!p || !q) return false;
    return (p->val == q->val) &&
           isSameTree(p->left,  q->left) &&
           isSameTree(p->right, q->right);
}

// -------------------------------------------------------
// 3. SUBTREE OF ANOTHER TREE
// -------------------------------------------------------
bool isSubtree(TreeNode* root, TreeNode* sub) {
    if (!sub)  return true;
    if (!root) return false;
    if (isSameTree(root, sub)) return true;
    return isSubtree(root->left, sub) || isSubtree(root->right, sub);
}

// -------------------------------------------------------
// 4. INVERT / MIRROR BINARY TREE
// -------------------------------------------------------
TreeNode* invertTree(TreeNode* root) {
    if (!root) return nullptr;
    swap(root->left, root->right);
    invertTree(root->left);
    invertTree(root->right);
    return root;
}

// -------------------------------------------------------
// 5. CHECK IF TWO TREES ARE MIRRORS OF EACH OTHER
// -------------------------------------------------------
bool areMirrors(TreeNode* r1, TreeNode* r2) {
    if (!r1 && !r2) return true;
    if (!r1 || !r2) return false;
    return (r1->val == r2->val) &&
           areMirrors(r1->left,  r2->right) &&
           areMirrors(r1->right, r2->left);
}

// -------------------------------------------------------
// 6. FLIP EQUIVALENT TREES
// Two trees are flip equivalent if one can be transformed
// into the other by flipping (swapping children) at some nodes
// -------------------------------------------------------
bool flipEquiv(TreeNode* r1, TreeNode* r2) {
    if (!r1 && !r2) return true;
    if (!r1 || !r2 || r1->val != r2->val) return false;
    // Either no flip or flip at this node
    bool noFlip = flipEquiv(r1->left,  r2->left) &&
                  flipEquiv(r1->right, r2->right);
    bool flip   = flipEquiv(r1->left,  r2->right) &&
                  flipEquiv(r1->right, r2->left);
    return noFlip || flip;
}

// -------------------------------------------------------
// 7. UNIVALUED BINARY TREE (all nodes have same value)
// -------------------------------------------------------
bool isUnivalTree(TreeNode* root, int val) {
    if (!root) return true;
    if (root->val != val) return false;
    return isUnivalTree(root->left, val) && isUnivalTree(root->right, val);
}

bool isUnivalued(TreeNode* root) {
    if (!root) return true;
    return isUnivalTree(root, root->val);
}

// -------------------------------------------------------
// 8. COUSINS IN BINARY TREE
// Same depth, different parents
// -------------------------------------------------------
bool isCousins(TreeNode* root, int x, int y) {
    if (!root) return false;
    // BFS: track each node's (parent, depth)
    queue<pair<TreeNode*, TreeNode*>> q; // {node, parent}
    q.push({root, nullptr});
    while (!q.empty()) {
        int sz = q.size();
        TreeNode* parentX = nullptr, *parentY = nullptr;
        for (int i = 0; i < sz; i++) {
            auto [node, par] = q.front(); q.pop();
            if (node->val == x) parentX = par;
            if (node->val == y) parentY = par;
            if (node->left)  q.push({node->left,  node});
            if (node->right) q.push({node->right, node});
        }
        // If both found at this level with different parents
        if (parentX && parentY) return parentX != parentY;
        // If only one found: different depths
        if (parentX || parentY) return false;
    }
    return false;
}

// -------------------------------------------------------
// 9. MERGE TWO BINARY TREES (overlap summing values)
// -------------------------------------------------------
TreeNode* mergeTrees(TreeNode* r1, TreeNode* r2) {
    if (!r1) return r2;
    if (!r2) return r1;
    r1->val += r2->val;
    r1->left  = mergeTrees(r1->left,  r2->left);
    r1->right = mergeTrees(r1->right, r2->right);
    return r1;
}

// Helper: print inorder
void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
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
    // Symmetric tree: [1,2,2,3,4,4,3]
    vector<int> symArr = {1, 2, 2, 3, 4, 4, 3};
    TreeNode* symRoot = build(symArr, 0);
    cout << "Symmetric: " << isSymmetric(symRoot) << "\n"; // 1

    // Same tree test
    vector<int> arr1 = {1, 2, 3};
    vector<int> arr2 = {1, 2, 3};
    TreeNode* t1 = build(arr1, 0);
    TreeNode* t2 = build(arr2, 0);
    cout << "Same Tree: " << isSameTree(t1, t2) << "\n"; // 1

    // Subtree
    TreeNode* big  = build(symArr, 0);
    vector<int> subArr = {2, 3, 4};
    TreeNode* sub = build(subArr, 0);
    cout << "Is Subtree: " << isSubtree(big, sub) << "\n"; // 1

    // Invert
    vector<int> invArr = {4, 2, 7, 1, 3, 6, 9};
    TreeNode* invRoot = build(invArr, 0);
    invertTree(invRoot);
    cout << "Inverted inorder: "; inorder(invRoot); cout << "\n";
    // should be: 9 7 6 4 3 2 1

    // Univalued
    TreeNode* uniRoot = new TreeNode(1);
    uniRoot->left = new TreeNode(1);
    uniRoot->right = new TreeNode(1);
    uniRoot->left->left = new TreeNode(1);
    cout << "Univalued: " << isUnivalued(uniRoot) << "\n"; // 1

    // Cousins: tree [1,2,3,4] -> 4 and 3 are cousins? No. 4 and 3: 4 at depth 2, 3 at depth 1
    TreeNode* cousinRoot = new TreeNode(1);
    cousinRoot->left  = new TreeNode(2);
    cousinRoot->right = new TreeNode(3);
    cousinRoot->left->left = new TreeNode(4);
    cousinRoot->right->right = new TreeNode(5);
    cout << "Cousins(4,5): " << isCousins(cousinRoot, 4, 5) << "\n"; // 1

    // Merge trees
    vector<int> m1 = {1, 3, 2, 5};
    vector<int> m2 = {2, 1, 3, -1, 4, -1, 7};
    TreeNode* mt1 = build(m1, 0);
    TreeNode* mt2 = build(m2, 0);
    TreeNode* merged = mergeTrees(mt1, mt2);
    cout << "Merged inorder: "; inorder(merged); cout << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * isSymmetric:      O(N)
 * isSameTree:       O(N)
 * isSubtree:        O(N * M) naive; M = size of subtree
 * invertTree:       O(N)
 * flipEquiv:        O(N)
 * isUnivalued:      O(N)
 * isCousins:        O(N)
 * mergeTrees:       O(min(N, M)) where N, M = sizes of two trees
 *
 * SC ANALYSIS:
 * All recursive: O(H) stack space
 * isCousins BFS: O(W) queue where W = max width
 */
