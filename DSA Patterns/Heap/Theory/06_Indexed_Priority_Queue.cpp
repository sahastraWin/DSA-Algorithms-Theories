/*
 * Indexed Priority Queue - Decrease Key Support
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct IndexedMinHeap {
    int n;
    vector<int> heap;   // heap[i] = element index
    vector<int> pos;    // pos[i] = position of element i in heap
    vector<int> val;    // val[i] = value of element i

    IndexedMinHeap(int n) : n(n), heap(n), pos(n), val(n) {
        iota(heap.begin(), heap.end(), 0);
        iota(pos.begin(), pos.end(), 0);
        fill(val.begin(), val.end(), INT_MAX);
    }

    void swap_nodes(int i, int j) {
        swap(heap[i], heap[j]);
        pos[heap[i]] = i;
        pos[heap[j]] = j;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (val[heap[parent]] > val[heap[i]]) {
                swap_nodes(parent, i);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int left  = 2 * i + 1;
            int right = 2 * i + 2;
            if (left  < n && val[heap[left]]  < val[heap[smallest]]) smallest = left;
            if (right < n && val[heap[right]] < val[heap[smallest]]) smallest = right;
            if (smallest == i) break;
            swap_nodes(i, smallest);
            i = smallest;
        }
    }

    // Update value of element idx — O(log n)
    void decreaseKey(int idx, int newVal) {
        val[idx] = newVal;
        heapifyUp(pos[idx]);   // it might need to go up
        heapifyDown(pos[idx]); // or down (for general update)
    }

    int extractMin() {
        int minIdx = heap[0];
        swap_nodes(0, --n);
        heapifyDown(0);
        return minIdx;
    }

    bool empty() { return n == 0; }
};

int main() {
    IndexedMinHeap h(4);
    for (int i = 0; i < 4; i++) { h.heap[i] = i; h.pos[i] = i; h.val[i] = INT_MAX; }
    h.decreaseKey(2, 5); h.decreaseKey(1, 8); h.decreaseKey(1, 3);
    assert(h.extractMin() == 1);
    assert(h.extractMin() == 2);
    cout << "Indexed Priority Queue: all checks passed\n";
    return 0;
}
