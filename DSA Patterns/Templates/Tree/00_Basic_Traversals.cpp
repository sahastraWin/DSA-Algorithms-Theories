/*
 * BASIC TREE TRAVERSALS
 * =====================
 * Problems Covered:
 * 1. Inorder Traversal   (Left -> Root -> Right)
 * 2. Preorder Traversal  (Root -> Left -> Right)
 * 3. Postorder Traversal (Left -> Right -> Root)
 * 4. Level Order Traversal (BFS)
 * 5. Iterative Inorder
 * 6. Iterative Preorder
 * 7. Iterative Postorder
 *
 * INTUITION:
 * ----------
 * Think of a tree as a recursive structure.
 * - Inorder: Visit left subtree completely, then root, then right.
 *   Used for BST to get sorted order.
 * - Preorder: Visit root first, then explore left and right.
 *   Used to copy/serialize a tree.
 * - Postorder: Explore both children before visiting root.
 *   Used to delete a tree or compute sizes bottom-up.
 * - Level Order: Use a queue. Process nodes level by level.
 *   Think of it as BFS on a graph.
 * For iterative versions, simulate the call stack manually using
 * an explicit stack (DFS) or queue (BFS).
 *
 * TC: O(N) for all traversals - visit each node once
 * SC: O(H) for recursive (call stack), O(N) worst case for iterative stack/queue
 *     where H = height of tree, N = number of nodes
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
// 1. RECURSIVE INORDER (Left -> Root -> Right)
// -------------------------------------------------------
void inorder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    inorder(root->left, res);
    res.push_back(root->val);
    inorder(root->right, res);
}

// -------------------------------------------------------
// 2. RECURSIVE PREORDER (Root -> Left -> Right)
// -------------------------------------------------------
void preorder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    res.push_back(root->val);
    preorder(root->left, res);
    preorder(root->right, res);
}

// -------------------------------------------------------
// 3. RECURSIVE POSTORDER (Left -> Right -> Root)
// -------------------------------------------------------
void postorder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    postorder(root->left, res);
    postorder(root->right, res);
    res.push_back(root->val);
}

// -------------------------------------------------------
// 4. LEVEL ORDER (BFS using queue)
// -------------------------------------------------------
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(level);
    }
    return res;
}

// -------------------------------------------------------
// 5. ITERATIVE INORDER
// -------------------------------------------------------
vector<int> iterativeInorder(TreeNode* root) {
    vector<int> res;
    stack<TreeNode*> st;
    TreeNode* curr = root;
    while (curr || !st.empty()) {
        while (curr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top(); st.pop();
        res.push_back(curr->val);
        curr = curr->right;
    }
    return res;
}

// -------------------------------------------------------
// 6. ITERATIVE PREORDER
// -------------------------------------------------------
vector<int> iterativePreorder(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        res.push_back(node->val);
        if (node->right) st.push(node->right); // right first so left is processed first
        if (node->left)  st.push(node->left);
    }
    return res;
}

// -------------------------------------------------------
// 7. ITERATIVE POSTORDER (using 2 stacks)
// -------------------------------------------------------
vector<int> iterativePostorder(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st1, st2;
    st1.push(root);
    while (!st1.empty()) {
        TreeNode* node = st1.top(); st1.pop();
        st2.push(node);
        if (node->left)  st1.push(node->left);
        if (node->right) st1.push(node->right);
    }
    while (!st2.empty()) {
        res.push_back(st2.top()->val);
        st2.pop();
    }
    return res;
}

// -------------------------------------------------------
// Helper: Build tree from array (0-indexed, -1 = null)
// -------------------------------------------------------
TreeNode* buildTree(vector<int>& arr, int i) {
    if (i >= (int)arr.size() || arr[i] == -1) return nullptr;
    TreeNode* root = new TreeNode(arr[i]);
    root->left  = buildTree(arr, 2*i + 1);
    root->right = buildTree(arr, 2*i + 2);
    return root;
}

int main() {
    // Example tree:
    //        1
    //       / \
    //      2   3
    //     / \   \
    //    4   5   6
    vector<int> arr = {1, 2, 3, 4, 5, -1, 6};
    TreeNode* root = buildTree(arr, 0);

    vector<int> res;

    cout << "Inorder:   ";
    inorder(root, res); for (int x : res) cout << x << " "; cout << "\n"; res.clear();

    cout << "Preorder:  ";
    preorder(root, res); for (int x : res) cout << x << " "; cout << "\n"; res.clear();

    cout << "Postorder: ";
    postorder(root, res); for (int x : res) cout << x << " "; cout << "\n"; res.clear();

    cout << "Level Order:\n";
    auto lo = levelOrder(root);
    for (auto& level : lo) { for (int x : level) cout << x << " "; cout << "\n"; }

    cout << "Iterative Inorder:   ";
    for (int x : iterativeInorder(root)) cout << x << " "; cout << "\n";

    cout << "Iterative Preorder:  ";
    for (int x : iterativePreorder(root)) cout << x << " "; cout << "\n";

    cout << "Iterative Postorder: ";
    for (int x : iterativePostorder(root)) cout << x << " "; cout << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * All traversals: O(N) - each node visited exactly once
 *
 * SC ANALYSIS:
 * Recursive: O(H) call stack where H = height
 *   - Best/Avg (balanced): O(log N)
 *   - Worst (skewed):      O(N)
 * Iterative stack/queue:   O(N) in worst case
 * Level Order queue:       O(W) where W = max width of tree, O(N) worst case
 */
