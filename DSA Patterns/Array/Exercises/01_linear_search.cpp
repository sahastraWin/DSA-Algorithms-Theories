/*
=============================================================================
  LINEAR SEARCH
=============================================================================
  INTUITION:
  Go through every element one by one from index 0 to n-1.
  If the element matches the target, return its index.
  If we reach the end without finding it, return -1.
  Think of it like searching for a book by reading every title on a shelf.

  TC: O(n)  — worst case we check all n elements
  SC: O(1)  — no extra space used
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int linearSearch(vector<int> &arr, int target)
{
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == target)
            return i; // found at index i
    }
    return -1; // not found
}

int main()
{
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int target = 23;
    int result = linearSearch(arr, target);
    if (result != -1)
        cout << "Element " << target << " found at index: " << result << "\n";
    else
        cout << "Element " << target << " not found.\n";

    // Test with element not in array
    target = 99;
    result = linearSearch(arr, target);
    if (result != -1)
        cout << "Element " << target << " found at index: " << result << "\n";
    else
        cout << "Element " << target << " not found.\n";

    return 0;
}
