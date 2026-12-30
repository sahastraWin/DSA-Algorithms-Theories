/*
=============================================================================
  LOWER BOUND / UPPER BOUND
=============================================================================
  INTUITION:
  Lower Bound: find the FIRST index where arr[index] >= target.
    → Think: where would target be INSERTED to keep the array sorted?
    → If arr[mid] >= target → this could be the answer, try going LEFT (hi = mid).
    → If arr[mid] <  target → definitely go RIGHT (lo = mid + 1).

  Upper Bound: find the FIRST index where arr[index] > target.
    → Same logic but the condition flips: arr[mid] > target → hi = mid.
    → If arr[mid] <= target → go RIGHT (lo = mid + 1).

  Both return values in range [0, n]:
    returning n means all elements are < target (lower) or <= target (upper).

  These are the building blocks for:
    - Count occurrences of target: upper_bound - lower_bound
    - Range queries on sorted data

  Think: you're trying to find the leftmost / rightmost insertion point.

  TC: O(log n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Returns first index where arr[i] >= target (0-indexed)
int lowerBound(vector<int> &arr, int target)
{
  int lo = 0, hi = (int)arr.size();
  while (lo < hi)
  {
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] < target)
      lo = mid + 1;
    else
      hi = mid; // arr[mid] >= target: might be answer, go left
  }
  return lo;
}

// Returns first index where arr[i] > target (0-indexed)
int upperBound(vector<int> &arr, int target)
{
  int lo = 0, hi = (int)arr.size();
  while (lo < hi)
  {
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] <= target)
      lo = mid + 1;
    else
      hi = mid;
  }
  return lo;
}

// Count occurrences of target using lower + upper bound
int countOccurrences(vector<int> &arr, int target)
{
  return upperBound(arr, target) - lowerBound(arr, target);
}

int main()
{
  vector<int> arr = {1, 2, 2, 2, 3, 4, 5};
  cout << "Array: ";
  for (int x : arr)
    cout << x << " ";
  cout << "\n";

  cout << "Lower bound of 2: index " << lowerBound(arr, 2) << "\n"; // 1
  cout << "Upper bound of 2: index " << upperBound(arr, 2) << "\n"; // 4
  cout << "Count of 2: " << countOccurrences(arr, 2) << "\n";       // 3

  cout << "Lower bound of 0: index " << lowerBound(arr, 0) << "\n"; // 0 (insert at front)
  cout << "Lower bound of 6: index " << lowerBound(arr, 6) << "\n"; // 7 (insert at end)
  cout << "Count of 9: " << countOccurrences(arr, 9) << "\n";       // 0 (not present)

  return 0;
}
