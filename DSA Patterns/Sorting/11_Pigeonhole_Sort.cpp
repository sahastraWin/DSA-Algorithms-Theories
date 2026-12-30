/*
 * Pigeonhole Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void pigeonholeSort(vector<int>& a) {
    int mn=*min_element(a.begin(),a.end());
    int mx=*max_element(a.begin(),a.end());
    int range=mx-mn+1;
    vector<vector<int>> holes(range);
    for(int x:a) holes[x-mn].push_back(x);
    int i=0;
    for(auto& h:holes) for(int x:h) a[i++]=x;
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5, 6, 0, 3};
    pigeonholeSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Pigeonhole Sort: all checks passed\n";
    return 0;
}
