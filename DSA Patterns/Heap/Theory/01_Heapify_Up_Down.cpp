/*
 * The Two Fundamental Operations - Heapify
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void heapifyUp(vector<int>& heap, int i) {
    // Max Heap version
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent] < heap[i]) {
            swap(heap[parent], heap[i]);
            i = parent;
        } else {
            break;  // heap property restored
        }
    }
}

void heapifyDown(vector<int>& heap, int i, int n) {
    // Max Heap version
    while (true) {
        int largest = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && heap[left] > heap[largest])
            largest = left;
        if (right < n && heap[right] > heap[largest])
            largest = right;

        if (largest == i) break;  // heap property satisfied

        swap(heap[i], heap[largest]);
        i = largest;
    }
}

int main() {
    vector<int> h = {9, 5, 8, 1, 3, 20};          // 20 was appended at the end
    heapifyUp(h, 5);
    assert(is_heap(h.begin(), h.end()) && h[0] == 20);
    h[0] = 0;                            // broken root
    heapifyDown(h, 0, 6);
    assert(is_heap(h.begin(), h.end()));
    cout << "The Two Fundamental Operations: all checks passed\n";
    return 0;
}
