#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 24. SPLAY TREE — Self-Adjusting BST
// ============================================================================
/*
INTUITION:
  A Splay Tree is a self-adjusting BST where every operation (insert/search/delete)
  SPLAYS the accessed node to the ROOT via a sequence of rotations.

  WHY SPLAY TO ROOT?
    - Recently accessed nodes stay near the root → fast re-access (cache behavior).
    - Amortized O(log n) per operation (though worst case is O(n)).
    - Accessing a sequence of skewed elements "balances" the tree over time.

  SPLAY OPERATION: three cases based on parent (p) and grandparent (g) positions:
    ZIG (p is root): single rotation of x.
    ZIG-ZIG (x and p are same side): rotate p first, then x.
    ZIG-ZAG (x and p are opposite sides): rotate x twice.

  The ZIG-ZIG case (rotate parent BEFORE child) is what makes splay trees
  amortized efficient — it restructures the path, not just one node.

  APPLICATIONS: LCT (Link-Cut Trees use splay internally), caches,
  range operations via split/merge, sequence maintenance.

  Think: every time you access a node, "pull" it to the top of the tree.
  Like a self-organizing bookshelf where frequently used books naturally
  migrate to the front, making future access fast.
*/
struct SplayTree {
    struct Node {
        int val, sz;
        Node *ch[2], *par;
        Node(int v) : val(v), sz(1), par(nullptr) { ch[0] = ch[1] = nullptr; }
    };

    Node* root = nullptr;

    void update(Node* x) {
        if (x) x->sz = 1 + (x->ch[0]?x->ch[0]->sz:0) + (x->ch[1]?x->ch[1]->sz:0);
    }

    void setChild(Node* par, int dir, Node* child) {
        if (par) par->ch[dir] = child;
        if (child) child->par = par;
    }

    int direction(Node* x) { return x->par ? (x->par->ch[1] == x) : -1; }

    void rotate(Node* x) {
        Node* p = x->par; Node* g = p->par;
        int d = direction(x), dp = direction(p);
        setChild(p, d, x->ch[!d]);
        setChild(x, !d, p);
        if (g) setChild(g, dp, x); else { x->par = nullptr; root = x; }
        update(p); update(x);
    }

    void splay(Node* x, Node* goal = nullptr) {
        while (x->par != goal) {
            Node* p = x->par; Node* g = p->par;
            if (g != goal) {
                if (direction(x) == direction(p)) rotate(p); // ZIG-ZIG: rotate parent first
                else rotate(x); // ZIG-ZAG: rotate x first
            }
            rotate(x);
        }
        if (!goal) root = x;
    }

    Node* find(int val) {
        Node* cur = root;
        while (cur) {
            if (val == cur->val) { splay(cur); return cur; }
            if (val < cur->val) cur = cur->ch[0]; else cur = cur->ch[1];
        }
        return nullptr;
    }

    void insert(int val) {
        if (!root) { root = new Node(val); return; }
        Node* cur = root; Node* par = nullptr;
        while (cur) { par = cur; cur = (val < cur->val) ? cur->ch[0] : cur->ch[1]; }
        Node* x = new Node(val); x->par = par;
        if (val < par->val) par->ch[0] = x; else par->ch[1] = x;
        splay(x);
    }
};
/*
  All operations: TC: O(log n) AMORTIZED  (O(n) worst case per single op)
  SC: O(n)
*/

int main() {
    cout << "===== 24. SPLAY TREE =====\n";
    SplayTree splay;
    splay.insert(5); splay.insert(3); splay.insert(7); splay.insert(1); splay.insert(4);
    cout << "Root after insert 4: " << splay.root->val << "\n"; // 4 (splayed to root)
    splay.find(7);
    cout << "Root after find 7:   " << splay.root->val << "\n"; // 7
    return 0;
}
