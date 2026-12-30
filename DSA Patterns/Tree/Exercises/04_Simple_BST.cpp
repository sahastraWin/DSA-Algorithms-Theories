#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 4. SIMPLE BST — Binary Search Tree
// ============================================================================
/*
INTUITION:
  BST Property: for any node u,
    ALL values in the LEFT subtree < u.val
    ALL values in the RIGHT subtree > u.val

  This ordering enables O(log n) AVERAGE search, insert, delete
  by halving the search space at each step (like binary search).

  OPERATIONS:
    SEARCH: compare with root. If equal → found. If less → go left. If greater → go right.
    INSERT: search until you reach null → insert there.
    DELETE: three cases:
      (1) Leaf: just remove.
      (2) One child: replace node with its child.
      (3) Two children: replace with IN-ORDER SUCCESSOR (smallest in right subtree),
          then delete the successor from the right subtree.

  INORDER TRAVERSAL of a BST = SORTED array. This is the most important
  property to remember — an in-order traversal validates BST correctness.

  WORST CASE: sorted input creates a skewed tree → O(n). Use balanced BSTs
  (AVL, Red-Black) to guarantee O(log n).

  Think: BST is like a sorted phone book arranged as a tree. Searching
  for a name means going left (earlier in alphabet) or right (later)
  at each page until you find the entry or reach an empty slot.
*/
struct BST
{
    struct Node
    {
        int val;
        Node *left, *right;
        Node(int v) : val(v), left(nullptr), right(nullptr) {}
    };
    Node *root = nullptr;

    Node *insert(Node *node, int val)
    {
        if (!node)
            return new Node(val);
        if (val < node->val)
            node->left = insert(node->left, val);
        else if (val > node->val)
            node->right = insert(node->right, val);
        return node; // ignore duplicates
    }

    bool search(Node *node, int val)
    {
        if (!node)
            return false;
        if (val == node->val)
            return true;
        if (val < node->val)
            return search(node->left, val);
        return search(node->right, val);
    }

    Node *minNode(Node *node)
    { // find in-order successor's leftmost node
        while (node->left)
            node = node->left;
        return node;
    }

    Node *remove(Node *node, int val)
    {
        if (!node)
            return nullptr;
        if (val < node->val)
            node->left = remove(node->left, val);
        else if (val > node->val)
            node->right = remove(node->right, val);
        else
        {
            if (!node->left)
                return node->right; // case 1 & 2: no left child
            if (!node->right)
                return node->left; // case 2: no right child
            // Case 3: both children — replace with in-order successor
            Node *succ = minNode(node->right);
            node->val = succ->val;
            node->right = remove(node->right, succ->val);
        }
        return node;
    }

    void insert(int v) { root = insert(root, v); }
    bool search(int v) { return search(root, v); }
    void remove(int v) { root = remove(root, v); }

    void inOrder(Node *node, vector<int> &res)
    {
        if (!node)
            return;
        inOrder(node->left, res);
        res.push_back(node->val);
        inOrder(node->right, res);
    }
    vector<int> getSorted()
    {
        vector<int> res;
        inOrder(root, res);
        return res;
    }
};
/*
  Average TC: O(log n) search/insert/delete; Worst O(n) for skewed tree
  SC: O(n) — n nodes stored
*/

int main()
{
    cout << "===== 4. SIMPLE BST =====\n";
    BST bst;
    for (int v : {5, 3, 7, 1, 4, 6, 8})
        bst.insert(v);
    cout << "Sorted: ";
    for (int v : bst.getSorted())
        cout << v << " ";
    cout << "\n"; // 1 3 4 5 6 7 8
    cout << "Search 4: " << bst.search(4) << ", 9: " << bst.search(9) << "\n";
    bst.remove(3);
    cout << "After remove 3: ";
    for (int v : bst.getSorted())
        cout << v << " ";
    cout << "\n";
    return 0;
}
