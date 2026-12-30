/*
 * Counting Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void countingSort(vector<int>& a) {
    int maxVal = *max_element(a.begin(), a.end());
    vector<int> cnt(maxVal+1, 0), out(a.size());
    for(int x : a) cnt[x]++;
    for(int i=1; i<=maxVal; i++) cnt[i]+=cnt[i-1]; // prefix sum
    for(int i=a.size()-1; i>=0; i--) out[--cnt[a[i]]]=a[i]; // stable
    a = out;
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    countingSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Counting Sort: all checks passed\n";
    return 0;
}
