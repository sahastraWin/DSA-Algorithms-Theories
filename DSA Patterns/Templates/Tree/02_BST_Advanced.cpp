/*
 * BST ADVANCED
 * ============
 * Problems Covered:
 * 1. Lowest Common Ancestor (LCA) in BST
 * 2. Convert Sorted Array to Balanced BST
 * 3. BST to Greater Sum Tree
 * 4. Two Sum in BST (find pair with given sum)
 * 5. Recover BST (two nodes swapped by mistake)
 * 6. Merge two BSTs into sorted list
 *
 * INTUITION:
 * ----------
 * LCA in BST:
 *   Both p and q are smaller than root -> LCA is in left subtree.
 *   Both are greater -> LCA is in right subtree.
 *   Otherwise root itself is the LCA (split point).
 *
 * Sorted Array -> Balanced BST:
 *   Always pick the middle element as root (ensures balance).
 *   Recursively do the same for left half and right half.
 *
 * Greater Sum Tree:
 *   Reverse inorder (Right -> Root -> Left) gives descending order.
 *   Maintain a running sum; add to each node as we visit.
 *
 * Two Sum in BST:
 *   Use inorder (sorted) + two pointer OR use a HashSet.
 *   Inorder iterator approach: one forward, one backward.
 *
 * Recover BST:
 *   Inorder of BST should be sorted. Find the two swapped nodes:
 *   first swap: first node where arr[i] > arr[i+1]
 *   second swap: last node where arr[i] > arr[i+1]
 *   Then swap their values.
 *
 * TC: O(N) for most; O(log N) for LCA in BST
 * SC: O(H) recursion stack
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
// 1. LCA IN BST
// -------------------------------------------------------
TreeNode* lcaBST(TreeNode* root, int p, int q) {
    if (!root) return nullptr;
    if (p < root->val && q < root->val) return lcaBST(root->left, p, q);
    if (p > root->val && q > root->val) return lcaBST(root->right, p, q);
    return root; // split point = LCA
}

// Iterative version
TreeNode* lcaBSTIter(TreeNode* root, int p, int q) {
    while (root) {
        if (p < root->val && q < root->val) root = root->left;
        else if (p > root->val && q > root->val) root = root->right;
        else return root;
    }
    return nullptr;
}

// -------------------------------------------------------
// 2. SORTED ARRAY TO BALANCED BST
// -------------------------------------------------------
TreeNode* sortedArrayToBST(vector<int>& arr, int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = lo + (hi - lo) / 2;
    TreeNode* root = new TreeNode(arr[mid]);
    root->left  = sortedArrayToBST(arr, lo, mid - 1);
    root->right = sortedArrayToBST(arr, mid + 1, hi);
    return root;
}

// -------------------------------------------------------
// 3. BST TO GREATER SUM TREE
// Reverse inorder: Right -> Root -> Left
// -------------------------------------------------------
void toGreaterSumTree(TreeNode* root, int& runSum) {
    if (!root) return;
    toGreaterSumTree(root->right, runSum);
    runSum     += root->val;
    root->val   = runSum;
    toGreaterSumTree(root->left, runSum);
}

// -------------------------------------------------------
// 4. TWO SUM IN BST
// Collect inorder (sorted), then two pointer
// -------------------------------------------------------
void collectInorder(TreeNode* root, vector<int>& arr) {
    if (!root) return;
    collectInorder(root->left, arr);
    arr.push_back(root->val);
    collectInorder(root->right, arr);
}

bool findTargetInBST(TreeNode* root, int k) {
    vector<int> arr;
    collectInorder(root, arr);
    int lo = 0, hi = (int)arr.size() - 1;
    while (lo < hi) {
        int s = arr[lo] + arr[hi];
        if (s == k)  return true;
        if (s < k)   lo++;
        else         hi--;
    }
    return false;
}

// -------------------------------------------------------
// 5. RECOVER BST (two nodes swapped)
// -------------------------------------------------------
TreeNode *first = nullptr, *second = nullptr, *prevNode = nullptr;

void findSwapped(TreeNode* root) {
    if (!root) return;
    findSwapped(root->left);
    if (prevNode && prevNode->val > root->val) {
        if (!first) first = prevNode;   // first violation: take the larger (prev)
        second = root;              // second violation: take the smaller (curr)
    }
    prevNode = root;
    findSwapped(root->right);
}

void recoverTree(TreeNode* root) {
    first = second = prevNode = nullptr;
    findSwapped(root);
    if (first && second) swap(first->val, second->val);
}

// -------------------------------------------------------
// 6. MERGE TWO BSTs INTO SORTED LIST
// Inorder both -> merge two sorted arrays
// -------------------------------------------------------
vector<int> mergeBSTs(TreeNode* r1, TreeNode* r2) {
    vector<int> a1, a2, merged;
    collectInorder(r1, a1);
    collectInorder(r2, a2);
    int i = 0, j = 0;
    while (i < (int)a1.size() && j < (int)a2.size()) {
        if (a1[i] <= a2[j]) merged.push_back(a1[i++]);
        else                 merged.push_back(a2[j++]);
    }
    while (i < (int)a1.size()) merged.push_back(a1[i++]);
    while (j < (int)a2.size()) merged.push_back(a2[j++]);
    return merged;
}

// Helpers
TreeNode* insertBST(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left  = insertBST(root->left, val);
    else                 root->right = insertBST(root->right, val);
    return root;
}

int main() {
    // BST:   6
    //       / \
    //      2   8
    //     / \ / \
    //    0  4 7  9
    //      / \
    //     3   5
    TreeNode* root = nullptr;
    for (int x : {6, 2, 8, 0, 4, 7, 9, 3, 5})
        root = insertBST(root, x);

    cout << "LCA(2,8): " << lcaBST(root, 2, 8)->val << "\n"; // 6
    cout << "LCA(2,4): " << lcaBST(root, 2, 4)->val << "\n"; // 2

    vector<int> sorted = {1, 2, 3, 4, 5, 6, 7};
    TreeNode* balanced = sortedArrayToBST(sorted, 0, sorted.size() - 1);
    cout << "Mid of sorted->BST root: " << balanced->val << "\n"; // 4

    cout << "Two Sum 9 in BST: " << findTargetInBST(root, 9) << "\n"; // 1

    // Recover BST - swap two nodes manually
    TreeNode* rr = nullptr;
    for (int x : {3, 2, 4, 1}) rr = insertBST(rr, x);
    // Manually swap 3 and 1 (root and leftmost)
    swap(rr->val, rr->left->left->val); // now tree has 1,2,4,3 (corrupted)
    recoverTree(rr);
    cout << "Recovered root: " << rr->val << "\n"; // should be 3

    TreeNode* bst2 = nullptr;
    for (int x : {10, 5, 15}) bst2 = insertBST(bst2, x);
    auto merged = mergeBSTs(root, bst2);
    cout << "Merged: ";
    for (int x : merged) cout << x << " ";
    cout << "\n";

    return 0;
}

/*
 * TC ANALYSIS:
 * LCA in BST:                O(H) - H = height
 * Sorted Array to BST:       O(N)
 * Greater Sum Tree:          O(N)
 * Two Sum in BST:            O(N) inorder + O(N) two pointer = O(N)
 * Recover BST:               O(N) inorder scan
 * Merge Two BSTs:            O(M + N) for merge step
 *
 * SC ANALYSIS:
 * LCA / Greater Sum / Recover: O(H) stack
 * Sorted Array to BST:         O(N) result tree + O(log N) stack
 * Two Sum / Merge:             O(N) extra array storage
 */
