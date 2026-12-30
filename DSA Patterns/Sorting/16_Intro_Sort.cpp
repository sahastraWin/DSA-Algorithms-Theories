/*
 * Intro Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int partition(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l-1;
    for(int j = l; j < r; j++)
        if(a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i+1], a[r]);
    return i+1;
}

void insertionSort(vector<int>& a, int l, int r) {
    for (int i = l + 1; i <= r; i++) {
        int key = a[i], j = i - 1;
        while (j >= l && a[j] > key) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

void heapSort(vector<int>& a, int l, int r) {      // sorts only a[l..r]
    make_heap(a.begin() + l, a.begin() + r + 1);
    sort_heap(a.begin() + l, a.begin() + r + 1);
}

void introSort(vector<int>& a, int l, int r, int depthLimit) {
    if(r-l < 16) { insertionSort(a,l,r); return; }
    if(depthLimit == 0) { heapSort(a,l,r); return; }
    int p = partition(a,l,r); // median-of-3 pivot
    introSort(a, l, p-1, depthLimit-1);
    introSort(a, p+1, r, depthLimit-1);
}
// Initial call: introSort(a, 0, n-1, 2*log2(n))

int main() {
    mt19937 rng(7);
    vector<int> a(5000);
    for (int& x : a) x = rng() % 1000;
    introSort(a, 0, a.size() - 1, 2 * __lg(a.size()));
    assert(is_sorted(a.begin(), a.end()));
    cout << "Intro Sort: all checks passed\n";
    return 0;
}
