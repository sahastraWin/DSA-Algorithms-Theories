/*
 * Heap Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void heapify(vector<int>& a, int n, int i) {
    int largest=i, l=2*i+1, r=2*i+2;
    if(l<n && a[l]>a[largest]) largest=l;
    if(r<n && a[r]>a[largest]) largest=r;
    if(largest!=i) { swap(a[i],a[largest]); heapify(a,n,largest);
}
}
void heapSort(vector<int>& a) {
    int n=a.size();
    for(int i=n/2-1; i>=0; i--) heapify(a,n,i); // build heap
    for(int i=n-1; i>0; i--) { swap(a[0],a[i]); heapify(a,i,0); }
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    heapSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Heap Sort: all checks passed\n";
    return 0;
}
