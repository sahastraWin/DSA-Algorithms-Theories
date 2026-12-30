/*
 * LEVEL ORDER PROBLEMS
 * ====================
 * Problems Covered:
 * 1. Level Order Traversal (basic BFS)
 * 2. Zigzag Level Order
 * 3. Right Side View / Left Side View
 * 4. Average of Levels
 * 5. Maximum Width of Binary Tree
 * 6. Find Level of a Node
 * 7. Connect Next Right Pointers (perfect binary tree)
 * 8. Vertical Order Traversal
 *
 * INTUITION:
 * ----------
 * All level-order problems share a core BFS pattern:
 *   Use a queue; process all nodes at current level before moving next.
 *   The key trick: snapshot queue.size() BEFORE the inner loop.
 *   This tells you exactly how many nodes are on the current level.
 *
 * Zigzag: Use a flag to alternate direction. For left-to-right
 *   levels push normally; for right-to-left, push to front (or reverse).
 *
 * Right Side View: Last node processed at each level is visible from right.
 *
 * Max Width: Assign indices to nodes (like heap indexing):
 *   left child = 2*i, right child = 2*i+1.
 *   Width = last index - first index + 1 at each level.
 *   Normalize indices to prevent overflow.
 *
 * Vertical Order: Track (column, row) for each node using BFS.
 *   Group by column, sort by row, then by value within same row/col.
 *
 * TC: O(N) for all BFS-based problems
 * SC: O(W) where W = max width of tree (O(N) worst case)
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
// 1. LEVEL ORDER TRAVERSAL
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
// 2. ZIGZAG LEVEL ORDER
// -------------------------------------------------------
vector<vector<int>> zigzagLevel(TreeNode* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    bool leftToRight = true;
    while (!q.empty()) {
        int sz = q.size();
        deque<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (leftToRight) level.push_back(node->val);
            else             level.push_front(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(vector<int>(level.begin(), level.end()));
        leftToRight = !leftToRight;
    }
    return res;
}

// -------------------------------------------------------
// 3. RIGHT SIDE VIEW
// -------------------------------------------------------
vector<int> rightSideView(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (i == sz - 1) res.push_back(node->val); // last node in level
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return res;
}

// -------------------------------------------------------
// 4. AVERAGE OF LEVELS
// -------------------------------------------------------
vector<double> averageOfLevels(TreeNode* root) {
    vector<double> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        double sum = 0;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            sum += node->val;
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(sum / sz);
    }
    return res;
}

// -------------------------------------------------------
// 5. MAXIMUM WIDTH OF BINARY TREE
// Use heap-style indexing: left=2i, right=2i+1
// -------------------------------------------------------
int widthOfBinaryTree(TreeNode* root) {
    if (!root) return 0;
    int maxWidth = 0;
    // {node, index}
    queue<pair<TreeNode*, long long>> q;
    q.push({root, 0});
    while (!q.empty()) {
        int sz = q.size();
        long long firstIdx = q.front().second;
        long long lastIdx  = firstIdx;
        for (int i = 0; i < sz; i++) {
            auto [node, idx] = q.front(); q.pop();
            idx -= firstIdx; // normalize to prevent overflow
            lastIdx = idx;
            if (node->left)  q.push({node->left,  2 * idx});
            if (node->right) q.push({node->right, 2 * idx + 1});
        }
        maxWidth = max(maxWidth, (int)(lastIdx + 1));
    }
    return maxWidth;
}

// -------------------------------------------------------
// 6. FIND LEVEL OF A NODE (0-indexed)
// -------------------------------------------------------
int findLevel(TreeNode* root, int target) {
    if (!root) return -1;
    queue<TreeNode*> q;
    q.push(root);
    int level = 0;
    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (node->val == target) return level;
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        level++;
    }
    return -1;
}

// -------------------------------------------------------
// 7. VERTICAL ORDER TRAVERSAL
// {col -> [(row, val)]}
// -------------------------------------------------------
vector<vector<int>> verticalOrder(TreeNode* root) {
    if (!root) return {};
    map<int, vector<pair<int,int>>> colMap; // col -> [(row, val)]
    queue<tuple<TreeNode*, int, int>> q;    // node, row, col
    q.push({root, 0, 0});
    while (!q.empty()) {
        auto [node, row, col] = q.front(); q.pop();
        colMap[col].push_back({row, node->val});
        if (node->left)  q.push({node->left,  row + 1, col - 1});
        if (node->right) q.push({node->right, row + 1, col + 1});
    }
    vector<vector<int>> res;
    for (auto& [col, nodes] : colMap) {
        sort(nodes.begin(), nodes.end()); // sort by row, then value
        vector<int> col_vals;
        for (auto& [r, v] : nodes) col_vals.push_back(v);
        res.push_back(col_vals);
    }
    return res;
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
    //          9  20
    //            /  \
    //           15   7
    TreeNode* root = new TreeNode(3);
    root->left  = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left  = new TreeNode(15);
    root->right->right = new TreeNode(7);

    cout << "Level Order:\n";
    for (auto& level : levelOrder(root)) {
        for (int x : level) cout << x << " "; cout << "\n";
    }

    cout << "Zigzag:\n";
    for (auto& level : zigzagLevel(root)) {
        for (int x : level) cout << x << " "; cout << "\n";
    }

    cout << "Right Side View: ";
    for (int x : rightSideView(root)) cout << x << " "; cout << "\n";

    cout << "Avg of Levels: ";
    for (double x : averageOfLevels(root)) cout << x << " "; cout << "\n";

    cout << "Max Width: " << widthOfBinaryTree(root) << "\n";
    cout << "Level of 15: " << findLevel(root, 15) << "\n";

    cout << "Vertical Order:\n";
    for (auto& col : verticalOrder(root)) {
        for (int x : col) cout << x << " "; cout << "\n";
    }

    return 0;
}

/*
 * TC ANALYSIS:
 * All BFS problems:          O(N) - visit each node once
 * Vertical Order:            O(N log N) due to map and sort
 * Max Width:                 O(N)
 *
 * SC ANALYSIS:
 * Queue storage:             O(W) where W = max nodes at any level
 * Worst case (complete tree): O(N/2) = O(N) for last level
 * Vertical Order map:        O(N)
 */
