/*
=============================================================================
  BINOMIAL HEAP — Collection of Binomial Trees with O(log n) Merge
=============================================================================
  Category      : Advanced CP
  Function      : A forest of binomial trees supporting O(log n) merge.
  Algorithm Type: Mergeable Heap

  INTUITION:
  A Binomial Tree B_k has exactly 2^k nodes and is defined recursively:
    B_0 = single node
    B_k = two B_{k-1} trees, where one becomes leftmost child of the other's root

  A Binomial Heap is a forest of binomial trees where:
    - Each tree has a distinct order (like binary digits)
    - Each tree satisfies the min-heap property
    - n nodes → trees correspond to set bits of n in binary

  WHY MERGE IN O(log n)?
    Like binary addition: merge trees of same order, carry to next order.
    At most 2*log(n) trees total.

  KEY OPERATIONS:
    insert(x)    : merge single-node heap  → O(log n)
    getMin()     : scan roots of all trees → O(log n)
    extractMin() : remove min root, merge its children back → O(log n)
    merge(h1,h2) : combine two heaps      → O(log n)
    decreaseKey  : not shown (O(log n))

  TC: merge/insert/extractMin O(log n), getMin O(log n) [O(1) with pointer]
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct BinomialNode {
    int  key;
    int  degree;
    BinomialNode *parent, *child, *sibling;
    BinomialNode(int k) : key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}
};

struct BinomialHeap {
    BinomialNode* head; // pointer to first root in root list
    int sz;

    BinomialHeap() : head(nullptr), sz(0) {}

    // Link two trees of same degree (min-heap: smaller becomes root)
    BinomialNode* link(BinomialNode* y, BinomialNode* z) {
        // y becomes child of z if z.key <= y.key
        if (y->key < z->key) swap(y, z);
        y->parent  = z;
        y->sibling = z->child;
        z->child   = y;
        z->degree++;
        return z;
    }

    // Merge root lists of two heaps (sorted by degree, ascending)
    BinomialNode* mergeRootLists(BinomialNode* h1, BinomialNode* h2) {
        if (!h1) return h2;
        if (!h2) return h1;
        BinomialNode* head_new = nullptr;
        BinomialNode** pos = &head_new;
        while (h1 && h2) {
            if (h1->degree <= h2->degree) { *pos = h1; h1 = h1->sibling; }
            else                          { *pos = h2; h2 = h2->sibling; }
            pos = &(*pos)->sibling;
        }
        *pos = h1 ? h1 : h2;
        return head_new;
    }

    // Union: merge two binomial heaps
    void unite(BinomialHeap& other) {
        head = mergeRootLists(head, other.head);
        other.head = nullptr;
        if (!head) return;

        BinomialNode *prev = nullptr, *curr = head, *next = curr->sibling;
        while (next) {
            if (curr->degree != next->degree ||
                (next->sibling && next->sibling->degree == curr->degree)) {
                prev = curr; curr = next;
            } else {
                // Link trees of same degree
                if (curr->key <= next->key) {
                    curr->sibling = next->sibling;
                    curr = link(next, curr);
                } else {
                    if (!prev) head = next;
                    else       prev->sibling = next;
                    curr = link(curr, next);
                }
            }
            next = curr->sibling;
        }
        sz += other.sz;
        other.sz = 0;
    }

    void insert(int key) {
        BinomialNode* node = new BinomialNode(key);
        BinomialHeap tmp;
        tmp.head = node;
        tmp.sz   = 1;
        unite(tmp);             // unite() already adds tmp.sz
    }

    int getMin() {
        BinomialNode* minNode = nullptr;
        for (BinomialNode* x = head; x; x = x->sibling)
            if (!minNode || x->key < minNode->key)
                minNode = x;
        return minNode ? minNode->key : INT_MAX;
    }

    int extractMin() {
        if (!head) return INT_MAX;
        // Find min root
        BinomialNode *minPrev = nullptr, *minNode = head, *prev = nullptr, *x = head;
        while (x) {
            if (x->key < minNode->key) { minPrev = prev; minNode = x; }
            prev = x; x = x->sibling;
        }
        // Remove minNode from root list
        if (!minPrev) head = minNode->sibling;
        else          minPrev->sibling = minNode->sibling;

        // Reverse children of minNode (they form a valid binomial heap)
        BinomialNode* childHead = nullptr;
        BinomialNode* child = minNode->child;
        while (child) {
            BinomialNode* next = child->sibling;
            child->sibling = childHead;
            child->parent  = nullptr;
            childHead      = child;
            child          = next;
        }
        BinomialHeap childHeap;
        childHeap.head = childHead;
        childHeap.sz   = 0;       // the children are already counted in this heap
        unite(childHeap);

        int result = minNode->key;
        delete minNode;
        sz--;
        return result;
    }

    // Print root list
    void printRoots() {
        cout << "Root list: ";
        for (BinomialNode* x = head; x; x = x->sibling)
            cout << "B" << x->degree << "(key=" << x->key << ") ";
        cout << "\n";
    }

    ~BinomialHeap() {
        // Simple cleanup (BFS/DFS on tree structure)
        function<void(BinomialNode*)> del = [&](BinomialNode* n) {
            if (!n) return;
            del(n->child); del(n->sibling);
            delete n;
        };
        del(head);
    }
};

int main() {
    cout << "===== Binomial Heap =====\n";
    BinomialHeap bh;

    cout << "Inserting: 3 1 4 1 5 9 2 6\n";
    for (int v : {3, 1, 4, 1, 5, 9, 2, 6}) {
        bh.insert(v);
        cout << "  insert(" << v << ") → min=" << bh.getMin()
             << " size=" << bh.sz << "\n";
    }
    bh.printRoots();

    cout << "\nExtract-min sequence:\n";
    while (bh.sz > 0) {
        cout << "  extractMin=" << bh.extractMin() << " (remaining size=" << bh.sz << ")\n";
    }

    cout << "\n===== Merging Two Binomial Heaps =====\n";
    BinomialHeap h1, h2;
    for (int v : {5, 3, 7}) h1.insert(v);
    for (int v : {2, 8, 1}) h2.insert(v);
    cout << "H1 min=" << h1.getMin() << " (size=" << h1.sz << ")\n";
    cout << "H2 min=" << h2.getMin() << " (size=" << h2.sz << ")\n";
    h1.unite(h2);
    cout << "After merge: min=" << h1.getMin() << " (expect 1)\n";
    cout << "Extract all: ";
    while (h1.sz > 0) cout << h1.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Binomial Tree Structure =====\n";
    cout << "B_0: single node\n";
    cout << "B_1: root with 1 child (B_0)\n";
    cout << "B_2: root with 2 children (B_1, B_0) — 4 nodes total\n";
    cout << "B_k: 2^k nodes, k+1 levels\n";
    cout << "n=6 (binary 110) → trees: B_2 (4 nodes) + B_1 (2 nodes)\n";
    BinomialHeap demo;
    for (int v : {5, 3, 7, 1, 9, 4}) demo.insert(v);
    demo.printRoots();

    return 0;
}
