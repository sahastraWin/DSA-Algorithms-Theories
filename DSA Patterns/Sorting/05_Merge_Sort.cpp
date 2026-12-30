/*
 * Merge Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void merge(vector<int>& a, int l, int m, int r) {
    vector<int> tmp(r-l+1);
    int i=l, j=m+1, k=0;
    while(i<=m && j<=r) tmp[k++] = a[i]<=a[j] ? a[i++] : a[j++];
    while(i<=m) tmp[k++] = a[i++];
    while(j<=r) tmp[k++] = a[j++];
    for(int x=0;x<k;x++) a[l+x] = tmp[x];
}
void mergeSort(vector<int>& a, int l, int r) {
    if(l >= r) return;
    int m = l + (r-l)/2;
    mergeSort(a, l, m);
    mergeSort(a, m+1, r);
    merge(a, l, m, r);
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    ::mergeSort(a, 0, a.size() - 1);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Merge Sort: all checks passed\n";
    return 0;
}
