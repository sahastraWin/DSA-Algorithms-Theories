/*
 * Shell Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void shellSort(vector<int>& a) {
    int n = a.size();
    for(int gap = n/2; gap > 0; gap /= 2)
        for(int i = gap; i < n; i++) {
            int temp = a[i], j = i;
            while(j >= gap && a[j-gap] > temp) { a[j] = a[j-gap]; j -= gap; }
            a[j] = temp;
        }
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    shellSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Shell Sort: all checks passed\n";
    return 0;
}
