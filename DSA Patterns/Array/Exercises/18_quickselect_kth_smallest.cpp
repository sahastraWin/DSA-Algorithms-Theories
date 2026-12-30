/*
=============================================================================
  QUICKSELECT — k-th Smallest Element
=============================================================================
  INTUITION:
  Use the partition step of Quick Sort.
  After partitioning, the pivot is at its FINAL correct position p.
    - If p == k → arr[p] is the k-th smallest, done!
    - If p >  k → recurse on left half
    - If p <  k → recurse on right half, looking for (k - p - 1)-th in right

  Think: each partition eliminates the portion we don't need.
  Average case: we only recurse on half the array each time → O(n) average.

  TC: O(n) average, O(n^2) worst
  SC: O(log n) avg stack space
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int partition(vector<int> &arr, int lo, int hi)
{
    int pivot = arr[hi];
    int i = lo - 1;
    for (int j = lo; j < hi; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[hi]);
    return i + 1;
}

int quickSelect(vector<int> &arr, int lo, int hi, int k)
{
    if (lo == hi)
        return arr[lo];

    int p = partition(arr, lo, hi);

    if (p == k)
        return arr[p];
    else if (p > k)
        return quickSelect(arr, lo, p - 1, k);
    else
        return quickSelect(arr, p + 1, hi, k);
}

int kthSmallest(vector<int> &arr, int k)
{
    return quickSelect(arr, 0, arr.size() - 1, k - 1); // k is 1-indexed
}

int main()
{
    vector<int> arr = {7, 10, 4, 3, 20, 15};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // Note: quickSelect modifies the array, so we use copies
    vector<int> copy1 = arr;
    cout << "1st Smallest: " << kthSmallest(copy1, 1) << "\n"; // Expected: 3

    vector<int> copy2 = arr;
    cout << "3rd Smallest: " << kthSmallest(copy2, 3) << "\n"; // Expected: 7

    vector<int> copy3 = arr;
    cout << "5th Smallest: " << kthSmallest(copy3, 5) << "\n"; // Expected: 15

    // Verify by sorting
    sort(arr.begin(), arr.end());
    cout << "\nSorted array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    return 0;
}
