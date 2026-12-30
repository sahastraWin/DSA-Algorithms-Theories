/*
 * Core Heap Operations - Full Implementation
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct MaxHeap {
    vector<int> heap;
    int n;

    MaxHeap() : n(0) {}

    // Insert a new element — O(log n)
    void push(int val) {
        heap.push_back(val);
        n++;
        heapifyUp(n - 1);
    }

    // Remove and return maximum — O(log n)
    int pop() {
        if (n == 0) throw runtime_error("Heap is empty");
        int maxVal = heap[0];
        heap[0] = heap[n - 1];
        heap.pop_back();
        n--;
        if (n > 0) heapifyDown(0);
        return maxVal;
    }

    // Peek at maximum — O(1)
    int top() {
        if (n == 0) throw runtime_error("Heap is empty");
        return heap[0];
    }

    bool empty() { return n == 0; }
    int size()   { return n; }

private:
    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[parent] < heap[i]) {
                swap(heap[parent], heap[i]);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int largest = i;
            int left  = 2 * i + 1;
            int right = 2 * i + 2;
            if (left  < n && heap[left]  > heap[largest]) largest = left;
            if (right < n && heap[right] > heap[largest]) largest = right;
            if (largest == i) break;
            swap(heap[i], heap[largest]);
            i = largest;
        }
    }
};

int main() {
    MaxHeap h;
    for (int x : {3, 9, 2, 7}) h.push(x);
    assert(h.top() == 9 && h.size() == 4);
    assert(h.pop() == 9 && h.pop() == 7 && h.top() == 3);
    cout << "Core Heap Operations: all checks passed\n";
    return 0;
}
