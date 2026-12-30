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
// 2. BFS — BREADTH-FIRST SEARCH (Level-Order Traversal)
// ============================================================================
/*
INTUITION:
  Visit nodes LEVEL BY LEVEL — all nodes at depth 0 first, then depth 1, etc.
  Uses a QUEUE (FIFO) to process nodes in the order they were discovered.

  KEY TRICK: to separate nodes level-by-level, read the queue SIZE at the
  START of each level (before pushing any new children). Process exactly
  that many nodes, then start the next level.

  APPLICATIONS:
    - Level-order traversal output.
    - Finding height/depth of tree.
    - Right/left side view (last/first node of each level).
    - Minimum depth (BFS finds shortest path first).
    - Connecting nodes at the same level (like "next right pointer").

  Think: standing outside a building, you visit the ground floor first,
  then floor 1, then floor 2... always finishing the current floor before
  going up. The queue naturally handles the ordering.
*/
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();  // number of nodes at this level
        vector<int> level;
        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        result.push_back(level);
    }
    return result;
}

// Right side view: last node of each level
vector<int> rightSideView(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (i == sz - 1) res.push_back(node->val); // last = rightmost
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return res;
}
/*
  TC: O(n)
  SC: O(w) where w = max width of tree (at most n/2 for complete trees)
*/

int main() {
    cout << "===== 2. BFS LEVEL-ORDER =====\n";
    TreeNode* root = newNode(1);
    root->left = newNode(2); root->right = newNode(3);
    root->left->left = newNode(4); root->left->right = newNode(5);
    root->right->right = newNode(6);
    auto levels = levelOrder(root);
    for(int i=0;i<(int)levels.size();i++) {
        cout << "Level " << i << ": "; for(int v:levels[i]) cout<<v<<" "; cout<<"\n";
    }
    auto rsv = rightSideView(root);
    cout << "Right side view: "; for(int v:rsv) cout<<v<<" "; cout<<"\n"; // 1 3 6
    return 0;
}
