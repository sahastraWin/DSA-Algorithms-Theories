/*
 * Quick Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

namespace lomuto {

int partition(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l-1;
    for(int j = l; j < r; j++)
        if(a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i+1], a[r]);
    return i+1;
}

}  // namespace lomuto

namespace hoare {

int partition(vector<int>& a, int l, int r) {
    int pivot = a[l+(r-l)/2], i=l-1, j=r+1;
    while(true) {
        while(a[++i] < pivot);
        while(a[--j] > pivot);
        if(i >= j) return j;
        swap(a[i], a[j]);
    }
}
void quickSort(vector<int>& a, int l, int r) {
    if(l >= r) return;
    int p = partition(a, l, r);
    quickSort(a, l, p);
    quickSort(a, p+1, r);
}

}  // namespace hoare

void quickSort3(vector<int>& a, int l, int r) {
    if(l >= r) return;
    int lt=l, gt=r, i=l, pivot=a[l];
    while(i <= gt) {
        if(a[i]<pivot) swap(a[lt++],a[i++]);
        else if(a[i]>pivot) swap(a[i],a[gt--]);
        else i++;
    }
    // a[lt..gt] all == pivot, already sorted
    quickSort3(a, l, lt-1);
    quickSort3(a, gt+1, r);
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    hoare::quickSort(a, 0, a.size() - 1);
    assert(is_sorted(a.begin(), a.end()));
    vector<int> b = {3, 1, 3, 3, 2, 1};
    quickSort3(b, 0, b.size() - 1);
    assert(is_sorted(b.begin(), b.end()));
    vector<int> c = {3, 1, 2};
    assert(lomuto::partition(c, 0, 2) == 1 && c[1] == 2);
    cout << "Quick Sort: all checks passed\n";
    return 0;
}
