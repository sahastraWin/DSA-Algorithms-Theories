#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
};

// ─────────────────────────────────────────────
// 1. BUILD FROM INORDER + PREORDER
//    LC 105 — Construct Binary Tree from Preorder and Inorder Traversal
// ─────────────────────────────────────────────
class BuildFromPreIn {
    vector<int> preorder;
    unordered_map<int,int> inorder_idx;  // val → index in inorder
    int preorder_idx = 0;

    TreeNode* build(int in_left, int in_right) {
        if (in_left > in_right) return nullptr;

        int root_val = preorder[preorder_idx++];
        TreeNode* root = new TreeNode(root_val);

        int mid = inorder_idx[root_val];

        // LEFT subtree first (preorder goes left before right)
        root->left  = build(in_left,  mid - 1);
        root->right = build(mid + 1,  in_right);

        return root;
    }

public:
    TreeNode* buildTree(vector<int>& preorder_arr, vector<int>& inorder_arr) {
        preorder = preorder_arr;
        int n = inorder_arr.size();

        for (int i = 0; i < n; i++) {
            inorder_idx[inorder_arr[i]] = i;
        }

        return build(0, n - 1);
    }
};

// ─────────────────────────────────────────────
// 2. BUILD FROM INORDER + POSTORDER
//    LC 106 — Construct Binary Tree from Inorder and Postorder Traversal
// ─────────────────────────────────────────────
class BuildFromInPost {
    vector<int> postorder;
    unordered_map<int,int> inorder_idx;
    int postorder_idx;

    TreeNode* build(int in_left, int in_right) {
        if (in_left > in_right) return nullptr;

        int root_val = postorder[postorder_idx--];
        TreeNode* root = new TreeNode(root_val);

        int mid = inorder_idx[root_val];

        // RIGHT subtree first (postorder reversed = right before left)
        root->right = build(mid + 1,  in_right);
        root->left  = build(in_left,  mid - 1);

        return root;
    }

public:
    TreeNode* buildTree(vector<int>& inorder_arr, vector<int>& postorder_arr) {
        postorder = postorder_arr;
        int n = inorder_arr.size();
        postorder_idx = n - 1;               // start from last element

        for (int i = 0; i < n; i++) {
            inorder_idx[inorder_arr[i]] = i;
        }

        return build(0, n - 1);
    }
};

// ─────────────────────────────────────────────
// 3. BUILD BST FROM SORTED ARRAY
//    LC 108 — Convert Sorted Array to BST
// ─────────────────────────────────────────────
TreeNode* sortedArrayToBST(vector<int>& nums, int left, int right) {
    if (left > right) return nullptr;

    int mid = left + (right - left) / 2;     // avoid overflow
    TreeNode* root = new TreeNode(nums[mid]);

    root->left  = sortedArrayToBST(nums, left,    mid - 1);
    root->right = sortedArrayToBST(nums, mid + 1, right);

    return root;
}

// ─────────────────────────────────────────────
// 4. SERIALIZE AND DESERIALIZE BINARY TREE
//    LC 297 — Serialize and Deserialize Binary Tree
// ─────────────────────────────────────────────
class Codec {
    // Preorder DFS — root, left, right
    // Null nodes encoded as "#"
    void serialize_helper(TreeNode* root, string& result) {
        if (root == nullptr) {
            result += "#,";
            return;
        }
        result += to_string(root->val) + ",";
        serialize_helper(root->left,  result);
        serialize_helper(root->right, result);
    }

    TreeNode* deserialize_helper(queue<string>& tokens) {
        string token = tokens.front();
        tokens.pop();

        if (token == "#") return nullptr;

        TreeNode* root = new TreeNode(stoi(token));
        root->left  = deserialize_helper(tokens);
        root->right = deserialize_helper(tokens);

        return root;
    }

public:
    string serialize(TreeNode* root) {
        string result = "";
        serialize_helper(root, result);
        return result;
    }

    TreeNode* deserialize(string data) {
        queue<string> tokens;
        stringstream ss(data);
        string token;

        while (getline(ss, token, ',')) {   // split by ','
            tokens.push(token);
        }

        return deserialize_helper(tokens);
    }
};

// ─────────────────────────────────────────────
// UTILITY: Print inorder to verify construction
// ─────────────────────────────────────────────
void print_inorder(TreeNode* root) {
    if (root == nullptr) return;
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

    // ── Test 1: Preorder + Inorder ──
    vector<int> preorder = {3, 9, 20, 15, 7};
    vector<int> inorder  = {9, 3, 15, 20, 7};

    BuildFromPreIn solver1;
    TreeNode* tree1 = solver1.buildTree(preorder, inorder);
    cout << "Built from Pre+In (inorder verify): ";
    print_inorder(tree1);
    cout << "\n";
    // Expected: 9 3 15 20 7

    // ── Test 2: Inorder + Postorder ──
    vector<int> postorder = {9, 15, 7, 20, 3};

    BuildFromInPost solver2;
    TreeNode* tree2 = solver2.buildTree(inorder, postorder);
    cout << "Built from In+Post (inorder verify): ";
    print_inorder(tree2);
    cout << "\n";
    // Expected: 9 3 15 20 7

    // ── Test 3: Sorted Array to BST ──
    vector<int> sorted_arr = {-10, -3, 0, 5, 9};
    TreeNode* bst = sortedArrayToBST(sorted_arr, 0, sorted_arr.size() - 1);
    cout << "BST from sorted array (inorder verify): ";
    print_inorder(bst);
    cout << "\n";
    // Expected: -10 -3 0 5 9 (same order since BST inorder = sorted)

    // ── Test 4: Serialize + Deserialize ──
    //        1
    //       / \
    //      2   3
    //       \
    //        4
    TreeNode* original = new TreeNode(1);
    original->left              = new TreeNode(2);
    original->right             = new TreeNode(3);
    original->left->right       = new TreeNode(4);

    Codec codec;
    string serialized = codec.serialize(original);
    cout << "Serialized: " << serialized << "\n";
    // Expected: "1,2,#,4,#,#,3,#,#,"

    TreeNode* deserialized = codec.deserialize(serialized);
    cout << "Deserialized (inorder verify): ";
    print_inorder(deserialized);
    cout << "\n";
    // Expected: 2 4 1 3

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Build from Preorder + Inorder:
    O(N) — each node visited once, O(1) hashmap lookup for inorder index
    Naive (without hashmap) = O(N²) due to linear scan

  Build from Inorder + Postorder:
    O(N) — same reasoning, hashmap gives O(1) splits

  Build BST from Sorted Array:
    O(N) — every element becomes exactly one node

  Serialize:
    O(N) — visits every node once including nulls
    Output string length = O(N * max_digits)

  Deserialize:
    O(N) — processes every token once from queue

SPACE COMPLEXITY:

  Build from Pre+In / In+Post:
    O(N) — hashmap stores all N inorder indices
    O(H) — recursion stack (H = height)
    Worst case (skewed): O(N) stack space

  Build BST from Sorted Array:
    O(H) = O(log N) recursion stack (always balanced)

  Serialize:
    O(N) — output string + O(H) recursion stack

  Deserialize:
    O(N) — token queue holds all 2N+1 tokens
    O(H) — recursion stack
    ─────────────────────────────────────────────────────────────────
*/
