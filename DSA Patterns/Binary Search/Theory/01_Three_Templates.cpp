/*
 * The Two Classic Templates
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int binarySearch(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size() - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;  // avoid overflow

        if (arr[mid] == target)
            return mid;          // found
        else if (arr[mid] < target)
            lo = mid + 1;        // search right half
        else
            hi = mid - 1;        // search left half
    }

    return -1;  // not found
}

int lowerBound(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size();  // hi = n, NOT n-1

    while (lo < hi) {             // NOT lo <= hi
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] < target)
            lo = mid + 1;
        else
            hi = mid;             // NOT mid - 1
    }

    return lo;  // lo == hi, first position where arr[i] >= target
}

int upperBound(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size();

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] <= target)
            lo = mid + 1;
        else
            hi = mid;
    }

    return lo;  // first position where arr[i] > target
                // lo - 1 = last position where arr[i] <= target
}

int main() {
    vector<int> a = {1, 3, 5, 5, 5, 9};
    assert(binarySearch(a, 9) == 5);
    assert(binarySearch(a, 4) == -1);
    assert(lowerBound(a, 5) == 2);      // first index with value >= 5
    assert(upperBound(a, 5) == 5);      // first index with value > 5
    cout << "The Two Classic Templates: all checks passed\n";
    return 0;
}
