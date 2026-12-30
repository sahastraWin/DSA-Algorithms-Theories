/*
=============================================================================
  LEFTIST HEAP & SKEW HEAP — Tree-Based Heaps for Fast Merging
=============================================================================
  Category      : Advanced CP
  Function      : Tree-based heaps designed specifically for fast merging.
  Algorithm Type: Mergeable Heap

  ---- LEFTIST HEAP ----
  A binary tree where:
    - Min-heap property: node.key <= children's keys
    - LEFTIST property: rank(left) >= rank(right)
      rank = length of rightmost path to a null node (s-value)

  MERGE: always merge along the RIGHT spine (shorter path due to leftist property).
    merge(h1, h2):
      if h1.key > h2.key: swap(h1, h2)
      h1.right = merge(h1.right, h2)
      if rank(h1.left) < rank(h1.right): swap children
      update h1.rank

  ---- SKEW HEAP ----
  Simplified leftist heap — NO rank tracking.
  Always swap children after every merge (unconditionally).
  Simpler code, same O(log n) amortized complexity.

  BOTH SUPPORT:
    merge(h1, h2) : O(log n)
    insert(x)     : O(log n) [merge with single-node heap]
    extractMin()  : O(log n) [remove root, merge its children]
    getMin()      : O(1)

  PERFECT FOR: priority queue merging, Kruskal-like algorithms,
               problems needing persistent or mergeable priority queues.

  TC: O(log n) all operations (leftist), O(log n) amortized (skew)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== LEFTIST HEAP ==========
struct LeftistNode {
    int key, rank;
    LeftistNode *left, *right;
    LeftistNode(int k) : key(k), rank(1), left(nullptr), right(nullptr) {}
};

int getRank(LeftistNode* n) { return n ? n->rank : 0; }

LeftistNode* mergeLeftist(LeftistNode* h1, LeftistNode* h2) {
    if (!h1) return h2;
    if (!h2) return h1;
    if (h1->key > h2->key) swap(h1, h2);
    h1->right = mergeLeftist(h1->right, h2);
    // Maintain leftist property
    if (getRank(h1->left) < getRank(h1->right))
        swap(h1->left, h1->right);
    h1->rank = 1 + getRank(h1->right);
    return h1;
}

struct LeftistHeap {
    LeftistNode* root;
    LeftistHeap() : root(nullptr) {}

    void     push(int key) { root = mergeLeftist(root, new LeftistNode(key)); }
    int      top()         { return root ? root->key : INT_MAX; }
    bool     empty()       { return !root; }
    void     merge(LeftistHeap& other) { root = mergeLeftist(root, other.root); other.root = nullptr; }
    int extractMin() {
        if (!root) return INT_MAX;
        int val = root->key;
        LeftistNode* old = root;
        root = mergeLeftist(root->left, root->right);
        delete old;
        return val;
    }
    void print(LeftistNode* n, string pre = "") {
        if (!n) return;
        cout << pre << n->key << " (rank=" << n->rank << ")\n";
        print(n->left,  pre + "  L:");
        print(n->right, pre + "  R:");
    }
    void print() { print(root); }
};

// ========== SKEW HEAP ==========
struct SkewNode {
    int key;
    SkewNode *left, *right;
    SkewNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

SkewNode* mergeSkew(SkewNode* h1, SkewNode* h2) {
    if (!h1) return h2;
    if (!h2) return h1;
    if (h1->key > h2->key) swap(h1, h2);
    // Merge h1.right with h2, then ALWAYS swap children
    h1->right = mergeSkew(h1->right, h2);
    swap(h1->left, h1->right); // unconditional swap = the "skew" trick
    return h1;
}

struct SkewHeap {
    SkewNode* root;
    SkewHeap() : root(nullptr) {}

    void push(int key)     { root = mergeSkew(root, new SkewNode(key)); }
    int  top()             { return root ? root->key : INT_MAX; }
    bool empty()           { return !root; }
    void merge(SkewHeap& o){ root = mergeSkew(root, o.root); o.root = nullptr; }
    int  extractMin() {
        if (!root) return INT_MAX;
        int val = root->key;
        SkewNode* old = root;
        root = mergeSkew(root->left, root->right);
        delete old;
        return val;
    }
};

int main() {
    cout << "===== Leftist Heap =====\n";
    LeftistHeap lh;
    for (int v : {3, 1, 4, 5, 9, 2, 6}) lh.push(v);
    cout << "Inserted: 3 1 4 5 9 2 6\n";
    cout << "Min = " << lh.top() << " (expect 1)\n";
    cout << "Tree structure:\n";
    lh.print();

    cout << "\nExtract-min sequence: ";
    while (!lh.empty()) cout << lh.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Leftist Heap: Merge Two Heaps =====\n";
    LeftistHeap lh1, lh2;
    for (int v : {5,3,7}) lh1.push(v);
    for (int v : {2,8,1}) lh2.push(v);
    cout << "H1 min=" << lh1.top() << ", H2 min=" << lh2.top() << "\n";
    lh1.merge(lh2);
    cout << "Merged min=" << lh1.top() << " (expect 1)\n";
    cout << "Extract: ";
    while (!lh1.empty()) cout << lh1.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Skew Heap =====\n";
    SkewHeap sh;
    for (int v : {3, 1, 4, 1, 5, 9, 2, 6}) sh.push(v);
    cout << "Inserted: 3 1 4 1 5 9 2 6\n";
    cout << "Min = " << sh.top() << " (expect 1)\n";
    cout << "Extract: ";
    while (!sh.empty()) cout << sh.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Skew Heap: Merge =====\n";
    SkewHeap sh1, sh2;
    for (int v : {4,2,6}) sh1.push(v);
    for (int v : {1,7,3}) sh2.push(v);
    cout << "SH1 min=" << sh1.top() << ", SH2 min=" << sh2.top() << "\n";
    sh1.merge(sh2);
    cout << "Merged min=" << sh1.top() << " (expect 1)\n";
    cout << "Extract: ";
    while (!sh1.empty()) cout << sh1.extractMin() << " ";
    cout << "\n";

    cout << "\n===== Leftist vs Skew: Correctness =====\n";
    LeftistHeap lTest; SkewHeap sTest;
    vector<int> vals = {7,3,9,1,5,2,8,4,6};
    for (int v : vals) { lTest.push(v); sTest.push(v); }
    cout << "Both extract same order: ";
    bool ok = true;
    while (!lTest.empty() && !sTest.empty()) {
        int lv = lTest.extractMin(), sv = sTest.extractMin();
        if (lv != sv) { ok = false; break; }
        cout << lv << " ";
    }
    cout << (ok ? "\nYES ✓" : "\nNO ✗") << "\n";

    return 0;
}
