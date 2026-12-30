/*
=============================================================================
  SLIDING WINDOW — Max sum subarray of size k
=============================================================================
  INTUITION:
  Instead of recomputing the sum of every window from scratch (O(nk)),
  maintain a window of fixed size k.
  Slide it right one step at a time:
    - Add the new right element
    - Remove the leftmost element that fell out of the window
  This gives us the sum of every window in O(1) per step.

  Think of a train window: as the train moves, you gain one new view on the right
  and lose the one on the left.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int maxSumSubarraySizeK(vector<int> &arr, int k)
{
    int n = arr.size();
    int windowSum = 0;

    // Compute sum of first window
    for (int i = 0; i < k; i++)
        windowSum += arr[i];

    int maxSum = windowSum;

    // Slide the window
    for (int i = k; i < n; i++)
    {
        windowSum += arr[i] - arr[i - k]; // add right, remove left
        maxSum = max(maxSum, windowSum);
    }
    return maxSum;
}

int main()
{
    vector<int> arr = {2, 1, 5, 1, 3, 2};
    int k = 3;
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
    cout << "Max sum subarray of size " << k << ": "
         << maxSumSubarraySizeK(arr, k) << "\n";
    // Expected: 9 (subarray [5, 1, 3])

    vector<int> arr2 = {4, -1, 2, 1, -5, 10};
    k = 2;
    cout << "\nArray: ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";
    cout << "Max sum subarray of size " << k << ": "
         << maxSumSubarraySizeK(arr2, k) << "\n";
    // Expected: 5 (subarray [-5, 10])

    return 0;
}
