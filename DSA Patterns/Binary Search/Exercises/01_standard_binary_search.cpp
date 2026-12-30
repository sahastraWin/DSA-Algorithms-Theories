/*
=============================================================================
  STANDARD BINARY SEARCH
=============================================================================
  INTUITION:
  The array is SORTED. At every step we look at the MIDDLE element.

  If arr[mid] == target  → found, return mid.
  If arr[mid] <  target  → target must be in the RIGHT half, so lo = mid + 1.
  If arr[mid] >  target  → target must be in the LEFT  half, so hi = mid - 1.

  Each comparison cuts the search space in HALF.
  After at most log2(n) iterations we either find the element or exhaust
  the search space (lo > hi means not found).

  Key formula: mid = lo + (hi - lo) / 2   ← avoids integer overflow vs (lo+hi)/2.

  Think of looking up a word in a dictionary:
  open to the middle → if your word comes before, search left half,
  if after, search right half. Repeat.

  TC: O(log n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int standardBinarySearch(vector<int> &arr, int target)
{
  int lo = 0, hi = (int)arr.size() - 1;
  while (lo <= hi)
  {
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target)
      return mid; // found
    else if (arr[mid] < target)
      lo = mid + 1; // go right
    else
      hi = mid - 1; // go left
  }
  return -1; // not found
}

int main()
{
  vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
  cout << "Array: ";
  for (int x : arr)
    cout << x << " ";
  cout << "\n";

  cout << "Search 23: index " << standardBinarySearch(arr, 23) << "\n"; // 5
  cout << "Search 99: index " << standardBinarySearch(arr, 99) << "\n"; // -1
  cout << "Search 2:  index " << standardBinarySearch(arr, 2) << "\n";  // 0
  cout << "Search 91: index " << standardBinarySearch(arr, 91) << "\n"; // 9

  return 0;
}
