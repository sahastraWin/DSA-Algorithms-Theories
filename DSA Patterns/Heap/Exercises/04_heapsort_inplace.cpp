/*
=============================================================================
  HEAPSORT — In-Place Sorting Using the Heap Property
=============================================================================
  Category      : Classic Algorithms
  Function      : Sort an array in-place using the heap property.
  Algorithm Type: Sorting

  INTUITION:
  Two phases:
    1. BUILD MAX-HEAP from the array in O(n)  — heapify from bottom
    2. EXTRACT MAX repeatedly:
       - Swap root (max) with last element
       - Reduce heap size by 1
       - SiftDown the new root to restore heap
       - Repeat n-1 times

  After extraction, max elements accumulate at the RIGHT end (sorted).
  The heap shrinks from the right as sorted elements grow from the right.

  PROPERTIES:
    - In-place: O(1) extra space
    - NOT stable: equal elements may change relative order
    - Always O(n log n): no best/worst case difference
    - Cache-unfriendly (random memory jumps) → slower than quicksort in practice

  0-BASED INDEXING.
  TC: O(n log n)
  SC: O(1) — in-place
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Sift down in a subarray [0, heapSize)
void siftDown(vector<int>& arr, int i, int heapSize) {
    while (true) {
        int best = i;
        int l = 2*i + 1, r = 2*i + 2;
        if (l < heapSize && arr[l] > arr[best]) best = l;
        if (r < heapSize && arr[r] > arr[best]) best = r;
        if (best == i) break;
        swap(arr[i], arr[best]);
        i = best;
    }
}

void heapsort(vector<int>& arr) {
    int n = arr.size();

    // Phase 1: Build max-heap in O(n)
    for (int i = (n - 2) / 2; i >= 0; i--)
        siftDown(arr, i, n);

    // Phase 2: Extract max n-1 times
    for (int end = n - 1; end > 0; end--) {
        swap(arr[0], arr[end]);   // move current max to sorted region
        siftDown(arr, 0, end);    // restore heap on shrinking range
    }
}

// Verbose version showing each step
void heapsortVerbose(vector<int> arr) {
    int n = arr.size();
    cout << "Initial: "; for (int x : arr) cout << x << " "; cout << "\n";

    // Phase 1
    cout << "\nPhase 1 - Build max-heap:\n";
    for (int i = (n-2)/2; i >= 0; i--) {
        siftDown(arr, i, n);
        cout << "  siftDown(" << i << "): "; for (int x : arr) cout << x << " "; cout << "\n";
    }

    // Phase 2
    cout << "\nPhase 2 - Extract max repeatedly:\n";
    for (int end = n-1; end > 0; end--) {
        cout << "  swap(arr[0]=" << arr[0] << ", arr[" << end << "]=" << arr[end] << ")\n";
        swap(arr[0], arr[end]);
        siftDown(arr, 0, end);
        cout << "  after siftDown: "; for (int x : arr) cout << x << " "; cout << "\n";
    }
    cout << "Sorted: "; for (int x : arr) cout << x << " "; cout << "\n";
}

// Generic heapsort with custom comparator
template<typename T, typename Cmp>
void heapsortGen(vector<T>& arr, Cmp cmp) {
    int n = arr.size();
    // Build heap (cmp defines what "worse" means → opposite used for sift)
    function<void(int,int)> sift = [&](int i, int sz) {
        while (true) {
            int best = i;
            int l = 2*i+1, r = 2*i+2;
            if (l < sz && cmp(arr[best], arr[l])) best = l;
            if (r < sz && cmp(arr[best], arr[r])) best = r;
            if (best == i) break;
            swap(arr[i], arr[best]); i = best;
        }
    };
    for (int i = (n-2)/2; i >= 0; i--) sift(i, n);
    for (int end = n-1; end > 0; end--) { swap(arr[0], arr[end]); sift(0, end); }
}

int main() {
    cout << "===== Heapsort (0-based, ascending) =====\n";
    vector<int> arr = {5, 3, 8, 4, 9, 1, 6, 2, 7};
    cout << "Before: "; for (int x : arr) cout << x << " "; cout << "\n";
    heapsort(arr);
    cout << "After : "; for (int x : arr) cout << x << " "; cout << "\n";

    // Verify sorted
    cout << "Is sorted: " << (is_sorted(arr.begin(), arr.end()) ? "YES ✓" : "NO ✗") << "\n";

    cout << "\n===== Edge Cases =====\n";
    vector<int> empty_arr = {};   heapsort(empty_arr);
    vector<int> single    = {42}; heapsort(single);
    vector<int> sorted_   = {1,2,3,4,5}; heapsort(sorted_);
    vector<int> reverse_  = {5,4,3,2,1}; heapsort(reverse_);
    vector<int> dups_     = {3,1,4,1,5,9,2,6,5,3}; heapsort(dups_);
    cout << "empty:      OK\n";
    cout << "single:     " << single[0] << "\n";
    cout << "already sorted: "; for (int x : sorted_) cout << x << " "; cout << "\n";
    cout << "reverse:    "; for (int x : reverse_) cout << x << " "; cout << "\n";
    cout << "with dups:  "; for (int x : dups_) cout << x << " "; cout << "\n";

    cout << "\n===== Descending Sort (custom comparator) =====\n";
    vector<int> desc = {3, 1, 4, 1, 5, 9, 2, 6};
    heapsortGen(desc, greater<int>());  // max-heap sorted in reverse
    cout << "Descending: "; for (int x : desc) cout << x << " "; cout << "\n";

    cout << "\n===== Step-by-Step Verbose =====\n";
    heapsortVerbose({4, 2, 7, 1, 5});

    return 0;
}
