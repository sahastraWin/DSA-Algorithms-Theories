/*
 * Building a Heap - O(n) via Floyd's Algorithm
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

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

void buildHeap(vector<int>& arr) {
    int n = arr.size();
    // Start from last internal node, go to root
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, i, n);
    }
}

int main() {
    vector<int> a = {3, 1, 6, 5, 2, 4};
    buildHeap(a);
    assert(is_heap(a.begin(), a.end()));
    cout << "Building a Heap: all checks passed\n";
    return 0;
}
