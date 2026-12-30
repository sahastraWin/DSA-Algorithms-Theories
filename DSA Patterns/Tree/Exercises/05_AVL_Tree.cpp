#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 5. AVL TREE — Self-Balancing BST
// ============================================================================
/*
INTUITION:
  AVL trees keep the tree HEIGHT-BALANCED at all times:
    For every node: |height(left) - height(right)| ≤ 1  (Balance Factor ∈ {-1, 0, 1})

  After each insert/delete, we check the balance factor up the insertion path.
  If BF > 1 or BF < -1 → perform ROTATIONS to restore balance.

  FOUR ROTATION CASES (named by the imbalance direction):
    RIGHT ROTATION (LL case): left-left heavy → rotate right.
    LEFT ROTATION  (RR case): right-right heavy → rotate left.
    LEFT-RIGHT     (LR case): left-right heavy → rotate left then right.
    RIGHT-LEFT     (RL case): right-left heavy → rotate right then left.

  ROTATION intuition: a rotation swaps a node with one of its children
  while preserving BST order. Like re-rooting a subtree.

  GUARANTEE: AVL tree always has height O(log n) → all operations O(log n).

  Think: AVL tree is like a perfectly balanced mobile (hanging sculpture).
  Whenever one side gets too heavy (height diff > 1), you rotate the
  node to redistribute weight and restore perfect balance.
*/
struct AVLNode {
    int val, height;
    AVLNode *left, *right;
    AVLNode(int v) : val(v), height(1), left(nullptr), right(nullptr) {}
};

int avlHeight(AVLNode* n) { return n ? n->height : 0; }
int avlBF(AVLNode* n) { return n ? avlHeight(n->left) - avlHeight(n->right) : 0; }
void avlUpdateH(AVLNode* n) {
    if (n) n->height = 1 + max(avlHeight(n->left), avlHeight(n->right));
}

AVLNode* rotateRight(AVLNode* y) {   // LL case
    AVLNode* x  = y->left;
    AVLNode* T2 = x->right;
    x->right = y; y->left = T2;
    avlUpdateH(y); avlUpdateH(x);
    return x;                         // x is new root of this subtree
}

AVLNode* rotateLeft(AVLNode* x) {    // RR case
    AVLNode* y  = x->right;
    AVLNode* T2 = y->left;
    y->left = x; x->right = T2;
    avlUpdateH(x); avlUpdateH(y);
    return y;
}

AVLNode* avlBalance(AVLNode* node) {
    avlUpdateH(node);
    int bf = avlBF(node);
    if (bf > 1) {                                // LEFT heavy
        if (avlBF(node->left) < 0)              // LR case: first rotate left
            node->left = rotateLeft(node->left);
        return rotateRight(node);               // LL case (or after LR fix)
    }
    if (bf < -1) {                               // RIGHT heavy
        if (avlBF(node->right) > 0)             // RL case: first rotate right
            node->right = rotateRight(node->right);
        return rotateLeft(node);                // RR case (or after RL fix)
    }
    return node; // balanced
}

AVLNode* avlInsert(AVLNode* node, int val) {
    if (!node) return new AVLNode(val);
    if (val < node->val) node->left  = avlInsert(node->left,  val);
    else if (val > node->val) node->right = avlInsert(node->right, val);
    else return node; // duplicate
    return avlBalance(node);
}

AVLNode* avlMinNode(AVLNode* node) {
    while (node->left) node = node->left; return node;
}

AVLNode* avlDelete(AVLNode* node, int val) {
    if (!node) return nullptr;
    if (val < node->val) node->left  = avlDelete(node->left,  val);
    else if (val > node->val) node->right = avlDelete(node->right, val);
    else {
        if (!node->left || !node->right) {
            AVLNode* tmp = node->left ? node->left : node->right;
            if (!tmp) return nullptr;
            *node = *tmp;
        } else {
            AVLNode* succ = avlMinNode(node->right);
            node->val = succ->val;
            node->right = avlDelete(node->right, succ->val);
        }
    }
    return avlBalance(node);
}
/*
  TC: O(log n) guaranteed for insert/delete/search
  SC: O(n)  — n nodes; O(log n) recursion stack
*/

int main() {
    cout << "===== 5. AVL TREE =====\n";
    AVLNode* avlRoot = nullptr;
    for(int v:{10,20,30,40,50,25}) avlRoot = avlInsert(avlRoot, v);
    cout << "AVL height after inserting {10,20,30,40,50,25}: " << avlHeight(avlRoot) << "\n"; // 3
    avlRoot = avlDelete(avlRoot, 30);
    cout << "AVL height after deleting 30: " << avlHeight(avlRoot) << "\n"; // 3
    return 0;
}
