#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 15. LINK-CUT TREE — Dynamic Tree
// ============================================================================
/*
INTUITION:
  Link-Cut Trees (LCT) maintain a FOREST of trees under dynamic operations:
    LINK(u, v): add an edge (make u a child of v).
    CUT(u, v):  remove an edge.
    PATH QUERY:  query/update on the path between any two nodes.
    FIND ROOT:   find the root of the tree containing u.

  UNDERLYING DATA STRUCTURE: Each node uses a SPLAY TREE (self-adjusting BST)
  with an "access" operation that moves a node to the root of its splay tree.

  PREFERRED PATH DECOMPOSITION:
    The tree is decomposed into "preferred paths" (like HLD but dynamic).
    Each preferred path is stored in a splay tree keyed by DEPTH.

  ACCESS(v): makes v the root of its splay tree with a path from root to v.
    While v is not the root: splay v, disconnect its right child (the
    "preferred child" that will change), connect to its parent, splay v again.

  OPERATIONS:
    find_root(v) = access(v), go left as far as possible, splay.
    link(u, v) = make_root(u), access(v), set u's parent = v.
    cut(u, v) = access(u,v path), remove connection.

  Think: LCT is HLD but for a dynamically changing tree. Instead of fixed
  heavy paths, preferred paths are virtual and shift as the tree is modified.
  Splay trees maintain each path and support amortized O(log n) operations.
*/
struct LCT {
    struct Node {
        int ch[2], parent;  // 0=left, 1=right, parent
        ll val, sum;        // value and subtree sum
        bool flip;          // lazy flip flag for path reversal

        Node() : parent(0), val(0), sum(0), flip(false) { ch[0] = ch[1] = 0; }
    };

    int n;
    vector<Node> t;
    LCT(int n) : n(n), t(n + 1) {}

    void setVal(int x, ll v) { t[x].val = t[x].sum = v; }

    bool isRoot(int x) {
        int p = t[x].parent;
        return !p || (t[p].ch[0] != x && t[p].ch[1] != x);
    }

    void pushUp(int x) {
        t[x].sum = t[t[x].ch[0]].sum + t[x].val + t[t[x].ch[1]].sum;
    }

    void pushFlip(int x) {
        if (!x) return;
        swap(t[x].ch[0], t[x].ch[1]);
        t[x].flip ^= 1;
    }

    void pushDown(int x) {
        if (t[x].flip) {
            pushFlip(t[x].ch[0]);
            pushFlip(t[x].ch[1]);
            t[x].flip = false;
        }
    }

    void rotate(int x) {
        int p = t[x].parent, g = t[p].parent;
        int k = (t[p].ch[1] == x);
        if (!isRoot(p)) t[g].ch[t[g].ch[1] == p] = x;
        t[x].parent = g;
        t[p].ch[k]  = t[x].ch[k^1]; if (t[x].ch[k^1]) t[t[x].ch[k^1]].parent = p;
        t[x].ch[k^1] = p; t[p].parent = x;
        pushUp(p); pushUp(x);
    }

    void push(int x) {
        if (!isRoot(x)) push(t[x].parent);
        pushDown(x);
    }

    void splay(int x) {
        push(x);
        while (!isRoot(x)) {
            int p = t[x].parent;
            if (!isRoot(p)) {
                rotate((t[t[p].parent].ch[0]==p) == (t[p].ch[0]==x) ? p : x);
            }
            rotate(x);
        }
        pushUp(x);
    }

    void access(int x) {
        int last = 0;
        for (int y = x; y; y = t[y].parent) {
            splay(y);
            t[y].ch[1] = last;
            pushUp(y);
            last = y;
        }
        splay(x);
    }

    void makeRoot(int x) { access(x); pushFlip(x); }

    void link(int x, int y) { makeRoot(x); access(y); t[x].parent = y; }

    void cut(int x, int y) {
        makeRoot(x); access(y);
        t[y].ch[0] = 0; t[x].parent = 0; pushUp(y);
    }

    ll pathQuery(int x, int y) { makeRoot(x); access(y); return t[y].sum; }

    bool connected(int x, int y) {
        makeRoot(x); access(x);
        int root = x;
        while (t[root].ch[0]) root = t[root].ch[0];
        makeRoot(y); access(y);
        int rootY = y;
        while (t[rootY].ch[0]) rootY = t[rootY].ch[0];
        return root == rootY;
    }
};
/*
  All operations: TC: O(log n) amortized — splay tree guarantees
  SC: O(n)
*/

int main() {
    cout << "===== 15. LINK-CUT TREE =====\n";
    LCT lct(5);
    for(int i=1;i<=5;i++) lct.setVal(i, i);
    lct.link(1,2); lct.link(2,3); lct.link(3,4); lct.link(4,5);
    cout << "Path sum 1->5: " << lct.pathQuery(1,5) << "\n"; // 1+2+3+4+5=15
    lct.cut(3,4);
    cout << "Connected 1,5 after cut(3,4): " << lct.connected(1,5) << "\n"; // 0
    return 0;
}
