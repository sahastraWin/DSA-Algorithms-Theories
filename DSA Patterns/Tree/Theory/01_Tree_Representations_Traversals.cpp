#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// BINARY TREE NODE
// ─────────────────────────────────────────────
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
};

// ─────────────────────────────────────────────
// 1. RECURSIVE TRAVERSALS
// ─────────────────────────────────────────────
void preorder_recursive(TreeNode* root, vector<int>& result) {
    if (root == nullptr) return;
    result.push_back(root->val);           // process root FIRST
    preorder_recursive(root->left, result);
    preorder_recursive(root->right, result);
}

void inorder_recursive(TreeNode* root, vector<int>& result) {
    if (root == nullptr) return;
    inorder_recursive(root->left, result);
    result.push_back(root->val);           // process root in MIDDLE
    inorder_recursive(root->right, result);
}

void postorder_recursive(TreeNode* root, vector<int>& result) {
    if (root == nullptr) return;
    postorder_recursive(root->left, result);
    postorder_recursive(root->right, result);
    result.push_back(root->val);           // process root LAST
}

// ─────────────────────────────────────────────
// 2. ITERATIVE TRAVERSALS
// ─────────────────────────────────────────────

// Iterative Preorder — safe for skewed trees
vector<int> preorder_iterative(TreeNode* root) {
    vector<int> result;
    if (root == nullptr) return result;

    stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top();
        st.pop();
        result.push_back(node->val);

        // Push right first so left is processed first (LIFO)
        if (node->right) st.push(node->right);
        if (node->left)  st.push(node->left);
    }
    return result;
}

// Iterative Inorder — most commonly asked in FAANG
vector<int> inorder_iterative(TreeNode* root) {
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
        curr = st.top();
        st.pop();
        result.push_back(curr->val);
        // Move to right subtree
        curr = curr->right;
    }
    return result;
}

// Iterative Postorder — two stack trick
vector<int> postorder_iterative(TreeNode* root) {
    vector<int> result;
    if (root == nullptr) return result;

    stack<TreeNode*> st1, st2;
    st1.push(root);

    while (!st1.empty()) {
        TreeNode* node = st1.top();
        st1.pop();
        st2.push(node);

        if (node->left)  st1.push(node->left);
        if (node->right) st1.push(node->right);
    }

    while (!st2.empty()) {
        result.push_back(st2.top()->val);
        st2.pop();
    }
    return result;
}

// ─────────────────────────────────────────────
// 3. BFS LEVEL ORDER
// ─────────────────────────────────────────────
vector<vector<int>> level_order(TreeNode* root) {
    vector<vector<int>> result;
    if (root == nullptr) return result;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int level_size = q.size();          // freeze current level count
        vector<int> current_level;

        for (int i = 0; i < level_size; i++) {
            TreeNode* node = q.front();
            q.pop();
            current_level.push_back(node->val);

            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        result.push_back(current_level);
    }
    return result;
}

// ─────────────────────────────────────────────
// 4. GENERAL ROOTED TREE (N-ARY, ADJACENCY LIST)
//    0-indexed, undirected edges
// ─────────────────────────────────────────────
const int MAXN = 100005;
vector<int> adj[MAXN];
int parent_node[MAXN];
int depth[MAXN];
int subtree_size[MAXN];

// Recursive DFS on general tree
void dfs(int node, int par, int d) {
    parent_node[node] = par;
    depth[node] = d;
    subtree_size[node] = 1;

    for (int neighbor : adj[node]) {
        if (neighbor != par) {              // skip parent to avoid cycle
            dfs(neighbor, node, d + 1);
            subtree_size[node] += subtree_size[neighbor];
        }
    }
}

// Iterative DFS on general tree — safe for n=10^5
void dfs_iterative(int root, int n) {
    stack<pair<int,int>> st;               // {node, parent}
    st.push({root, -1});

    while (!st.empty()) {
        auto [node, par] = st.top();
        st.pop();

        parent_node[node] = par;

        for (int neighbor : adj[node]) {
            if (neighbor != par) {
                st.push({neighbor, node});
            }
        }
    }
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build sample binary tree:
    //        1
    //       / \
    //      2   3
    //     / \   \
    //    4   5   6
    TreeNode* root = new TreeNode(1);
    root->left             = new TreeNode(2);
    root->right            = new TreeNode(3);
    root->left->left       = new TreeNode(4);
    root->left->right      = new TreeNode(5);
    root->right->right     = new TreeNode(6);

    // Recursive
    vector<int> pre, in, post;
    preorder_recursive(root, pre);
    inorder_recursive(root, in);
    postorder_recursive(root, post);

    cout << "Preorder  (recursive): ";
    for (int x : pre)  cout << x << " "; cout << "\n";

    cout << "Inorder   (recursive): ";
    for (int x : in)   cout << x << " "; cout << "\n";

    cout << "Postorder (recursive): ";
    for (int x : post) cout << x << " "; cout << "\n";

    // Iterative
    cout << "Preorder  (iterative): ";
    for (int x : preorder_iterative(root))  cout << x << " ";
cout << "\n";

    cout << "Inorder   (iterative): ";
    for (int x : inorder_iterative(root))   cout << x << " ";
cout << "\n";

    cout << "Postorder (iterative): ";
    for (int x : postorder_iterative(root)) cout << x << " ";
cout << "\n";

    // Level order
    cout << "Level order:\n";
    for (auto& level : level_order(root)) {
        for (int x : level) cout << x << " ";
        cout << "\n";
    }

    // General tree (n=7, 0-indexed)
    //        0
    //      / | \
    //     1  2  3
    //    / \    |
    //   4   5   6
    int n = 7;
    adj[0].push_back(1); adj[1].push_back(0);
    adj[0].push_back(2); adj[2].push_back(0);
    adj[0].push_back(3); adj[3].push_back(0);
    adj[1].push_back(4); adj[4].push_back(1);
    adj[1].push_back(5); adj[5].push_back(1);
    adj[3].push_back(6); adj[6].push_back(3);

    dfs(0, -1, 0);

    cout << "\nGeneral Tree DFS from root 0:\n";
    cout << "Node | Depth | Parent | SubtreeSize\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << i << "  |   " << depth[i]
             << "   |   " << parent_node[i]
             << "    |   " << subtree_size[i] << "\n";
    }

    return 0;
}

/* ─────────────────────────────────────────────────────────
TIME COMPLEXITY:
  All traversals (pre/in/post/level-order): O(N)
    - Every node is visited exactly once
  General tree DFS: O(N + E) = O(N) since E = N-1 for a tree

SPACE COMPLEXITY:
  Recursive traversals:
    - O(H) call stack where H = height of tree
    - Best case (balanced): H = O(log N)
    - Worst case (skewed):  H = O(N) → STACK OVERFLOW RISK at N=10^5
  Iterative traversals:
    - O(H) explicit stack — same size but heap-allocated (safe)
  Level-order BFS:
    - O(W) where W = max width of tree
    - Worst case (complete binary tree): W = N/2 → O(N)
  General tree DFS (recursive):
    - O(N) for adj[], parent[], depth[], subtree_size[] arrays
    - O(H) call stack
    ─────────────────────────────────────────────────────────
*/
