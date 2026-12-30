#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
};

// ─────────────────────────────────────────────
// 1. SEARCH IN BST
//    LC 700 — Search in a Binary Search Tree
// ─────────────────────────────────────────────
TreeNode* searchBST(TreeNode* root, int val) {
    if (root == nullptr) return nullptr;
    if (root->val == val) return root;

    if (val < root->val)
        return searchBST(root->left, val);
    else
        return searchBST(root->right, val);
}

// Iterative version — preferred for large trees
TreeNode* searchBST_iterative(TreeNode* root, int val) {
    while (root != nullptr) {
        if (root->val == val)      return root;
        else if (val < root->val)  root = root->left;
        else                       root = root->right;
    }
    return nullptr;
}

// ─────────────────────────────────────────────
// 2. INSERT IN BST
//    LC 701 — Insert into a Binary Search Tree
// ─────────────────────────────────────────────
TreeNode* insertBST(TreeNode* root, int val) {
    if (root == nullptr) return new TreeNode(val);  // attach here

    if (val < root->val)
        root->left  = insertBST(root->left,  val);
    else
        root->right = insertBST(root->right, val);

    return root;  // return current node to maintain linkage
}

// ─────────────────────────────────────────────
// 3. DELETE IN BST
//    LC 450 — Delete Node in a BST
// ─────────────────────────────────────────────

// Helper: find leftmost (minimum) node in a subtree
TreeNode* findMin(TreeNode* node) {
    while (node->left != nullptr)
        node = node->left;
    return node;
}

TreeNode* deleteBST(TreeNode* root, int val) {
    if (root == nullptr) return nullptr;

    if (val < root->val) {
        root->left  = deleteBST(root->left,  val);
    } else if (val > root->val) {
        root->right = deleteBST(root->right, val);
    } else {
        // Found the node to delete — 3 cases

        // Case 1: no left child
        if (root->left == nullptr) {
            TreeNode* right_child = root->right;
            delete root;
            return right_child;
        }
        // Case 2: no right child
        if (root->right == nullptr) {
            TreeNode* left_child = root->left;
            delete root;
            return left_child;
        }
        // Case 3: two children
        // Find inorder successor (smallest in right subtree)
        TreeNode* successor = findMin(root->right);
        root->val   = successor->val;               // copy successor value up
        root->right = deleteBST(root->right, successor->val); // delete successor
    }
    return root;
}

// ─────────────────────────────────────────────
// 4. VALIDATE BST
//    LC 98 — Validate Binary Search Tree
// ─────────────────────────────────────────────

// Use long long to handle INT_MIN / INT_MAX edge cases
bool validateBST(TreeNode* root, long long min_val, long long max_val) {
    if (root == nullptr) return true;

    // Current node must be strictly within (min_val, max_val)
    if (root->val <= min_val || root->val >= max_val) return false;

    return validateBST(root->left,  min_val,    root->val) &&
           validateBST(root->right, root->val,  max_val);
}

bool isValidBST(TreeNode* root) {
    return validateBST(root, LLONG_MIN, LLONG_MAX);
}

// Alternative: inorder traversal — check strictly increasing
bool isValidBST_inorder(TreeNode* root) {
    long long prev = LLONG_MIN;
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != nullptr || !st.empty()) {
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top(); st.pop();

        if (curr->val <= prev) return false;  // not strictly increasing
        prev = curr->val;

        curr = curr->right;
    }
    return true;
}

// ─────────────────────────────────────────────
// 5. KTH SMALLEST IN BST
//    LC 230 — Kth Smallest Element in a BST
// ─────────────────────────────────────────────
int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != nullptr || !st.empty()) {
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top(); st.pop();

        k--;
        if (k == 0) return curr->val;  // kth element found

        curr = curr->right;
    }
    return -1;  // k > number of nodes
}

// ─────────────────────────────────────────────
// 6. LCA IN BST
//    LC 235 — Lowest Common Ancestor of BST
//    Key: use BST property, NOT generic LCA
// ─────────────────────────────────────────────
TreeNode* lcaBST(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == nullptr) return nullptr;

    // Both nodes in left subtree
    if (p->val < root->val && q->val < root->val)
        return lcaBST(root->left, p, q);

    // Both nodes in right subtree
    if (p->val > root->val && q->val > root->val)
        return lcaBST(root->right, p, q);

    // Split point — one on each side (or one equals root)
    return root;
}

// Iterative LCA in BST — O(H) time, O(1) space
TreeNode* lcaBST_iterative(TreeNode* root, TreeNode* p, TreeNode* q) {
    while (root != nullptr) {
        if (p->val < root->val && q->val < root->val)
            root = root->left;
        else if (p->val > root->val && q->val > root->val)
            root = root->right;
        else
            return root;
    }
    return nullptr;
}

// ─────────────────────────────────────────────
// 7. BST TO SORTED ARRAY AND BACK
// ─────────────────────────────────────────────
void bstToArray(TreeNode* root, vector<int>& arr) {
    if (root == nullptr) return;
    bstToArray(root->left,  arr);
    arr.push_back(root->val);   // inorder = sorted
    bstToArray(root->right, arr);
}

TreeNode* sortedArrayToBST(vector<int>& nums, int left, int right) {
    if (left > right) return nullptr;
    int mid = left + (right - left) / 2;
    TreeNode* root = new TreeNode(nums[mid]);
    root->left  = sortedArrayToBST(nums, left,    mid - 1);
    root->right = sortedArrayToBST(nums, mid + 1, right);
    return root;
}

// ─────────────────────────────────────────────
// UTILITY: Print inorder
// ─────────────────────────────────────────────
void print_inorder(TreeNode* root) {
    if (!root) return;
    print_inorder(root->left);
    cout << root->val << " ";
    print_inorder(root->right);
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build BST:
    //        5
    //       / \
    //      3   7
    //     / \ / \
    //    2  4 6   8
    TreeNode* root = nullptr;
    for (int val : {5, 3, 7, 2, 4, 6, 8})
        root = insertBST(root, val);

    cout << "BST inorder (should be sorted): ";
    print_inorder(root);
    cout << "\n";
    // Expected: 2 3 4 5 6 7 8

    // Search
    TreeNode* found = searchBST_iterative(root, 4);
    cout << "Search 4: " << (found ? "found" : "not found") << "\n";

    TreeNode* not_found = searchBST_iterative(root, 9);
    cout << "Search 9: " << (not_found ? "found" : "not found") << "\n";

    // Validate
    cout << "Is valid BST: " << (isValidBST(root) ? "yes" : "no") << "\n";

    // Kth smallest
    cout << "3rd smallest: " << kthSmallest(root, 3) << "\n";
    // Expected: 4

    // LCA
    TreeNode* p = searchBST(root, 2);
    TreeNode* q = searchBST(root, 4);
    TreeNode* lca = lcaBST_iterative(root, p, q);
    cout << "LCA(2, 4): " << lca->val << "\n";
    // Expected: 3

    // Delete node with two children
    root = deleteBST(root, 3);
    cout << "After deleting 3 (inorder): ";
    print_inorder(root);
    cout << "\n";
    // Expected: 2 4 5 6 7 8

    // BST to array and back
    vector<int> arr;
    bstToArray(root, arr);
    cout << "BST to array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    TreeNode* rebuilt = sortedArrayToBST(arr, 0, arr.size() - 1);
    cout << "Rebuilt BST inorder: ";
    print_inorder(rebuilt);
    cout << "\n";

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Search (recursive + iterative):
    Average: O(log N) — balanced BST
    Worst:   O(N)     — skewed BST (chain)

  Insert:
    Average: O(log N)
    Worst:   O(N)

  Delete:
    Average: O(log N) — finding node + finding successor
    Worst:   O(N)

  Validate BST (min/max bounds):
    O(N) — every node visited exactly once

  Validate BST (inorder iterative):
    O(N) — full inorder traversal

  Kth Smallest (iterative inorder):
    O(H + k) — go down to leftmost then k steps
    Worst: O(N)

  LCA in BST:
    Average: O(log N) — BST property halves search space
    Worst:   O(N)     — skewed tree

  BST to Sorted Array:
    O(N) — full inorder traversal

  Sorted Array to BST:
    O(N) — every element becomes one node

SPACE COMPLEXITY:

  Search iterative:    O(1)
  Search recursive:    O(H)
  Insert recursive:    O(H)
  Delete recursive:    O(H)
  Validate (bounds):   O(H) recursion stack
  Validate (inorder):  O(H) explicit stack
  Kth Smallest:        O(H) explicit stack
  LCA iterative:       O(1)
  LCA recursive:       O(H)

  Where H = O(log N) balanced, O(N) skewed
  ─────────────────────────────────────────────────────────────────
*/
