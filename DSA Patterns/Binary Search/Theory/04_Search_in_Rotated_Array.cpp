/*
 * Binary Search on Rotated Arrays
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int searchRotated(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size() - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] == target)
            return mid;

        // Left half is sorted
        if (arr[lo] <= arr[mid]) {
            if (arr[lo] <= target && target < arr[mid])
                hi = mid - 1;   // target in left sorted half
            else
                lo = mid + 1;   // target in right half
        }
        // Right half is sorted
        else {
            if (arr[mid] < target && target <= arr[hi])
                lo = mid + 1;   // target in right sorted half
            else
                hi = mid - 1;   // target in left half
        }
    }

    return -1;
}

int main() {
    vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    assert(searchRotated(a, 0) == 4);
    assert(searchRotated(a, 3) == -1);
    cout << "Binary Search on Rotated Arrays: all checks passed\n";
    return 0;
}
