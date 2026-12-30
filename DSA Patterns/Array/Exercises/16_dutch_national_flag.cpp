/*
=============================================================================
  DUTCH NATIONAL FLAG — Sort 0s, 1s, 2s
=============================================================================
  INTUITION:
  Three-way partition with three pointers:
    lo  → next position to place 0 (grows from left)
    hi  → next position to place 2 (grows from right)
    mid → current element being examined

  Process arr[mid]:
    - If 0: swap with arr[lo], lo++, mid++
    - If 1: mid++ (already in correct middle region)
    - If 2: swap with arr[hi], hi-- (DON'T increment mid, need to re-examine)

  Think: lo is the "0 zone" boundary, hi is the "2 zone" boundary,
  and mid moves through the "unsorted" middle.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void dutchNationalFlag(vector<int> &arr)
{
    int lo = 0, mid = 0, hi = arr.size() - 1;
    while (mid <= hi)
    {
        if (arr[mid] == 0)
        {
            swap(arr[lo], arr[mid]);
            lo++;
            mid++;
        }
        else if (arr[mid] == 1)
        {
            mid++;
        }
        else // arr[mid] == 2
        {
            swap(arr[mid], arr[hi]);
            hi--;
            // Don't increment mid; need to examine the swapped element
        }
    }
}

int main()
{
    vector<int> arr = {2, 0, 2, 1, 1, 0};
    cout << "Before: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    dutchNationalFlag(arr);

    cout << "After (Dutch National Flag sort): ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
    // Expected: 0 0 1 1 2 2

    vector<int> arr2 = {1, 2, 0, 1, 2, 0, 2, 1};
    cout << "\nBefore: ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";

    dutchNationalFlag(arr2);

    cout << "After (Dutch National Flag sort): ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";

    return 0;
}
