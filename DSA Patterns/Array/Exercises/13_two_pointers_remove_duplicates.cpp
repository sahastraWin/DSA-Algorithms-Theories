/*
=============================================================================
  TWO POINTERS — Remove Duplicates from sorted array
=============================================================================
  INTUITION:
  Use a slow pointer i to track the position to write next unique element.
  Fast pointer j scans ahead.
  When arr[j] != arr[i], we found a new unique element → increment i, copy it.
  Think: i keeps a "clean" prefix, j explores ahead.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int removeDuplicates(vector<int> &arr)
{
    if (arr.empty())
        return 0;

    int i = 0; // slow pointer: last unique element position
    for (int j = 1; j < (int)arr.size(); j++)
    {
        if (arr[j] != arr[i])
        {
            i++;
            arr[i] = arr[j];
        }
    }
    return i + 1; // new length
}

int main()
{
    vector<int> arr = {1, 1, 2, 2, 3};
    cout << "Original array: ";
    for (int x : arr)
        cout << x << " ";
    cout << "\n";

    int newLen = removeDuplicates(arr);
    cout << "After removing duplicates, new length: " << newLen << "\n";
    cout << "Unique elements: ";
    for (int i = 0; i < newLen; i++)
        cout << arr[i] << " ";
    cout << "\n";
    // Expected: length 3, elements: 1 2 3

    vector<int> arr2 = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    cout << "\nOriginal array: ";
    for (int x : arr2)
        cout << x << " ";
    cout << "\n";

    int newLen2 = removeDuplicates(arr2);
    cout << "After removing duplicates, new length: " << newLen2 << "\n";
    cout << "Unique elements: ";
    for (int i = 0; i < newLen2; i++)
        cout << arr2[i] << " ";
    cout << "\n";
    // Expected: length 5, elements: 0 1 2 3 4

    return 0;
}
