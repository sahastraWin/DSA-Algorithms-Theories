/*
=============================================================================
  HEAPIFY — Build a Heap from an Array in O(n)
=============================================================================
  Category      : Basics
  Function      : Build a heap from an unsorted array in linear O(n) time.
  Algorithm Type: Algorithm

  INTUITION:
  Naively inserting n elements one-by-one costs O(n log n).
  HEAPIFY does it in O(n) by starting from the LAST INTERNAL NODE
  (index = (n-2)/2 in 0-based) and calling siftDown toward the root.

  WHY O(n)?
  - Nodes at height h take O(h) to sift down.
  - At height h there are at most n / 2^(h+1) nodes.
  - Total work = sum over h: n/2^(h+1) * h = O(n)  (geometric series)

  Contrast with top-down insertion: O(n log n) because inserts go up.

  KEY INSIGHT: Leaves are already valid heaps (single element).
  We only need to sift down internal nodes — bottom to top.
  Last internal node = (n - 2) / 2  (0-indexed).

  TC: O(n)
  SC: O(1) — in-place
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void siftDown(vector<int>& arr, int i, int n) {
    while (true) {
        int best = i;
        int l = 2*i + 1, r = 2*i + 2;
        if (l < n && arr[l] > arr[best]) best = l;
        if (r < n && arr[r] > arr[best]) best = r;
        if (best == i) break;
        swap(arr[i], arr[best]);
        i = best;
    }
}

// Build max-heap in-place in O(n)
void heapify(vector<int>& arr) {
    int n = arr.size();
    // Start from last internal node = (n-2)/2, go to root
    for (int i = (n - 2) / 2; i >= 0; i--)
        siftDown(arr, i, n);
}

// Min-heap version
void siftDownMin(vector<int>& arr, int i, int n) {
    while (true) {
        int best = i;
        int l = 2*i + 1, r = 2*i + 2;
        if (l < n && arr[l] < arr[best]) best = l;
        if (r < n && arr[r] < arr[best]) best = r;
        if (best == i) break;
        swap(arr[i], arr[best]);
        i = best;
    }
}

void heapifyMin(vector<int>& arr) {
    int n = arr.size();
    for (int i = (n - 2) / 2; i >= 0; i--)
        siftDownMin(arr, i, n);
}

bool isMaxHeap(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++)
        if (arr[(i-1)/2] < arr[i]) return false;
    return true;
}

bool isMinHeap(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++)
        if (arr[(i-1)/2] > arr[i]) return false;
    return true;
}

// Compare: heapify O(n) vs repeated insertion O(n log n)
void buildByInsertion(vector<int>& arr) {
    // Simulate O(n log n) build using siftUp
    auto siftUp = [&](vector<int>& h, int i) {
        while (i > 0) {
            int p = (i-1)/2;
            if (h[p] < h[i]) { swap(h[p], h[i]); i = p; }
            else break;
        }
    };
    vector<int> heap;
    for (int v : arr) { heap.push_back(v); siftUp(heap, heap.size()-1); }
    arr = heap;
}

int main() {
    cout << "===== Heapify: Build Max-Heap O(n) (0-based) =====\n";
    vector<int> arr = {4, 10, 3, 5, 1, 8, 7, 2, 9, 6};
    cout << "Before: "; for (int x : arr) cout << x << " "; cout << "\n";

    heapify(arr);
    cout << "After : "; for (int x : arr) cout << x << " "; cout << "\n";
    cout << "Is Max-Heap: " << (isMaxHeap(arr) ? "YES ✓" : "NO ✗") << "\n";
    cout << "Root (max)  = " << arr[0] << "\n";

    cout << "\n===== Heapify: Build Min-Heap O(n) =====\n";
    vector<int> arr2 = {4, 10, 3, 5, 1, 8, 7, 2, 9, 6};
    heapifyMin(arr2);
    cout << "After : "; for (int x : arr2) cout << x << " "; cout << "\n";
    cout << "Is Min-Heap: " << (isMinHeap(arr2) ? "YES ✓" : "NO ✗") << "\n";
    cout << "Root (min)  = " << arr2[0] << "\n";

    cout << "\n===== Heapify Starting from Last Internal Node =====\n";
    vector<int> demo = {1, 2, 3, 4, 5, 6, 7};
    int n = demo.size();
    cout << "Array (sorted ascending — worst case for max-heap):\n";
    cout << "Before: "; for (int x : demo) cout << x << " "; cout << "\n";
    cout << "Last internal node index = (n-2)/2 = " << (n-2)/2 << "\n";
    cout << "Leaves are already valid heaps (indices " << (n-2)/2+1 << " to " << n-1 << ")\n";
    cout << "SiftDown from index " << (n-2)/2 << " down to 0:\n";
    for (int i = (n-2)/2; i >= 0; i--) {
        siftDown(demo, i, n);
        cout << "  after siftDown(" << i << "): ";
        for (int x : demo) cout << x << " "; cout << "\n";
    }
    cout << "Is Max-Heap: " << (isMaxHeap(demo) ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== Heapify vs Repeated Insertion =====\n";
    vector<int> a1 = {5,2,8,1,9,3,7,4,6,10};
    vector<int> a2 = a1;
    heapify(a1);
    buildByInsertion(a2);
    cout << "Heapify result:       "; for (int x : a1) cout << x << " "; cout << "\n";
    cout << "Insertion build result:"; for (int x : a2) cout << x << " "; cout << "\n";
    cout << "Both valid max-heaps: "
         << (isMaxHeap(a1) && isMaxHeap(a2) ? "YES ✓" : "NO ✗") << "\n";
    cout << "Both have same root:  " << (a1[0] == a2[0] ? "YES ✓" : "NO ✗") << "\n";

    return 0;
}
