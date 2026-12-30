/*
=============================================================================
  FIBONACCI HEAP — O(1) Decrease-Key, O(log n) Extract-Min
=============================================================================
  Category      : Advanced CP
  Function      : Optimized heap for Dijkstra's with O(1) decrease-key.
  Algorithm Type: Mergeable Heap

  INTUITION:
  Fibonacci Heap achieves AMORTIZED O(1) for insert, merge, decrease-key
  and AMORTIZED O(log n) for extract-min.

  KEY IDEAS:
    - Maintain a CIRCULAR doubly-linked list of roots ("root list").
    - Lazy merging: combine trees only on extract-min (like binomial heap).
    - MARK NODES: when a non-root node loses a child, mark it.
      If it loses a second child → CUT it from its parent and add to root list
      (CASCADING CUT). This controls tree rank growth.

  WHY DECREASE-KEY IS O(1)?
    Simply cut the node and add it to root list. Only amortized consolidation
    cost is paid on extract-min.

  AMORTIZED COMPLEXITY (using potential = trees + 2*marks):
    insert         : O(1)
    merge          : O(1)
    getMin         : O(1)
    decreaseKey    : O(1) amortized
    extractMin     : O(log n) amortized
    delete         : O(log n) amortized

  PRACTICAL NOTE:
    Fibonacci heaps have large constants and are rarely faster in practice
    than simple binary heaps. They ARE theoretically optimal for Dijkstra
    on dense graphs: O(E + V log V) vs O((E+V) log V).

  TC: O(1) amortized for insert/decrease-key, O(log n) amortized for extract-min
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct FibNode {
    int   key, degree;
    bool  marked;
    FibNode *parent, *child;
    FibNode *left, *right; // circular doubly-linked list
    void* tag; // for external tracking (e.g. node ID in Dijkstra)

    FibNode(int k, void* t = nullptr)
        : key(k), degree(0), marked(false),
          parent(nullptr), child(nullptr), tag(t) {
        left = right = this; // self-loop
    }
};

struct FibHeap {
    FibNode* minNode;
    int      sz;

    FibHeap() : minNode(nullptr), sz(0) {}

    // Insert into root list circular DLL
    void addToRootList(FibNode* node) {
        if (!minNode) { minNode = node; node->left = node->right = node; }
        else {
            node->right = minNode;
            node->left  = minNode->left;
            minNode->left->right = node;
            minNode->left        = node;
            if (node->key < minNode->key) minNode = node;
        }
    }

    FibNode* insert(int key, void* tag = nullptr) {
        FibNode* node = new FibNode(key, tag);
        node->left = node->right = node;
        addToRootList(node);
        sz++;
        return node; // return pointer for decreaseKey later
    }

    int getMin() { return minNode ? minNode->key : INT_MAX; }

    // Merge two heaps into this heap (other becomes empty)
    void merge(FibHeap& other) {
        if (!other.minNode) return;
        if (!minNode) { minNode = other.minNode; }
        else {
            // Concatenate root lists
            FibNode* thisLast  = minNode->left;
            FibNode* otherLast = other.minNode->left;
            thisLast->right         = other.minNode;
            other.minNode->left     = thisLast;
            otherLast->right        = minNode;
            minNode->left           = otherLast;
            if (other.minNode->key < minNode->key) minNode = other.minNode;
        }
        sz += other.sz;
        other.minNode = nullptr; other.sz = 0;
    }

    // Link: make y a child of x (x.key <= y.key)
    void link(FibNode* y, FibNode* x) {
        // Remove y from root list
        y->left->right = y->right;
        y->right->left = y->left;
        // Add y as child of x
        y->parent = x;
        if (!x->child) { x->child = y; y->left = y->right = y; }
        else {
            y->right = x->child;
            y->left  = x->child->left;
            x->child->left->right = y;
            x->child->left        = y;
        }
        x->degree++;
        y->marked = false;
    }

    // Consolidate: ensure at most one tree of each degree in root list
    void consolidate() {
        int maxDeg = (int)(log2(sz) + 2);
        vector<FibNode*> A(maxDeg + 1, nullptr);

        // Collect all root nodes
        vector<FibNode*> roots;
        FibNode* cur = minNode;
        do { roots.push_back(cur); cur = cur->right; } while (cur != minNode);

        for (FibNode* w : roots) {
            FibNode* x = w;
            int d = x->degree;
            while (d < (int)A.size() && A[d]) {
                FibNode* y = A[d];
                if (x->key > y->key) swap(x, y);
                link(y, x);
                A[d] = nullptr; d++;
            }
            if (d >= (int)A.size()) A.resize(d + 1, nullptr);
            A[d] = x;
        }

        minNode = nullptr;
        for (FibNode* node : A) {
            if (!node) continue;
            node->left = node->right = node;
            if (!minNode) { minNode = node; }
            else {
                // Add to root list
                node->right = minNode;
                node->left  = minNode->left;
                minNode->left->right = node;
                minNode->left        = node;
                if (node->key < minNode->key) minNode = node;
            }
        }
    }

    int extractMin() {
        if (!minNode) return INT_MAX;
        // Add minNode's children to root list
        if (minNode->child) {
            vector<FibNode*> children;
            FibNode* c = minNode->child;
            do { children.push_back(c); c = c->right; } while (c != minNode->child);
            for (FibNode* ch : children) {
                ch->parent = nullptr;
                addToRootList(ch);
            }
        }
        // Remove minNode from root list
        minNode->left->right = minNode->right;
        minNode->right->left = minNode->left;
        int result = minNode->key;
        FibNode* toDelete = minNode;
        if (minNode == minNode->right) minNode = nullptr;
        else { minNode = minNode->right; consolidate(); }
        delete toDelete;
        sz--;
        return result;
    }

    // Cut node from its parent, add to root list
    void cut(FibNode* x, FibNode* y) {
        // Remove x from y's children
        if (x->right == x) y->child = nullptr;
        else {
            if (y->child == x) y->child = x->right;
            x->left->right = x->right;
            x->right->left = x->left;
        }
        y->degree--;
        x->left = x->right = x;
        x->parent = nullptr; x->marked = false;
        addToRootList(x);
    }

    void cascadingCut(FibNode* y) {
        FibNode* z = y->parent;
        if (z) {
            if (!y->marked) y->marked = true;
            else { cut(y, z); cascadingCut(z); }
        }
    }

    // Decrease key of node to newKey
    void decreaseKey(FibNode* x, int newKey) {
        x->key = newKey;
        FibNode* y = x->parent;
        if (y && x->key < y->key) { cut(x, y); cascadingCut(y); }
        if (x->key < minNode->key) minNode = x;
    }

    void printRoots() {
        if (!minNode) { cout << "empty\n"; return; }
        cout << "Roots: ";
        FibNode* cur = minNode;
        do { cout << cur->key << "(d=" << cur->degree << ") "; cur = cur->right; }
        while (cur != minNode);
        cout << "\n";
    }
};

int main() {
    cout << "===== Fibonacci Heap =====\n";
    FibHeap fh;
    cout << "Inserting: 3 1 4 1 5 9 2 6\n";
    vector<FibNode*> nodes;
    for (int v : {3, 1, 4, 1, 5, 9, 2, 6}) {
        nodes.push_back(fh.insert(v));
        cout << "  insert(" << v << ") → min=" << fh.getMin() << "\n";
    }

    cout << "\n===== Extract-Min Sequence =====\n";
    FibHeap fh2;
    for (int v : {5,3,8,1,9,2,7,4}) fh2.insert(v);
    cout << "Extract: ";
    while (fh2.sz > 0) cout << fh2.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Decrease-Key (O(1) amortized) =====\n";
    FibHeap fh3;
    FibNode* n5 = fh3.insert(5);
    FibNode* n9 = fh3.insert(9);
    FibNode* n3 = fh3.insert(3);
    FibNode* n7 = fh3.insert(7);
    cout << "Inserted 5,9,3,7 → min=" << fh3.getMin() << "\n";
    // Extract once to trigger consolidate
    fh3.extractMin(); // removes 3
    cout << "After extractMin(3): min=" << fh3.getMin() << "\n";
    fh3.decreaseKey(n9, 1); // decrease 9 → 1
    cout << "After decreaseKey(9→1): min=" << fh3.getMin() << " (expect 1)\n";
    cout << "Extract all: ";
    while (fh3.sz > 0) cout << fh3.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Merge Two Heaps O(1) =====\n";
    FibHeap fa, fb;
    for (int v : {5,3,7}) fa.insert(v);
    for (int v : {2,8,1}) fb.insert(v);
    cout << "H1 min=" << fa.getMin() << " H2 min=" << fb.getMin() << "\n";
    fa.merge(fb);
    cout << "Merged min=" << fa.getMin() << " (expect 1)\n";

    return 0;
}
