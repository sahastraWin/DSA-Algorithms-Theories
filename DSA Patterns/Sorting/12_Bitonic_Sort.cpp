/*
 * Bitonic Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void compAndSwap(vector<int>& a, int i, int j, bool asc) {
    if(asc && a[i]>a[j] || !asc && a[i]<a[j]) swap(a[i],a[j]);
}
void bitonicMerge(vector<int>& a, int l, int cnt, bool asc) {
    if(cnt>1) {
        int k=cnt/2;
        for(int i=l;i<l+k;i++) compAndSwap(a,i,i+k,asc);
        bitonicMerge(a,l,k,asc); bitonicMerge(a,l+k,k,asc);
    }
}
void bitonicSort(vector<int>& a, int l, int cnt, bool asc) {
    if(cnt>1) {
        int k=cnt/2;
        bitonicSort(a,l,k,true); bitonicSort(a,l+k,k,false);
        bitonicMerge(a,l,cnt,asc);
    }
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    bitonicSort(a, 0, a.size(), true);   // size must be a power of two
    assert(is_sorted(a.begin(), a.end()));
    cout << "Bitonic Sort: all checks passed\n";
    return 0;
}
