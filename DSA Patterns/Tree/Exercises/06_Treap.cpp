#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 6. TREAP — Randomized BST (Tree + Heap)
// ============================================================================
/*
INTUITION:
  A Treap is a BST on KEYS with HEAP ORDER on random PRIORITIES.
    - BST property on keys: left.key < root.key < right.key.
    - MAX-HEAP property on priorities: parent.priority ≥ child.priority.

  When you insert a node with a random priority, the resulting shape of
  the Treap is RANDOM. A random BST has expected height O(log n), so
  all operations are O(log n) in expectation without explicit rotations.

  SPLIT(key): split the Treap into two: keys ≤ key and keys > key.
    If root.key ≤ key → left tree + split(root.right, key)
    Else              → split(root.left, key) + right tree

  MERGE(L, R): merge two Treaps (all keys in L < all keys in R).
    Compare priorities of L and R roots: highest priority becomes new root.

  INSERT = split at key + merge with new node.
  DELETE = split to isolate node + merge the two halves.

  Treap is elegant: a single random priority per node automatically
  maintains balance — no complex rotation logic needed!

  Think: BST gives SEARCH order. Random priorities give BALANCED SHAPE.
  It's like randomly shuffling an array before building a BST —
  the result is balanced with high probability.
*/
struct TreapNode {
    int key, priority;
    TreapNode *left, *right;
    TreapNode(int k) : key(k), priority(rand()), left(nullptr), right(nullptr) {}
};

// Split into [keys <= key] and [keys > key]
pair<TreapNode*, TreapNode*> treapSplit(TreapNode* t, int key) {
    if (!t) return {nullptr, nullptr};
    if (t->key <= key) {
        auto [l, r] = treapSplit(t->right, key);
        t->right = l;
        return {t, r};
    } else {
        auto [l, r] = treapSplit(t->left, key);
        t->left = r;
        return {l, t};
    }
}

// Merge two treaps (all keys in l < all keys in r)
TreapNode* treapMerge(TreapNode* l, TreapNode* r) {
    if (!l) return r;
    if (!r) return l;
    if (l->priority > r->priority) { l->right = treapMerge(l->right, r); return l; }
    else                           { r->left  = treapMerge(l, r->left);  return r; }
}

TreapNode* treapInsert(TreapNode* root, int key) {
    auto [l, r] = treapSplit(root, key - 1); // split: [<key] and [>=key]
    TreapNode* newN = new TreapNode(key);
    return treapMerge(treapMerge(l, newN), r);
}

TreapNode* treapDelete(TreapNode* root, int key) {
    auto [l, mr] = treapSplit(root, key - 1);  // l = [< key]
    auto [m,  r] = treapSplit(mr,   key);       // m = [= key], r = [> key]
    // discard m (the deleted node)
    return treapMerge(l, r);
}

bool treapSearch(TreapNode* t, int key) {
    if (!t) return false;
    if (t->key == key) return true;
    if (key < t->key) return treapSearch(t->left, key);
    return treapSearch(t->right, key);
}
/*
  TC: O(log n) expected for all operations (O(n) worst case, negligible probability)
  SC: O(n)
*/

int main() {
    cout << "===== 6. TREAP =====\n";
    srand(42);
    TreapNode* treapRoot = nullptr;
    for(int v:{5,3,7,1,4}) treapRoot = treapInsert(treapRoot, v);
    cout << "Search 4: " << treapSearch(treapRoot, 4) << "\n"; // 1
    cout << "Search 9: " << treapSearch(treapRoot, 9) << "\n"; // 0
    treapRoot = treapDelete(treapRoot, 3);
    cout << "Search 3 after delete: " << treapSearch(treapRoot, 3) << "\n"; // 0
    return 0;
}
