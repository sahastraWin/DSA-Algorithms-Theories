#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};
TreeNode* newNode(int v) { return new TreeNode(v); }

// ============================================================================
// 1. DFS — DEPTH-FIRST SEARCH (Pre / In / Post Order Traversals)
// ============================================================================
/*
INTUITION:
  A tree is a graph with no cycles. DFS on a tree simply means recursing
  into children one by one. There are THREE canonical orderings:

  PRE-ORDER  (Root → Left → Right):
    Process the node BEFORE its children.
    Use: copying a tree, serialization, building a prefix expression.
    "Visit me, then explore what's below me."

  IN-ORDER   (Left → Root → Right):
    Process the node BETWEEN its children.
    Use: BST traversal gives SORTED output (the most important BST property).
    "Explore everything smaller first, then visit me, then everything larger."

  POST-ORDER (Left → Right → Root):
    Process the node AFTER all children.
    Use: deleting a tree, computing subtree sizes, evaluating expression trees.
    "Only visit me when everything below is fully resolved."

  ITERATIVE VERSION (using explicit stack) avoids recursion-stack overflow
  for very deep trees (skewed trees can reach O(n) recursion depth).

  Think: you're a reporter visiting a company hierarchy.
    Pre = interview boss first, then team.
    In = left department, then boss, then right department.
    Post = hear from everyone below before interviewing the boss.
*/
void preOrder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    res.push_back(root->val);   // visit root FIRST
    preOrder(root->left, res);
    preOrder(root->right, res);
}

void inOrder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    inOrder(root->left, res);
    res.push_back(root->val);   // visit root BETWEEN children
    inOrder(root->right, res);
}

void postOrder(TreeNode* root, vector<int>& res) {
    if (!root) return;
    postOrder(root->left, res);
    postOrder(root->right, res);
    res.push_back(root->val);   // visit root LAST
}

// Iterative in-order (avoids deep recursion)
vector<int> inOrderIterative(TreeNode* root) {
    vector<int> res;
    stack<TreeNode*> stk;
    TreeNode* cur = root;
    while (cur || !stk.empty()) {
        while (cur) { stk.push(cur); cur = cur->left; } // go as far left as possible
        cur = stk.top(); stk.pop();
        res.push_back(cur->val);
        cur = cur->right; // now explore right subtree
    }
    return res;
}
/*
  TC: O(n) — every node visited exactly once
  SC: O(h) recursion stack, h = tree height; O(n) worst case (skewed)
*/

int main() {
    cout << "===== 1. DFS TRAVERSALS =====\n";
    TreeNode* root = newNode(1);
    root->left = newNode(2); root->right = newNode(3);
    root->left->left = newNode(4); root->left->right = newNode(5);
    root->right->right = newNode(6);
    vector<int> pre, in, post;
    preOrder(root, pre); inOrder(root, in); postOrder(root, post);
    cout << "Pre:  "; for(int v:pre)  cout<<v<<" "; cout<<"\n"; // 1 2 4 5 3 6
    cout << "In:   "; for(int v:in)   cout<<v<<" "; cout<<"\n"; // 4 2 5 1 3 6
    cout << "Post: "; for(int v:post) cout<<v<<" "; cout<<"\n"; // 4 5 2 6 3 1
    auto inIter = inOrderIterative(root);
    cout << "In(iter): "; for(int v:inIter) cout<<v<<" "; cout<<"\n";
    return 0;
}
