/*
 * Finding the Pivot in a Rotated Array
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int findPivot(vector<int>& arr) {
    int lo = 0, hi = arr.size() - 1;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] > arr[hi])
            lo = mid + 1;  // min is in right half
        else
            hi = mid;      // mid could be the min
    }

    return lo;  // index of minimum element
}

int main() {
    vector<int> a = {4, 5, 6, 7, 0, 1, 2}, b = {1, 2, 3};
    assert(a[findPivot(a)] == 0);
    assert(b[findPivot(b)] == 1);
    cout << "Finding the Pivot in a Rotated Array: all checks passed\n";
    return 0;
}
