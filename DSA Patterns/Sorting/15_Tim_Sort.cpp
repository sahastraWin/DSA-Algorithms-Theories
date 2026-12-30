/*
 * Tim Sort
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

const int RUN = 32;
void timSort(vector<int>& a) {
    int n=a.size();
    // Sort individual runs with insertion sort
    for(int i=0;i<n;i+=RUN) {
        int end=min(i+RUN-1, n-1);
        for(int j=i+1;j<=end;j++) {        // insertion sort on [i, end]
            int key=a[j], k=j-1;
            while(k>=i && a[k]>key) { a[k+1]=a[k]; k--; }
            a[k+1]=key;
        }
    }
    // Merge runs
    for(int size=RUN; size<n; size*=2)
        for(int l=0; l<n; l+=2*size) {
            int m=min(l+size-1, n-1);
            int r=min(l+2*size-1, n-1);
            if(m<r) merge(a,l,m,r);
        }
}

int main() {
    mt19937 rng(7);
    vector<int> a(500);
    for (int& x : a) x = rng() % 1000;
    timSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Tim Sort: all checks passed\n";
    return 0;
}
