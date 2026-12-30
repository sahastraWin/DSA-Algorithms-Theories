/*
 * DNF Sort (Dutch National Flag)
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void dnfSort(vector<int>& a) {
    int low=0, mid=0, high=a.size()-1;
    while(mid <= high) {
        if(a[mid]==0) swap(a[low++],a[mid++]);
        else if(a[mid]==1) mid++;
        else swap(a[mid],a[high--]);
    }
}

int main() {
    vector<int> a = {2, 0, 2, 1, 1, 0};
    dnfSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "DNF Sort (Dutch National Flag): all checks passed\n";
    return 0;
}
