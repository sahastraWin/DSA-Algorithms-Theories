/*
 * TREE DIMENSIONS & GEOMETRY
 * ==========================
 * Problems Covered:
 * 1. Height / Depth of Binary Tree
 * 2. Width of Binary Tree (max nodes at any level)
 * 3. Diameter of Binary Tree
 * 4. Boundary Traversal of Binary Tree
 * 5. Top View of Binary Tree
 * 6. Bottom View of Binary Tree
 * 7. Left View / Right View
 * 8. Diagonal Traversal
 *
 * INTUITION:
 * ----------
 * Height: Recursive postorder. Height = 1 + max(leftH, rightH).
 *
 * Diameter: At each node, through-path = leftH + rightH.
 *   Update global max; return height to parent.
 *
 * Boundary Traversal:
 *   3 parts: left boundary (top to bottom, exclude leaf),
 *            all leaves (left to right),
 *            right boundary (bottom to top, exclude leaf).
 *   Handle root separately.
 *
 * Top/Bottom View:
 *   Assign horizontal distance (hd) to each node using BFS:
 *   root = 0, left child = hd-1, right child = hd+1.
 *   Top View: first node seen at each hd (BFS ensures top-first).
 *   Bottom View: last node seen at each hd (BFS ensures bottom-last).
 *   Use a map<hd, val>.
 *
 * Diagonal Traversal:
 *   Nodes on same diagonal: going right doesn't change diagonal,
 *   going left increases diagonal by 1.
 *   Use map<diagonal, list of nodes>.
 *
 * TC: O(N) for all traversal/view problems
 * SC: O(N) for BFS queue/map, O(H) for DFS stack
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
// 1. HEIGHT (max depth from root to deepest leaf)
// -------------------------------------------------------
int height(TreeNode* root) {
    if (!root) return 0;
    return 1 + max(height(root->left), height(root->right));
}

// -------------------------------------------------------
// 2. WIDTH (max nodes at any single level)
// -------------------------------------------------------
int maxWidth(TreeNode* root) {
    if (!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    int maxW = 0;
    while (!q.empty()) {
        int sz = q.size();
        maxW = max(maxW, sz);
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return maxW;
}

// -------------------------------------------------------
// 3. DIAMETER (longest path between any two nodes, in edges)
// -------------------------------------------------------
int diam = 0;

int heightForDiam(TreeNode* root) {
    if (!root) return 0;
    int lh = heightForDiam(root->left);
    int rh = heightForDiam(root->right);
    diam = max(diam, lh + rh);
    return 1 + max(lh, rh);
}

int diameter(TreeNode* root) {
    diam = 0;
    heightForDiam(root);
    return diam;
}

// -------------------------------------------------------
// 4. BOUNDARY TRAVERSAL (anticlockwise)
// -------------------------------------------------------
bool isLeaf(TreeNode* node) {
    return !node->left && !node->right;
}

void addLeftBoundary(TreeNode* root, vector<int>& res) {
    TreeNode* cur = root->left;
    while (cur) {
        if (!isLeaf(cur)) res.push_back(cur->val);
        cur = cur->left ? cur->left : cur->right;
    }
}

void addLeaves(TreeNode* root, vector<int>& res) {
    if (!root) return;
    if (isLeaf(root)) { res.push_back(root->val); return; }
    addLeaves(root->left, res);
    addLeaves(root->right, res);
}

void addRightBoundary(TreeNode* root, vector<int>& res) {
    TreeNode* cur = root->right;
    vector<int> tmp;
    while (cur) {
        if (!isLeaf(cur)) tmp.push_back(cur->val);
        cur = cur->right ? cur->right : cur->left;
    }
    for (int i = tmp.size() - 1; i >= 0; i--) res.push_back(tmp[i]);
}

vector<int> boundaryTraversal(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    if (!isLeaf(root)) res.push_back(root->val);
    addLeftBoundary(root, res);
    addLeaves(root, res);
    addRightBoundary(root, res);
    return res;
}

// -------------------------------------------------------
// 5. TOP VIEW (first node visible at each horizontal distance)
// -------------------------------------------------------
vector<int> topView(TreeNode* root) {
    if (!root) return {};
    map<int, int> hdMap; // hd -> first node value
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [node, hd] = q.front(); q.pop();
        if (!hdMap.count(hd)) hdMap[hd] = node->val; // first = top
        if (node->left)  q.push({node->left,  hd - 1});
        if (node->right) q.push({node->right, hd + 1});
    }
    vector<int> res;
    for (auto& [hd, val] : hdMap) res.push_back(val);
    return res;
}

// -------------------------------------------------------
// 6. BOTTOM VIEW (last node at each horizontal distance)
// -------------------------------------------------------
vector<int> bottomView(TreeNode* root) {
    if (!root) return {};
    map<int, int> hdMap; // hd -> last node value
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [node, hd] = q.front(); q.pop();
        hdMap[hd] = node->val; // keep overwriting = last = bottom
        if (node->left)  q.push({node->left,  hd - 1});
        if (node->right) q.push({node->right, hd + 1});
    }
    vector<int> res;
    for (auto& [hd, val] : hdMap) res.push_back(val);
    return res;
}

// -------------------------------------------------------
// 7. LEFT VIEW (first node at each level)
// -------------------------------------------------------
vector<int> leftView(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (i == 0) res.push_back(node->val); // first of level
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return res;
}

// -------------------------------------------------------
// 8. DIAGONAL TRAVERSAL
// Going right = same diagonal, going left = diagonal + 1
// -------------------------------------------------------
vector<vector<int>> diagonalTraversal(TreeNode* root) {
    if (!root) return {};
    map<int, vector<int>> diagMap;
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [node, d] = q.front(); q.pop();
        diagMap[d].push_back(node->val);
        if (node->left)  q.push({node->left,  d + 1}); // left: diagonal increases
        if (node->right) q.push({node->right, d});      // right: same diagonal
    }
    vector<vector<int>> res;
    for (auto& [d, vals] : diagMap) res.push_back(vals);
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
    //          1
    //        /   \
    //       2     3
    //      / \   / \
    //     4   5 6   7
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};
    TreeNode* root = build(arr, 0);

    cout << "Height:    " << height(root)   << "\n"; // 3
    cout << "Width:     " << maxWidth(root) << "\n"; // 4
    cout << "Diameter:  " << diameter(root) << "\n"; // 4

    cout << "Boundary:  ";
    for (int x : boundaryTraversal(root)) cout << x << " "; cout << "\n";
    // 1 2 4 5 6 7 3

    cout << "Top View:  ";
    for (int x : topView(root)) cout << x << " "; cout << "\n";
    // 4 2 1 3 7

    cout << "Bot View:  ";
    for (int x : bottomView(root)) cout << x << " "; cout << "\n";
    // 4 5 1 6 7 (varies by tie-breaking)

    cout << "Left View: ";
    for (int x : leftView(root)) cout << x << " "; cout << "\n";
    // 1 2 4

    cout << "Diagonal:\n";
    for (auto& diag : diagonalTraversal(root)) {
        for (int x : diag) cout << x << " "; cout << "\n";
    }

    return 0;
}

/*
 * TC ANALYSIS:
 * Height:             O(N)
 * maxWidth:           O(N)
 * diameter:           O(N)
 * boundaryTraversal:  O(N)
 * topView:            O(N log N) due to ordered map
 * bottomView:         O(N log N) due to ordered map
 * leftView:           O(N)
 * diagonalTraversal:  O(N log N) due to ordered map
 *
 * SC ANALYSIS:
 * BFS-based (top/bottom/diagonal): O(N) queue + O(N) map
 * DFS-based (height/diameter/boundary): O(H) stack
 */
