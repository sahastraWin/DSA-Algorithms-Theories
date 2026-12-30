/*
=============================================================================
  TERNARY SEARCH (array must be sorted; or unimodal function)
=============================================================================
  INTUITION:
  Similar to binary search but we divide the range into THREE parts using
  two mid points m1 and m2.
  Compare target with arr[m1] and arr[m2]:
    - target < arr[m1] → search [lo, m1-1]
    - target > arr[m2] → search [m2+1, hi]
    - else             → search [m1, m2]
  Each step eliminates 1/3 of the array.
  Note: Binary search is usually preferred on sorted arrays (fewer comparisons).
  Ternary search shines on unimodal functions to find max/min.

  TC: O(log3 n)  — each step removes 1/3
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int ternarySearch(vector<int> &arr, int target)
{
    int lo = 0, hi = arr.size() - 1;
    while (lo <= hi)
    {
        int m1 = lo + (hi - lo) / 3;
        int m2 = hi - (hi - lo) / 3;
        if (arr[m1] == target)
            return m1;
        if (arr[m2] == target)
            return m2;
        if (target < arr[m1])
            hi = m1 - 1;
        else if (target > arr[m2])
            lo = m2 + 1;
        else
        {
            lo = m1 + 1;
            hi = m2 - 1;
        }
    }
    return -1;
}

int main()
{
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int target = 23;
    int result = ternarySearch(arr, target);
    if (result != -1)
        cout << "Element " << target << " found at index: " << result << "\n";
    else
        cout << "Element " << target << " not found.\n";

    // Test with element not in array
    target = 99;
    result = ternarySearch(arr, target);
    if (result != -1)
        cout << "Element " << target << " found at index: " << result << "\n";
    else
        cout << "Element " << target << " not found.\n";

    return 0;
}
