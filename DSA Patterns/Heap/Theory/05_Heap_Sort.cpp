/*
 * Heap Sort - O(n log n) In-Place Sorting
 * Theory code from the "Heaps" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void heapifyDown(vector<int>& arr, int i, int n);   // defined below

void heapSort(vector<int>& arr) {
    int n = arr.size();

    // Phase 1: Build max heap in-place — O(n)
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, i, n);
    }

    // Phase 2: Extract elements one by one — O(n log n)
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);  // move current max to end
        heapifyDown(arr, 0, i);  // re-heapify the reduced heap
    }
}

void heapifyDown(vector<int>& arr, int i, int n) {
    while (true) {
        int largest = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;
        if (left  < n && arr[left]  > arr[largest]) largest = left;
        if (right < n && arr[right] > arr[largest]) largest = right;
        if (largest == i) break;
        swap(arr[i], arr[largest]);
        i = largest;
    }
}

int main() {
    vector<int> a = {5, 1, 4, 2, 3};
    heapSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Heap Sort: all checks passed\n";
    return 0;
}
