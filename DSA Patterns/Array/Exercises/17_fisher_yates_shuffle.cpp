/*
=============================================================================
  FISHER-YATES SHUFFLE — Random Permutation
=============================================================================
  INTUITION:
  Walk from the last element down to index 1.
  At each position i, pick a RANDOM index j in [0, i] and swap arr[i] with arr[j].
  This ensures every permutation is equally likely.

  Think: at each step, randomly pick one of the remaining cards and "deal" it
  to the current position — guarantees a fair shuffle.

  TC: O(n)
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void fisherYates(vector<int> &arr, unsigned int seed = 42)
{
    int n = arr.size();
    srand(seed); // seed for reproducibility
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1); // random index in [0, i]
        swap(arr[i], arr[j]);
    }
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5};
    cout << "Original: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    fisherYates(arr, 42);
    cout << "Shuffled (seed=42): ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // Reset and shuffle again with different seed
    vector<int> arr2 = {1, 2, 3, 4, 5};
    fisherYates(arr2, 123);
    cout << "Shuffled (seed=123): ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";

    // Verify all elements are present
    sort(arr.begin(), arr.end());
    cout << "\nSorted back (all elements preserved): ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    return 0;
}
