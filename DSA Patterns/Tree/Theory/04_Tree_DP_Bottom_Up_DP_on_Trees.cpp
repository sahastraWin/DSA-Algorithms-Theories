#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
};

// ─────────────────────────────────────────────
// 1. DIAMETER OF BINARY TREE
//    LC 543 — Diameter of Binary Tree
//
//    diameter = longest path between any two nodes
//    path does NOT need to pass through root
//    answer is in edges (not nodes)
// ─────────────────────────────────────────────
class DiameterSolver {
    int diameter = 0;   // global answer updated during DFS

    // Returns: height of subtree rooted at node
    // Height of null = -1 (so leaf has height 0)
    int dfs(TreeNode* node) {
        if (node == nullptr) return -1;

        int left_height  = dfs(node->left);
        int right_height = dfs(node->right);

        // Path through current node = edges going left + edges going right
        // left_height + 1 = edges from node down to deepest left node
        // right_height + 1 = edges from node down to deepest right node
        int path_through = (left_height + 1) + (right_height + 1);
        diameter = max(diameter, path_through);

        return 1 + max(left_height, right_height);
    }

public:
    int diameterOfBinaryTree(TreeNode* root) {
        diameter = 0;
        dfs(root);
        return diameter;
    }
};

// ─────────────────────────────────────────────
// 2. MAXIMUM PATH SUM
//    LC 124 — Binary Tree Maximum Path Sum
//
//    path = any sequence of nodes connected by edges
//    each node appears at most once
//    must contain at least one node
// ─────────────────────────────────────────────
class MaxPathSumSolver {
    int global_max = INT_MIN;

    // Returns: max path sum starting at node going DOWN (single direction)
    // We take max with 0 to discard negative branches
    int dfs(TreeNode* node) {
        if (node == nullptr) return 0;

        // max(0, ...) = discard branch if it contributes negatively
        int left_gain  = max(0, dfs(node->left));
        int right_gain = max(0, dfs(node->right));

        // Path through current node (can use both left and right)
        int path_through = node->val + left_gain + right_gain;
        global_max = max(global_max, path_through);

        // Return only one direction upward (parent can only extend one side)
        return node->val + max(left_gain, right_gain);
    }

public:
    int maxPathSum(TreeNode* root) {
        global_max = INT_MIN;
        dfs(root);
        return global_max;
    }
};

// ─────────────────────────────────────────────
// 3. HOUSE ROBBER III
//    LC 337 — House Robber III
//
//    Cannot rob two directly connected nodes
//    Return pair: {max_if_robbed, max_if_not_robbed}
// ─────────────────────────────────────────────
class HouseRobberSolver {
    // Returns: {rob_current, skip_current}
    pair<int,int> dfs(TreeNode* node) {
        if (node == nullptr) return {0, 0};

        auto [left_rob,  left_skip]  = dfs(node->left);
        auto [right_rob, right_skip] = dfs(node->right);

        // If we rob current node: must skip both children
        int rob_current  = node->val + left_skip + right_skip;

        // If we skip current node: children can be robbed OR skipped (take max)
        int skip_current = max(left_rob, left_skip) + max(right_rob, right_skip);

        return {rob_current, skip_current};
    }

public:
    int rob(TreeNode* root) {
        auto [rob_root, skip_root] = dfs(root);
        return max(rob_root, skip_root);
    }
};

// ─────────────────────────────────────────────
// 4. HEIGHT OF BINARY TREE
//    (Foundation for almost all Tree DP)
// ─────────────────────────────────────────────
int height(TreeNode* node) {
    if (node == nullptr) return -1;       // -1 for edge count definition
    return 1 + max(height(node->left), height(node->right));
}

// ─────────────────────────────────────────────
// 5. MAXIMUM DEPTH (SAME AS HEIGHT, LC 104)
//    Returns number of nodes on longest path (not edges)
// ─────────────────────────────────────────────
int maxDepth(TreeNode* node) {
    if (node == nullptr) return 0;        // 0 for node count definition
    return 1 + max(maxDepth(node->left), maxDepth(node->right));
}

// ─────────────────────────────────────────────
// 6. TREE DP TEMPLATE — GENERAL N-ARY TREE
//    For competitive programming (adjacency list)
//    Example: compute subtree size + height together
// ─────────────────────────────────────────────
const int MAXN = 100005;
vector<int> adj[MAXN];
int subtree_size[MAXN];
int subtree_height[MAXN];
int dp_rob[MAXN];       // max robbery if we rob node i
int dp_skip[MAXN];      // max robbery if we skip node i
int node_val[MAXN];     // node values

void dfs_general(int node, int par) {
    subtree_size[node]   = 1;
    subtree_height[node] = 0;
    dp_rob[node]         = node_val[node];
    dp_skip[node]        = 0;

    for (int child : adj[node]) {
        if (child == par) continue;

        dfs_general(child, node);

        subtree_size[node]   += subtree_size[child];
        subtree_height[node]  = max(subtree_height[node],
                                    1 + subtree_height[child]);

        // House robber DP on general tree
        dp_rob[node]  += dp_skip[child];
        dp_skip[node] += max(dp_rob[child], dp_skip[child]);
    }
}

// ─────────────────────────────────────────────
// UTILITY: Build tree from array (0 = null)
// ─────────────────────────────────────────────
TreeNode* buildTree(vector<int>& vals) {
    if (vals.empty() || vals[0] == 0) return nullptr;
    TreeNode* root = new TreeNode(vals[0]);
    queue<TreeNode*> q;
    q.push(root);
    int i = 1;
    while (!q.empty() && i < (int)vals.size()) {
        TreeNode* node = q.front(); q.pop();
        if (i < (int)vals.size() && vals[i] != 0) {
            node->left = new TreeNode(vals[i]);
            q.push(node->left);
        }
        i++;
        if (i < (int)vals.size() && vals[i] != 0) {
            node->right = new TreeNode(vals[i]);
            q.push(node->right);
        }
        i++;
    }
    return root;
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ── Test 1: Diameter ──
    //        1
    //       / \
    //      2   3
    //     / \
    //    4   5
    vector<int> t1 = {1, 2, 3, 4, 5};
    TreeNode* tree1 = buildTree(t1);

    DiameterSolver ds;
    cout << "Diameter: " << ds.diameterOfBinaryTree(tree1) << "\n";
    // Expected: 3 (path: 4→2→1→3 or 5→2→1→3)

    // ── Test 2: Max Path Sum ──
    //      -10
    //      /  \
    //     9   20
    //        /  \
    //       15   7
    vector<int> t2 = {-10, 9, 20, 0, 0, 15, 7};
    TreeNode* tree2 = buildTree(t2);

    MaxPathSumSolver ms;
    cout << "Max Path Sum: " << ms.maxPathSum(tree2) << "\n";
    // Expected: 42 (path: 15→20→7)

    // ── Test 3: House Robber III ──
    //     3
    //    / \
    //   2   3
    //    \   \
    //     3   1
    TreeNode* tree3 = new TreeNode(3);
    tree3->left              = new TreeNode(2);
    tree3->right             = new TreeNode(3);
    tree3->left->right       = new TreeNode(3);
    tree3->right->right      = new TreeNode(1);

    HouseRobberSolver hr;
    cout << "House Robber III: " << hr.rob(tree3) << "\n";
    // Expected: 7 (rob 3 + 3 + 1 = 7)

    // ── Test 4: General tree DP (N-ary, adjacency list) ──
    //     0-indexed
    //        0(val=3)
    //       / \
    //    1(2)  2(3)
    //      \     \
    //      3(3)  4(1)
    int n = 5;
    node_val[0]=3; node_val[1]=2; node_val[2]=3;
    node_val[3]=3; node_val[4]=1;

    adj[0].push_back(1); adj[1].push_back(0);
    adj[0].push_back(2); adj[2].push_back(0);
    adj[1].push_back(3); adj[3].push_back(1);
    adj[2].push_back(4); adj[4].push_back(2);

    dfs_general(0, -1);

    cout << "\nGeneral Tree DP:\n";
    cout << "Node | SubtreeSize | Height | Rob | Skip\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << i
             << "  |      " << subtree_size[i]
             << "      |   "  << subtree_height[i]
             << "    |  "     << dp_rob[i]
             << "  |  "       << dp_skip[i] << "\n";
    }
    cout << "Max robbery from root: "
         << max(dp_rob[0], dp_skip[0]) << "\n";
    // Expected: 7

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Diameter:
    O(N) — each node visited exactly once in DFS
    Global update is O(1) per node

  Maximum Path Sum:
    O(N) — each node visited exactly once
    max(0, gain) check is O(1) per node

  House Robber III (binary tree):
    O(N) — each node visited exactly once
    pair return is O(1) per node

  General Tree DP (N-ary):
    O(N) — each node and edge processed once
    Total work across all adjacency lists = O(N + E) = O(N)

SPACE COMPLEXITY:

  Diameter:
    O(H) — recursion stack
    Worst case (skewed): O(N)
    Best case (balanced): O(log N)

  Maximum Path Sum:
    O(H) — recursion stack

  House Robber III:
    O(H) — recursion stack
    pair<int,int> return is O(1) extra per frame

  General Tree DP:
    O(N) — adj[], dp arrays of size N
    O(H) — recursion stack
    Worst case stack: O(N) for chain tree

─────────────────────────────────────────────────────────────────
*/
