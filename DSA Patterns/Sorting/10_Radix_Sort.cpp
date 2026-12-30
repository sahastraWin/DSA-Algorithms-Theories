/*
 * Radix Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void countSortByDigit(vector<int>& a, int exp) {
    int n=a.size(); vector<int> out(n); int cnt[10]={};
    for(int x:a) cnt[(x/exp)%10]++;
    for(int i=1;i<10;i++) cnt[i]+=cnt[i-1];
    for(int i=n-1;i>=0;i--) out[--cnt[(a[i]/exp)%10]]=a[i];
    a=out;
}
void radixSort(vector<int>& a) {
    int maxVal=*max_element(a.begin(),a.end());
    for(int exp=1; maxVal/exp>0; exp*=10) countSortByDigit(a,exp);
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    radixSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Radix Sort: all checks passed\n";
    return 0;
}
