/*
 * Cyclic Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void cyclicSort(vector<int>& a) {
    int i=0, n=a.size();
    while(i < n) {
        int correct = a[i]; // if 1-indexed: a[i]-1
        if(a[i] != a[correct]) swap(a[i], a[correct]);
        else i++;
    }
}

int main() {
    vector<int> a = {3, 5, 2, 1, 4};               // values 1..n
    cyclicSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Cyclic Sort: all checks passed\n";
    return 0;
}
