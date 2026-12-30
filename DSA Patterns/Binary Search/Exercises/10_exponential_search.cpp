/*
=============================================================================
  EXPONENTIAL SEARCH
=============================================================================
  INTUITION:
  Used when:
    (a) Array size n is UNKNOWN (infinite or unbounded), OR
    (b) We expect the answer to be near the BEGINNING.

  Phase 1 — EXPONENTIAL: find a range [lo, hi] containing the target.
    Start with range [0, 1].
    Keep DOUBLING hi (1 → 2 → 4 → 8 → ... → 2^k) until arr[hi] >= target.
    Now we know target is in [hi/2, hi].

  Phase 2 — BINARY SEARCH: standard BS on [hi/2, min(hi, n-1)].

  Total: O(log i) where i is the index of the target.
  If target is near the start, much faster than O(log n).

  Think: first gallop forward with big jumps to bound the answer, then
  zoom in precisely with binary search.

  TC: O(log i) where i = index of target in array
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int exponentialSearch(vector<int> &arr, int target)
{
  int n = arr.size();
  if (arr[0] == target)
    return 0;

  // Phase 1: find range by doubling
  int hi = 1;
  while (hi < n && arr[hi] <= target)
    hi *= 2;

  // Phase 2: binary search in [hi/2, min(hi, n-1)]
  int lo = hi / 2;
  hi = min(hi, n - 1);
  while (lo <= hi)
  {
    int mid = lo + (hi - lo) / 2;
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
  vector<int> arr = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};
  cout << "Array: ";
  for (int x : arr)
    cout << x << " ";
  cout << "\n\n";

  // Elements present
  for (int target : {1, 4, 32, 256, 512})
  {
    int idx = exponentialSearch(arr, target);
    cout << "Search " << target << ": index " << idx << "\n";
  }

  // Elements not present
  cout << "\n";
  for (int target : {3, 10, 100, 999})
  {
    int idx = exponentialSearch(arr, target);
    cout << "Search " << target << ": "
         << (idx == -1 ? "not found" : "index " + to_string(idx)) << "\n";
  }

  // Demonstrate advantage for early elements
  vector<int> large(1000);
  iota(large.begin(), large.end(), 1); // [1, 2, 3, ..., 1000]
  cout << "\nIn array of 1000 elements:\n";
  cout << "Search 3 (early): index " << exponentialSearch(large, 3) << "\n";
  cout << "Search 999 (late): index " << exponentialSearch(large, 999) << "\n";

  return 0;
}
