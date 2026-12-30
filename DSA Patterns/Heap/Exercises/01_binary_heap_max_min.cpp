/*
=============================================================================
  BINARY HEAP (MAX / MIN) — Complete Binary Tree with Heap Property
=============================================================================
  Category      : Basics
  Function      : Complete binary tree satisfying the heap property.
  Algorithm Type: Data Structure

  INTUITION:
  A Binary Heap is a complete binary tree stored as an array (0-indexed).
  For node at index i:
    Parent      : (i - 1) / 2
    Left child  : 2*i + 1
    Right child : 2*i + 2

  MAX-HEAP: every parent >= its children  → root = maximum element
  MIN-HEAP: every parent <= its children  → root = minimum element

  CORE OPERATIONS:
    push(val)     : Insert at end, then sift UP   → O(log n)
    pop()         : Remove root, put last at top, sift DOWN → O(log n)
    top()         : View root without removing    → O(1)
    siftUp(i)     : Restore heap after insert     → O(log n)
    siftDown(i)   : Restore heap after remove     → O(log n)

  0-BASED INDEXING for the internal array.

  TC: push/pop O(log n), top O(1)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ---- Generic Binary Heap ----
template<typename T, typename Cmp = less<T>>  // less → Max-Heap, greater → Min-Heap
struct BinaryHeap {
    vector<T> data;
    Cmp cmp;

    int size()  const { return data.size(); }
    bool empty() const { return data.empty(); }
    T top()     const { return data[0]; }

    // Parent / children (0-indexed)
    int parent(int i)     { return (i - 1) / 2; }
    int leftChild(int i)  { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }

    void siftUp(int i) {
        while (i > 0) {
            int p = parent(i);
            if (cmp(data[p], data[i])) {  // parent is "worse" than child
                swap(data[p], data[i]);
                i = p;
            } else break;
        }
    }

    void siftDown(int i) {
        int n = data.size();
        while (true) {
            int best = i;
            int l = leftChild(i), r = rightChild(i);
            if (l < n && cmp(data[best], data[l])) best = l;
            if (r < n && cmp(data[best], data[r])) best = r;
            if (best == i) break;
            swap(data[i], data[best]);
            i = best;
        }
    }

    void push(T val) {
        data.push_back(val);
        siftUp(data.size() - 1);
    }

    void pop() {
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) siftDown(0);
    }

    // Build heap from array in O(n) — start sifting from last internal node
    void build(vector<T>& arr) {
        data = arr;
        int n = data.size();
        for (int i = (n - 2) / 2; i >= 0; i--)
            siftDown(i);
    }

    void print() {
        cout << "Heap: ";
        for (T x : data) cout << x << " ";
        cout << "\n";
    }

    // Print tree structure
    void printTree() {
        int n = data.size();
        int level = 0, count = 1;
        cout << "Tree:\n";
        for (int i = 0; i < n; ) {
            cout << "  L" << level << ": ";
            for (int j = 0; j < count && i < n; j++, i++)
                cout << data[i] << " ";
            cout << "\n";
            level++; count *= 2;
        }
    }
};

int main() {
    cout << "===== Max-Heap (0-based) =====\n";
    BinaryHeap<int, less<int>> maxHeap;  // less<int> → parent >= children

    for (int v : {3, 1, 4, 1, 5, 9, 2, 6}) {
        maxHeap.push(v);
        cout << "push(" << v << ") → top=" << maxHeap.top() << "\n";
    }
    maxHeap.printTree();

    cout << "\nExtract-max sequence: ";
    while (!maxHeap.empty()) {
        cout << maxHeap.top() << " ";
        maxHeap.pop();
    }
    cout << "\n";

    cout << "\n===== Min-Heap (0-based) =====\n";
    BinaryHeap<int, greater<int>> minHeap;  // greater<int> → parent <= children

    for (int v : {5, 3, 8, 1, 9, 2, 7, 4}) {
        minHeap.push(v);
        cout << "push(" << v << ") → top=" << minHeap.top() << "\n";
    }
    minHeap.printTree();

    cout << "\nExtract-min sequence: ";
    while (!minHeap.empty()) {
        cout << minHeap.top() << " ";
        minHeap.pop();
    }
    cout << "\n";

    cout << "\n===== Array Layout (0-indexed) =====\n";
    BinaryHeap<int, less<int>> h;
    vector<int> arr = {10, 7, 11, 5, 3, 9, 8};
    h.build(arr);
    h.print();
    cout << "For node i: parent=(i-1)/2, left=2i+1, right=2i+2\n";
    for (int i = 0; i < (int)h.size(); i++) {
        cout << "  data[" << i << "]=" << h.data[i];
        if (i > 0) cout << "  parent=" << h.data[h.parent(i)];
        if (h.leftChild(i) < h.size())  cout << "  L=" << h.data[h.leftChild(i)];
        if (h.rightChild(i) < h.size()) cout << "  R=" << h.data[h.rightChild(i)];
        cout << "\n";
    }

    cout << "\n===== Heap Properties Verification =====\n";
    bool maxOk = true, minOk = true;
    BinaryHeap<int, less<int>>    vh1; for (int x : {5,1,8,3,7,2,9}) vh1.push(x);
    BinaryHeap<int, greater<int>> vh2; for (int x : {5,1,8,3,7,2,9}) vh2.push(x);

    // Verify max-heap: every parent >= children
    for (int i = 1; i < vh1.size(); i++)
        if (vh1.data[vh1.parent(i)] < vh1.data[i]) maxOk = false;
    // Verify min-heap: every parent <= children
    for (int i = 1; i < vh2.size(); i++)
        if (vh2.data[vh2.parent(i)] > vh2.data[i]) minOk = false;

    cout << "Max-heap property valid: " << (maxOk ? "YES ✓" : "NO ✗") << "\n";
    cout << "Min-heap property valid: " << (minOk ? "YES ✓" : "NO ✗") << "\n";

    return 0;
}
