/*
=============================================================================
  TWO POINTERS — Two Sum in sorted array
=============================================================================
  INTUITION:
  Place one pointer at the start (lo) and one at the end (hi).
  If arr[lo] + arr[hi] == target → found!
  If sum < target → lo++ (need a larger value, move left pointer right)
  If sum > target → hi-- (need a smaller value, move right pointer left)

  Think: squeezing in from both ends until you find the pair.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

pair<int, int> twoSum(vector<int> &arr, int target)
{
    int lo = 0, hi = arr.size() - 1;
    while (lo < hi)
    {
        int sum = arr[lo] + arr[hi];
        if (sum == target)
            return {lo, hi};
        else if (sum < target)
            lo++;
        else
            hi--;
    }
    return {-1, -1};
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 6};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    int target = 6;
    auto [a, b] = twoSum(arr, target);
    if (a != -1)
        cout << "Two Sum (target=" << target << "): indices "
             << a << " and " << b
             << " → values " << arr[a] << " + " << arr[b] << "\n";
    else
        cout << "No pair found for target=" << target << "\n";
    // Expected: indices 1 and 3 → 2 + 4 = 6

    target = 10;
    auto [c, d] = twoSum(arr, target);
    if (c != -1)
        cout << "Two Sum (target=" << target << "): indices "
             << c << " and " << d << "\n";
    else
        cout << "No pair found for target=" << target << "\n";

    return 0;
}
