/*
=============================================================================
  BINARY SEARCH (array must be sorted)
=============================================================================
  INTUITION:
  Since the array is sorted, at each step we can eliminate HALF the search space.
  Look at the middle element:
    - If it equals target → done.
    - If target < mid → search left half (all right elements are too big).
    - If target > mid → search right half (all left elements are too small).
  Think of finding a name in a phone book by opening to the middle each time.

  TC: O(log n)  — search space halves each iteration
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int binarySearch(vector<int> &arr, int target)
{
    int lo = 0, hi = arr.size() - 1;
    while (lo <= hi)
    {
        int mid = lo + (hi - lo) / 2; // avoid overflow
        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return -1;
}

int main()
{
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int target = 23;
    int result = binarySearch(arr, target);
    if (result != -1)
        cout << "Element " << target << " found at index: " << result << "\n";
    else
        cout << "Element " << target << " not found.\n";

    // Test with element not in array
    target = 99;
    result = binarySearch(arr, target);
    if (result != -1)
        cout << "Element " << target << " found at index: " << result << "\n";
    else
        cout << "Element " << target << " not found.\n";

    return 0;
}
