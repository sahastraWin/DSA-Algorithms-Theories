/*
=============================================================================
  LINK-CUT TREE (Splay-Tree-Based Dynamic Tree) — Core Implementation
=============================================================================
  INTUITION:
  A Link-Cut Tree (LCT) represents a FOREST of trees and supports
  dynamic operations:
    - link(u, v): add edge between u and v (make u child of v).
    - cut(u, v):  remove edge between u and v.
    - connected(u, v): are u and v in the same tree?
    - path queries: sum/min/max on path from u to v.

  Each tree in the forest is decomposed into "preferred paths" (heavy paths).
  Each preferred path is stored as a Splay Tree (self-adjusting BST by depth).

  SPLAY: When you access a node, rotate it up to the root of its splay tree.
  This gives amortized O(log n) per operation.

  The key insight: "access(v)" makes the path from v to the root of its
  represented tree a single splay tree, connecting all "auxiliary trees".

  LCT link/cut/path query: TC: O(log n) amortized
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

struct SplayNode {
    int ch[2];   // children: ch[0]=left, ch[1]=right
    int parent;
    int val;     // value at this node
    int sum;     // sum of values in subtree
    bool rev;    // lazy reversal flag

    SplayNode() : parent(0), val(0), sum(0), rev(false) { ch[0] = ch[1] = 0; }
};

SplayNode t[MAXN];
int n; // number of nodes

void pushUp(int x) {
    t[x].sum = t[t[x].ch[0]].sum + t[x].val + t[t[x].ch[1]].sum;
}

void pushDown(int x) {
    if (t[x].rev) {
        swap(t[x].ch[0], t[x].ch[1]);
        if (t[x].ch[0]) t[t[x].ch[0]].rev ^= 1;
        if (t[x].ch[1]) t[t[x].ch[1]].rev ^= 1;
        t[x].rev = false;
    }
}

// Check if x is root of its splay tree (not a child of parent)
bool isRoot(int x) {
    int p = t[x].parent;
    return t[p].ch[0] != x && t[p].ch[1] != x;
}

void rotate(int x) {
    int y = t[x].parent, z = t[y].parent;
    int k = (t[y].ch[1] == x);
    if (!isRoot(y)) t[z].ch[t[z].ch[1] == y] = x;
    t[x].parent = z;
    t[y].ch[k] = t[x].ch[k ^ 1];
    if (t[x].ch[k ^ 1]) t[t[x].ch[k ^ 1]].parent = y;
    t[x].ch[k ^ 1] = y;
    t[y].parent = x;
    pushUp(y); pushUp(x);
}

// Push lazy flags top-down from root to x
void pushAll(int x) {
    if (!isRoot(x)) pushAll(t[x].parent);
    pushDown(x);
}

void splay(int x) {
    pushAll(x);
    while (!isRoot(x)) {
        int y = t[x].parent;
        if (!isRoot(y)) {
            int z = t[y].parent;
            if ((t[z].ch[0] == y) == (t[y].ch[0] == x)) rotate(y); // zig-zig
            else rotate(x); // zig-zag
        }
        rotate(x);
    }
    pushUp(x);
}

// Access: make path from x to tree-root a single splay tree
int access(int x) {
    int last = 0;
    for (int y = x; y; y = t[y].parent) {
        splay(y);
        t[y].ch[1] = last;
        pushUp(y);
        last = y;
    }
    splay(x);
    return last;
}

// Make x the root of its represented tree
void makeRoot(int x) {
    access(x);
    t[x].rev ^= 1;
    pushDown(x);
}

// Find root of tree containing x
int findRoot(int x) {
    access(x);
    while (t[x].ch[0]) { pushDown(x); x = t[x].ch[0]; }
    splay(x);
    return x;
}

// Link edge (x, y): x becomes child of y
void link(int x, int y) {
    makeRoot(x);
    if (findRoot(y) != x) { // only if not already connected
        t[x].parent = y;
    }
}

// Cut edge (x, y)
void cut(int x, int y) {
    makeRoot(x);
    access(y);
    // Now x and y are adjacent in the splay tree
    if (t[y].ch[0] == x && !t[x].ch[1]) {
        t[y].ch[0] = 0;
        t[x].parent = 0;
        pushUp(y);
    }
}

// Check if x and y are connected
bool connected(int x, int y) {
    return findRoot(x) == findRoot(y);
}

// Query sum on path from x to y
int queryPath(int x, int y) {
    makeRoot(x);
    access(y);
    return t[y].sum;
}

void init(int numNodes) {
    n = numNodes;
    for (int i = 1; i <= n; i++) {
        t[i].val = t[i].sum = i; // assign value = node index
        t[i].ch[0] = t[i].ch[1] = t[i].parent = 0;
        t[i].rev = false;
    }
}

int main() {
    cout << "===== Link-Cut Tree Demo =====\n";
    /*
      Build this tree:
           1
          / \
         2   3
        / \
       4   5
    */
    init(5);

    cout << "Initial forest: each node is its own tree\n";
    cout << "connected(1,2): " << (connected(1,2) ? "Yes" : "No") << "\n"; // No

    link(2, 1); link(3, 1); link(4, 2); link(5, 2);
    cout << "\nAfter linking: 1-2, 1-3, 2-4, 2-5\n";
    cout << "connected(1,4): " << (connected(1,4) ? "Yes" : "No") << "\n"; // Yes
    cout << "connected(3,5): " << (connected(3,5) ? "Yes" : "No") << "\n"; // Yes
    cout << "connected(1,6): " << (connected(1,6) ? "Yes" : "No") << "\n"; // No (6 not linked)

    cout << "\nPath sum queries (node values = node indices):\n";
    cout << "Path sum 1→4: " << queryPath(1, 4) << "\n"; // 1+2+4 = 7
    cout << "Path sum 3→5: " << queryPath(3, 5) << "\n"; // 3+1+2+5 = 11
    cout << "Path sum 4→5: " << queryPath(4, 5) << "\n"; // 4+2+5 = 11

    cut(2, 1);
    cout << "\nAfter cutting edge 1-2:\n";
    cout << "connected(1,2): " << (connected(1,2) ? "Yes" : "No") << "\n"; // No
    cout << "connected(1,3): " << (connected(1,3) ? "Yes" : "No") << "\n"; // Yes
    cout << "connected(2,4): " << (connected(2,4) ? "Yes" : "No") << "\n"; // Yes

    return 0;
}
