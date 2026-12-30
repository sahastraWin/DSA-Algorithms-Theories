/*
 * Insertion Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void insertionSort(vector<int>& a) {
    int n = a.size();
    for(int i = 1; i < n; i++) {
        int key = a[i], j = i-1;
        while(j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
        a[j+1] = key;
    }
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    insertionSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Insertion Sort: all checks passed\n";
    return 0;
}
