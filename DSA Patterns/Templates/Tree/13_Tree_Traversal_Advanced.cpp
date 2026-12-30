/*
 * TREE TRAVERSAL - ADVANCED PATTERNS
 * ====================================
 * Problems Covered:
 * 1. Morris Inorder Traversal (O(1) space)
 * 2. Morris Preorder Traversal (O(1) space)
 * 3. Inorder Successor in Binary Tree (not BST)
 * 4. Iterative Postorder (single stack)
 * 5. Reverse Level Order Traversal
 * 6. Spiral / Zigzag Traversal
 * 7. Boundary Traversal (revisited cleanly)
 * 8. N-ary Tree Traversal
 *
 * INTUITION:
 * ----------
 * Morris Traversal (O(1) space, no stack/recursion):
 *   Uses the concept of THREADED binary trees.
 *   For each node:
 *     If NO left child: visit (inorder), go right.
 *     If HAS left child:
 *       Find inorder predecessor (rightmost of left subtree).
 *       If predecessor's right is null:
 *         Create thread (predecessor->right = current), go left.
 *       If predecessor's right is current (thread exists):
 *         Remove thread, visit current, go right.
 *   The thread temporarily connects the predecessor back to current
 *   so we can return after exploring the left subtree.
 *
 * Single Stack Postorder:
 *   Use prev pointer to track last visited node.
 *   If coming back from right child: process current node.
 *   If stack top's right = prev or stack top has no right: process.
 *   Else: push right child.
 *
 * Reverse Level Order:
 *   Normal BFS but push to front of result, OR
 *   Normal BFS, reverse at end.
 *
 * TC: O(N) for all traversals
 * SC: O(1) for Morris, O(H) for iterative stack, O(N) for BFS
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// N-ary node
struct NaryNode {
    int val;
    vector<NaryNode*> children;
    NaryNode(int x) : val(x) {}
};

// -------------------------------------------------------
// 1. MORRIS INORDER TRAVERSAL (O(1) extra space)
// -------------------------------------------------------
vector<int> morrisInorder(TreeNode* root) {
    vector<int> res;
    TreeNode* curr = root;
    while (curr) {
        if (!curr->left) {
            res.push_back(curr->val); // no left: visit and go right
            curr = curr->right;
        } else {
            // Find inorder predecessor (rightmost of left subtree)
            TreeNode* pred = curr->left;
            while (pred->right && pred->right != curr)
                pred = pred->right;

            if (!pred->right) {
                // Thread not yet created: create it, go left
                pred->right = curr;
                curr = curr->left;
            } else {
                // Thread exists: remove it, visit current, go right
                pred->right = nullptr;
                res.push_back(curr->val);
                curr = curr->right;
            }
        }
    }
    return res;
}

// -------------------------------------------------------
// 2. MORRIS PREORDER TRAVERSAL (O(1) extra space)
// Same as inorder but visit BEFORE going left
// -------------------------------------------------------
vector<int> morrisPreorder(TreeNode* root) {
    vector<int> res;
    TreeNode* curr = root;
    while (curr) {
        if (!curr->left) {
            res.push_back(curr->val);
            curr = curr->right;
        } else {
            TreeNode* pred = curr->left;
            while (pred->right && pred->right != curr)
                pred = pred->right;

            if (!pred->right) {
                res.push_back(curr->val); // VISIT HERE (before going left)
                pred->right = curr;
                curr = curr->left;
            } else {
                pred->right = nullptr;
                curr = curr->right;       // no visit here (already visited)
            }
        }
    }
    return res;
}

// -------------------------------------------------------
// 3. ITERATIVE POSTORDER (single stack, with prev pointer)
// -------------------------------------------------------
vector<int> iterativePostorder(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st;
    TreeNode* prev = nullptr;
    TreeNode* curr = root;

    while (curr || !st.empty()) {
        while (curr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        // If no right child or right already processed
        if (!curr->right || curr->right == prev) {
            res.push_back(curr->val);
            st.pop();
            prev = curr;
            curr = nullptr;
        } else {
            curr = curr->right;
        }
    }
    return res;
}

// -------------------------------------------------------
// 4. INORDER SUCCESSOR IN BINARY TREE (NOT BST)
// -------------------------------------------------------
TreeNode* inorderSuccessor(TreeNode* root, TreeNode* target) {
    vector<TreeNode*> inorderList;
    // Collect inorder sequence
    function<void(TreeNode*)> inorder = [&](TreeNode* node) {
        if (!node) return;
        inorder(node->left);
        inorderList.push_back(node);
        inorder(node->right);
    };
    inorder(root);
    for (int i = 0; i < (int)inorderList.size() - 1; i++) {
        if (inorderList[i] == target) return inorderList[i + 1];
    }
    return nullptr; // target is last node
}

// -------------------------------------------------------
// 5. REVERSE LEVEL ORDER TRAVERSAL
// -------------------------------------------------------
vector<vector<int>> reverseLevelOrder(TreeNode* root) {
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
    reverse(res.begin(), res.end());
    return res;
}

// -------------------------------------------------------
// 6. SPIRAL / ZIGZAG TRAVERSAL
// -------------------------------------------------------
vector<vector<int>> spiralTraversal(TreeNode* root) {
    vector<vector<int>> res;
    if (!root) return res;
    deque<TreeNode*> dq;
    dq.push_back(root);
    bool leftToRight = true;

    while (!dq.empty()) {
        int sz = dq.size();
        vector<int> level;
        if (leftToRight) {
            for (int i = 0; i < sz; i++) {
                TreeNode* node = dq.front(); dq.pop_front();
                level.push_back(node->val);
                if (node->left)  dq.push_back(node->left);
                if (node->right) dq.push_back(node->right);
            }
        } else {
            for (int i = 0; i < sz; i++) {
                TreeNode* node = dq.back(); dq.pop_back();
                level.push_back(node->val);
                if (node->right) dq.push_front(node->right);
                if (node->left)  dq.push_front(node->left);
            }
        }
        res.push_back(level);
        leftToRight = !leftToRight;
    }
    return res;
}

// -------------------------------------------------------
// 7. N-ARY TREE PREORDER
// -------------------------------------------------------
vector<int> naryPreorder(NaryNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<NaryNode*> st;
    st.push(root);
    while (!st.empty()) {
        NaryNode* node = st.top(); st.pop();
        res.push_back(node->val);
        // Push children in reverse order so leftmost is processed first
        for (int i = node->children.size() - 1; i >= 0; i--)
            st.push(node->children[i]);
    }
    return res;
}

// -------------------------------------------------------
// 8. N-ARY TREE LEVEL ORDER
// -------------------------------------------------------
vector<vector<int>> naryLevelOrder(NaryNode* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<NaryNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            NaryNode* node = q.front(); q.pop();
            level.push_back(node->val);
            for (NaryNode* child : node->children) q.push(child);
        }
        res.push_back(level);
    }
    return res;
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
    //       4
    //      / \
    //     2   6
    //    / \ / \
    //   1  3 5  7
    vector<int> arr = {4, 2, 6, 1, 3, 5, 7};
    TreeNode* root = build(arr, 0);

    cout << "Morris Inorder:   ";
    for (int x : morrisInorder(root)) cout << x << " "; cout << "\n";
    // 1 2 3 4 5 6 7

    cout << "Morris Preorder:  ";
    for (int x : morrisPreorder(root)) cout << x << " "; cout << "\n";
    // 4 2 1 3 6 5 7

    cout << "Iterative PostOrd:";
    for (int x : iterativePostorder(root)) cout << x << " "; cout << "\n";
    // 1 3 2 5 7 6 4

    cout << "Reverse Level:\n";
    for (auto& lv : reverseLevelOrder(root)) {
        for (int x : lv) cout << x << " "; cout << "\n";
    }

    cout << "Spiral:\n";
    for (auto& lv : spiralTraversal(root)) {
        for (int x : lv) cout << x << " "; cout << "\n";
    }

    // N-ary tree: 1 -> {3,2,4}, 3 -> {5,6}
    NaryNode* nRoot = new NaryNode(1);
    NaryNode* n3 = new NaryNode(3);
    NaryNode* n2 = new NaryNode(2);
    NaryNode* n4 = new NaryNode(4);
    NaryNode* n5 = new NaryNode(5);
    NaryNode* n6 = new NaryNode(6);
    n3->children = {n5, n6};
    nRoot->children = {n3, n2, n4};

    cout << "N-ary Preorder: ";
    for (int x : naryPreorder(nRoot)) cout << x << " "; cout << "\n";
    // 1 3 5 6 2 4

    cout << "N-ary Level Order:\n";
    for (auto& lv : naryLevelOrder(nRoot)) {
        for (int x : lv) cout << x << " "; cout << "\n";
    }

    return 0;
}

/*
 * TC ANALYSIS:
 * morrisInorder:          O(N) - each node visited at most twice
 * morrisPreorder:         O(N) - each node visited at most twice
 * iterativePostorder:     O(N)
 * inorderSuccessor:       O(N)
 * reverseLevelOrder:      O(N)
 * spiralTraversal:        O(N)
 * naryPreorder:           O(N)
 * naryLevelOrder:         O(N)
 *
 * SC ANALYSIS:
 * Morris traversals:      O(1) extra space (no stack/recursion)
 * iterativePostorder:     O(H) stack
 * BFS-based:              O(W) queue where W = max width
 * inorderSuccessor:       O(N) for inorder list
 */
