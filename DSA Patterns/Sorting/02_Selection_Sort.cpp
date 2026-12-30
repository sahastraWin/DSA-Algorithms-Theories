/*
 * Selection Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void selectionSort(vector<int>& a) {
    int n = a.size();
    for(int i = 0; i < n-1; i++) {
        int minIdx = i;
        for(int j = i+1; j < n; j++)
            if(a[j] < a[minIdx]) minIdx = j;
        swap(a[i], a[minIdx]);
    }
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    selectionSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Selection Sort: all checks passed\n";
    return 0;
}
