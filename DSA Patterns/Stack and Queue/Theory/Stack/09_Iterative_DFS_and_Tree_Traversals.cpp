/*
 * Stack for DFS - Iterative Graph/Tree Traversal
 * Theory code from the "Stack" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

void dfsIterative(vector<vector<int>>& adj, int start, int n) {
    vector<bool> visited(n, false);
    stack<int> st;

    st.push(start);
    visited[start] = true;

    while (!st.empty()) {
        int node = st.top(); st.pop();
        cout << node << " ";  // process node

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                st.push(neighbor);
            }
        }
    }
}

vector<int> inorder(TreeNode* root) {
    vector<int> result;
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != nullptr || !st.empty()) {
        // Go as far left as possible
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }

        // Process node
        curr = st.top(); st.pop();
        result.push_back(curr->val);

        // Move to right subtree
        curr = curr->right;
    }

    return result;
}

vector<int> preorder(TreeNode* root) {
    vector<int> result;
    if (!root) return result;
    stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        result.push_back(node->val);  // process BEFORE children

        // Push right first so left is processed first (LIFO)
        if (node->right) st.push(node->right);
        if (node->left)  st.push(node->left);
    }

    return result;
}

vector<int> postorder(TreeNode* root) {
    vector<int> result;
    if (!root) return result;
    stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        result.push_back(node->val);

        // Push left first, right second
        if (node->left)  st.push(node->left);
        if (node->right) st.push(node->right);
    }

    reverse(result.begin(), result.end());  // reverse gives postorder
    return result;
}

int main() {
    vector<vector<int>> adj = {{1, 2}, {0, 3}, {0}, {1}};
    dfsIterative(adj, 0, 4);
    cout << "\n";
    TreeNode* r = new TreeNode(1);
    r->left = new TreeNode(2); r->right = new TreeNode(3);
    r->left->left = new TreeNode(4); r->left->right = new TreeNode(5);
    assert((inorder(r) == vector<int>{4, 2, 5, 1, 3}));
    assert((preorder(r) == vector<int>{1, 2, 4, 5, 3}));
    assert((postorder(r) == vector<int>{4, 5, 2, 3, 1}));
    cout << "Stack for DFS: all checks passed\n";
    return 0;
}
