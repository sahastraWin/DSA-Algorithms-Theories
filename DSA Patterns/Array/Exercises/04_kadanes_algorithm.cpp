/*
=============================================================================
  KADANE'S ALGORITHM — Maximum Subarray Sum
=============================================================================
  INTUITION:
  At each position, we ask: "Is it better to extend the previous subarray,
  or start fresh from this element?"
  Keep a running sum. If it goes negative, reset it to 0 (start fresh).
  Track the maximum sum seen at any point.

  arr = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
  At each i: currentSum = max(arr[i], currentSum + arr[i])
  The key insight: a negative prefix can only drag us down, so discard it.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int kadane(vector<int> &arr)
{
    int n = arr.size();
    int maxSum = arr[0], currentSum = arr[0];
    for (int i = 1; i < n; i++)
    {
        currentSum = max(arr[i], currentSum + arr[i]);
        maxSum = max(maxSum, currentSum);
    }
    return maxSum;
}

int main()
{
    vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
    cout << "Maximum Subarray Sum (Kadane's): " << kadane(arr) << "\n";
    // Expected: 6 (subarray [4, -1, 2, 1])

    vector<int> arr2 = {-5, -3, -1, -8};
    cout << "\nAll negative array: ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";
    cout << "Maximum Subarray Sum: " << kadane(arr2) << "\n";
    // Expected: -1 (just the max single element)

    return 0;
}
