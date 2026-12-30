/*
 * BST PROPERTIES
 * ==============
 * Problems Covered:
 * 1. Validate BST
 * 2. Search in BST
 * 3. Insert in BST
 * 4. Delete in BST
 * 5. Find Min / Max in BST
 * 6. Inorder Successor / Predecessor in BST
 * 7. Kth Smallest Element in BST
 *
 * INTUITION:
 * ----------
 * BST Property: For every node,
 *   - All values in LEFT subtree < node->val
 *   - All values in RIGHT subtree > node->val
 * Key insight: Inorder traversal of BST gives SORTED order.
 * Use this fact to solve most BST problems.
 *
 * Validate BST:
 *   Instead of checking just left < root < right (wrong for deep nodes),
 *   pass a valid range [minVal, maxVal] top-down and check each node.
 *
 * Kth Smallest:
 *   Inorder traversal naturally gives sorted sequence.
 *   Count nodes visited; stop at kth.
 *
 * Successor/Predecessor:
 *   - Successor: Smallest node greater than target.
 *     If right subtree exists -> leftmost of right subtree.
 *     Else -> last ancestor where we went left.
 *   - Predecessor: Largest node smaller than target.
 *     If left subtree exists -> rightmost of left subtree.
 *     Else -> last ancestor where we went right.
 *
 * TC: O(H) for search/insert/delete/successor/predecessor
 *     O(N) for validate, kth smallest
 *     H = O(log N) balanced, O(N) skewed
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
// 1. VALIDATE BST
// Pass range [lo, hi] for each node
// -------------------------------------------------------
bool isValidBST(TreeNode* root, long long lo = LLONG_MIN, long long hi = LLONG_MAX) {
    if (!root) return true;
    if (root->val <= lo || root->val >= hi) return false;
    return isValidBST(root->left, lo, root->val) &&
           isValidBST(root->right, root->val, hi);
}

// -------------------------------------------------------
// 2. SEARCH IN BST
// -------------------------------------------------------
TreeNode* searchBST(TreeNode* root, int val) {
    if (!root || root->val == val) return root;
    if (val < root->val) return searchBST(root->left, val);
    return searchBST(root->right, val);
}

// -------------------------------------------------------
// 3. INSERT IN BST
// -------------------------------------------------------
TreeNode* insertBST(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left  = insertBST(root->left, val);
    else                 root->right = insertBST(root->right, val);
    return root;
}

// -------------------------------------------------------
// 4. DELETE IN BST
// 3 cases:
//   a) Node has no children -> just delete
//   b) Node has one child  -> replace with child
//   c) Node has two children -> replace with inorder successor
//      (min of right subtree), then delete successor
// -------------------------------------------------------
TreeNode* findMin(TreeNode* root) {
    while (root->left) root = root->left;
    return root;
}

TreeNode* deleteBST(TreeNode* root, int key) {
    if (!root) return nullptr;
    if (key < root->val) {
        root->left  = deleteBST(root->left, key);
    } else if (key > root->val) {
        root->right = deleteBST(root->right, key);
    } else {
        // Node found
        if (!root->left)  return root->right;
        if (!root->right) return root->left;
        // Two children: find inorder successor
        TreeNode* succ = findMin(root->right);
        root->val   = succ->val;
        root->right = deleteBST(root->right, succ->val);
    }
    return root;
}

// -------------------------------------------------------
// 5. FIND MIN / MAX
// -------------------------------------------------------
int findMax(TreeNode* root) {
    while (root->right) root = root->right;
    return root->val;
}

// -------------------------------------------------------
// 6. INORDER SUCCESSOR IN BST
// Smallest value greater than target
// -------------------------------------------------------
TreeNode* inorderSuccessor(TreeNode* root, int target) {
    TreeNode* succ = nullptr;
    while (root) {
        if (root->val > target) {
            succ = root;        // candidate
            root = root->left;  // try to find smaller candidate
        } else {
            root = root->right; // need larger values
        }
    }
    return succ;
}

// -------------------------------------------------------
// 6b. INORDER PREDECESSOR IN BST
// Largest value smaller than target
// -------------------------------------------------------
TreeNode* inorderPredecessor(TreeNode* root, int target) {
    TreeNode* pred = nullptr;
    while (root) {
        if (root->val < target) {
            pred = root;         // candidate
            root = root->right;  // try to find larger candidate
        } else {
            root = root->left;   // need smaller values
        }
    }
    return pred;
}

// -------------------------------------------------------
// 7. KTH SMALLEST ELEMENT IN BST
// Inorder traversal, count to k
// -------------------------------------------------------
int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> st;
    int cnt = 0;
    TreeNode* curr = root;
    while (curr || !st.empty()) {
        while (curr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top(); st.pop();
        cnt++;
        if (cnt == k) return curr->val;
        curr = curr->right;
    }
    return -1; // k out of range
}

int main() {
    // Build BST:   4
    //             / \
    //            2   6
    //           / \ / \
    //          1  3 5  7
    TreeNode* root = nullptr;
    for (int x : {4, 2, 6, 1, 3, 5, 7})
        root = insertBST(root, x);

    cout << "Valid BST: " << isValidBST(root) << "\n";

    TreeNode* found = searchBST(root, 3);
    cout << "Search 3: " << (found ? found->val : -1) << "\n";

    cout << "Min: " << findMin(root)->val << "\n";
    cout << "Max: " << findMax(root) << "\n";

    TreeNode* succ = inorderSuccessor(root, 3);
    cout << "Successor of 3: " << (succ ? succ->val : -1) << "\n";

    TreeNode* pred = inorderPredecessor(root, 4);
    cout << "Predecessor of 4: " << (pred ? pred->val : -1) << "\n";

    cout << "3rd Smallest: " << kthSmallest(root, 3) << "\n";

    root = deleteBST(root, 4);
    cout << "After deleting 4, valid BST: " << isValidBST(root) << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * Search / Insert / Delete / Successor / Predecessor:
 *   Best/Avg (balanced BST): O(log N)
 *   Worst (skewed):          O(N)
 * Validate BST:              O(N) - visits every node
 * Kth Smallest:              O(H + K)
 *
 * SC ANALYSIS:
 * Recursive calls:           O(H) stack space
 * Iterative kthSmallest:     O(H) explicit stack
 * H = O(log N) balanced, O(N) skewed
 */
