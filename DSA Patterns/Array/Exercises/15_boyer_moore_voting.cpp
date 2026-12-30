/*
=============================================================================
  BOYER-MOORE VOTING — Majority Element (appears > n/2 times)
=============================================================================
  INTUITION:
  Maintain a candidate and a vote count.
  - If count == 0, set current element as candidate and count = 1.
  - If current == candidate, count++.
  - If current != candidate, count-- (cancel out one occurrence).

  Because the majority element appears > n/2 times, it can never be fully
  cancelled out. The final candidate is the majority element.

  Think: two different elements "cancel" each other. The majority element
  always survives because it has more votes than everything else combined.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int majorityElement(vector<int> &arr)
{
    int candidate = arr[0], count = 1;
    for (int i = 1; i < (int)arr.size(); i++)
    {
        if (count == 0)
        {
            candidate = arr[i];
            count = 1;
        }
        else if (arr[i] == candidate)
            count++;
        else
            count--;
    }
    return candidate;
}

int main()
{
    vector<int> arr = {3, 2, 3};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
    cout << "Majority Element: " << majorityElement(arr) << "\n";
    // Expected: 3

    vector<int> arr2 = {2, 2, 1, 1, 1, 2, 2};
    cout << "\nArray: ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";
    cout << "Majority Element: " << majorityElement(arr2) << "\n";
    // Expected: 2

    vector<int> arr3 = {1, 2, 3, 1, 1};
    cout << "\nArray: ";
    for (int x : arr3) cout << x << " ";
    cout << "\n";
    cout << "Majority Element: " << majorityElement(arr3) << "\n";
    // Expected: 1

    return 0;
}
