/*
 * Bubble Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void bubbleSort(vector<int>& a) {
    int n = a.size();
    for(int i = 0; i < n-1; i++) {
        bool swapped = false;
        for(int j = 0; j < n-i-1; j++)
            if(a[j] > a[j+1]) { swap(a[j], a[j+1]); swapped = true; }
        if(!swapped) break;
    }
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    bubbleSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Bubble Sort: all checks passed\n";
    return 0;
}
