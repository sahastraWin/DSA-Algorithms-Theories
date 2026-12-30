/*
 * Recursive Binary Search
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int binarySearchRecursive(vector<int>& arr, int target, int lo, int hi) {
    if (lo > hi)
        return -1;  // base case: not found

    int mid = lo + (hi - lo) / 2;

    if (arr[mid] == target)
        return mid;
    else if (arr[mid] < target)
        return binarySearchRecursive(arr, target, mid + 1, hi);
    else
        return binarySearchRecursive(arr, target, lo, mid - 1);
}

// Call: binarySearchRecursive(arr, target, 0, arr.size() - 1)

int main() {
    vector<int> a = {2, 4, 6, 8};
    assert(binarySearchRecursive(a, 6, 0, 3) == 2);
    assert(binarySearchRecursive(a, 5, 0, 3) == -1);
    cout << "Recursive Binary Search: all checks passed\n";
    return 0;
}
