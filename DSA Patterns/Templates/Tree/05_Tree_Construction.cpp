/*
 * TREE CONSTRUCTION
 * =================
 * Problems Covered:
 * 1. Build tree from Preorder + Inorder
 * 2. Build tree from Postorder + Inorder
 * 3. Build tree from Preorder + Postorder
 * 4. Build BST from Preorder traversal
 * 5. Serialize and Deserialize Binary Tree
 * 6. Construct tree from array representation (BFS style)
 *
 * INTUITION:
 * ----------
 * Preorder + Inorder:
 *   Preorder[0] is always the ROOT.
 *   Find root in inorder -> splits into left and right subtrees.
 *   Count of left subtree nodes = (inorder_root_idx - inStart).
 *   Recurse: next preorder root for left = preStart+1
 *            next preorder root for right = preStart+1+leftSize
 *   Use a hashmap for O(1) inorder index lookups.
 *
 * Postorder + Inorder:
 *   Postorder[last] is always ROOT.
 *   Same inorder splitting trick.
 *   Recurse on postorder from the end.
 *
 * Serialize/Deserialize:
 *   Preorder DFS: write values, write "#" for null.
 *   To deserialize: read tokens one by one.
 *   The order of reading naturally reconstructs the tree.
 *   Use a queue or index pointer to consume tokens.
 *
 * TC: O(N) with hashmap for all construction problems
 * SC: O(N) for hashmap + O(H) recursion stack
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
// 1. BUILD FROM PREORDER + INORDER
// -------------------------------------------------------
TreeNode* buildPreIn(vector<int>& pre, int preStart,
                     vector<int>& in, int inStart, int inEnd,
                     unordered_map<int,int>& inMap) {
    if (preStart >= (int)pre.size() || inStart > inEnd) return nullptr;
    int rootVal  = pre[preStart];
    int inIdx    = inMap[rootVal];
    int leftSize = inIdx - inStart;

    TreeNode* root = new TreeNode(rootVal);
    root->left  = buildPreIn(pre, preStart + 1,
                             in, inStart, inIdx - 1, inMap);
    root->right = buildPreIn(pre, preStart + 1 + leftSize,
                             in, inIdx + 1, inEnd, inMap);
    return root;
}

TreeNode* buildFromPreIn(vector<int> pre, vector<int> in) {
    unordered_map<int,int> inMap;
    for (int i = 0; i < (int)in.size(); i++) inMap[in[i]] = i;
    return buildPreIn(pre, 0, in, 0, in.size()-1, inMap);
}

// -------------------------------------------------------
// 2. BUILD FROM POSTORDER + INORDER
// -------------------------------------------------------
TreeNode* buildPostIn(vector<int>& post, int postEnd,
                      vector<int>& in, int inStart, int inEnd,
                      unordered_map<int,int>& inMap) {
    if (postEnd < 0 || inStart > inEnd) return nullptr;
    int rootVal  = post[postEnd];
    int inIdx    = inMap[rootVal];
    int leftSize = inIdx - inStart;

    TreeNode* root = new TreeNode(rootVal);
    // RIGHT subtree first (postorder: left,right,root -> right goes first from end)
    root->right = buildPostIn(post, postEnd - 1,
                              in, inIdx + 1, inEnd, inMap);
    root->left  = buildPostIn(post, postEnd - 1 - (inEnd - inIdx),
                              in, inStart, inIdx - 1, inMap);
    return root;
}

TreeNode* buildFromPostIn(vector<int> post, vector<int> in) {
    unordered_map<int,int> inMap;
    for (int i = 0; i < (int)in.size(); i++) inMap[in[i]] = i;
    return buildPostIn(post, post.size()-1, in, 0, in.size()-1, inMap);
}

// -------------------------------------------------------
// 3. BUILD BST FROM PREORDER
// Use valid range [min, max] for each node
// -------------------------------------------------------
TreeNode* buildBSTFromPre(vector<int>& pre, int& idx, int minVal, int maxVal) {
    if (idx >= (int)pre.size()) return nullptr;
    if (pre[idx] <= minVal || pre[idx] >= maxVal) return nullptr;
    TreeNode* root = new TreeNode(pre[idx++]);
    root->left  = buildBSTFromPre(pre, idx, minVal, root->val);
    root->right = buildBSTFromPre(pre, idx, root->val, maxVal);
    return root;
}

TreeNode* bstFromPreorder(vector<int>& pre) {
    int idx = 0;
    return buildBSTFromPre(pre, idx, INT_MIN, INT_MAX);
}

// -------------------------------------------------------
// 4. SERIALIZE AND DESERIALIZE
// -------------------------------------------------------
string serialize(TreeNode* root) {
    if (!root) return "#,";
    return to_string(root->val) + "," +
           serialize(root->left) +
           serialize(root->right);
}

TreeNode* deserHelper(queue<string>& tokens) {
    string val = tokens.front(); tokens.pop();
    if (val == "#") return nullptr;
    TreeNode* root = new TreeNode(stoi(val));
    root->left  = deserHelper(tokens);
    root->right = deserHelper(tokens);
    return root;
}

TreeNode* deserialize(string data) {
    queue<string> tokens;
    stringstream ss(data);
    string token;
    while (getline(ss, token, ',')) tokens.push(token);
    return deserHelper(tokens);
}

// -------------------------------------------------------
// 5. BUILD FROM BFS ARRAY (array index = heap index)
// -1 means null node
// -------------------------------------------------------
TreeNode* buildFromArray(vector<int>& arr, int i) {
    if (i >= (int)arr.size() || arr[i] == -1) return nullptr;
    TreeNode* root = new TreeNode(arr[i]);
    root->left  = buildFromArray(arr, 2*i + 1);
    root->right = buildFromArray(arr, 2*i + 2);
    return root;
}

// Helper: print inorder
void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

int main() {
    // Tree:       3
    //            / \
    //           9  20
    //             /  \
    //            15   7
    vector<int> preorder  = {3, 9, 20, 15, 7};
    vector<int> inorder_  = {9, 3, 15, 20, 7};
    vector<int> postorder = {9, 15, 7, 20, 3};

    cout << "Built from Pre+In: ";
    TreeNode* t1 = buildFromPreIn(preorder, inorder_);
    inorder(t1); cout << "\n";

    cout << "Built from Post+In: ";
    TreeNode* t2 = buildFromPostIn(postorder, inorder_);
    inorder(t2); cout << "\n";

    cout << "BST from Preorder {8,5,1,7,10,12}: ";
    vector<int> bstPre = {8, 5, 1, 7, 10, 12};
    TreeNode* bst = bstFromPreorder(bstPre);
    inorder(bst); cout << "\n";

    cout << "Serialize: ";
    string serialized = serialize(t1);
    cout << serialized << "\n";

    cout << "Deserialize inorder: ";
    TreeNode* t3 = deserialize(serialized);
    inorder(t3); cout << "\n";

    cout << "From array {1,2,3,4,5,-1,6}: ";
    vector<int> arr = {1, 2, 3, 4, 5, -1, 6};
    TreeNode* t4 = buildFromArray(arr, 0);
    inorder(t4); cout << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * buildFromPreIn:   O(N) with hashmap, O(N^2) without
 * buildFromPostIn:  O(N) with hashmap
 * bstFromPreorder:  O(N) - each element processed once
 * serialize:        O(N) - visits every node
 * deserialize:      O(N) - processes every token once
 * buildFromArray:   O(N)
 *
 * SC ANALYSIS:
 * Hashmap for inorder index:  O(N)
 * Recursion stack:            O(H)
 * Serialized string:          O(N) characters
 * Token queue:                O(N)
 */
