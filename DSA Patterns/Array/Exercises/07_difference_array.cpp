/*
=============================================================================
  DIFFERENCE ARRAY — Range Update
=============================================================================
  INTUITION:
  If you need to add a value v to all elements in range [l, r] many times,
  doing it naively is O(n) per update.
  Difference array trick:
    - diff[l]   += v
    - diff[r+1] -= v
  After all updates, compute prefix sum of diff → you get the final array.

  Think: mark "start adding v here" and "stop adding v here", then accumulate.

  TC: O(1) per update, O(n) to reconstruct
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

void rangeUpdate(vector<int> &diff, int l, int r, int v)
{
    diff[l] += v;
    if (r + 1 < (int)diff.size())
        diff[r + 1] -= v;
}

vector<int> applyDiff(vector<int> &diff)
{
    vector<int> result(diff.size());
    result[0] = diff[0];
    for (int i = 1; i < (int)diff.size(); i++)
        result[i] = result[i - 1] + diff[i];
    return result;
}

int main()
{
    int n = 6;
    vector<int> diff(n, 0);

    cout << "Initial array (all zeros of size " << n << ")\n";

    // Add 5 to positions 1..3
    rangeUpdate(diff, 1, 3, 5);
    cout << "After adding 5 to range [1, 3]\n";

    // Add 3 to positions 2..5
    rangeUpdate(diff, 2, 5, 3);
    cout << "After adding 3 to range [2, 5]\n";

    auto result = applyDiff(diff);
    cout << "Final array: ";
    for (int x : result) cout << x << " ";
    cout << "\n";
    // Expected: 0 5 8 8 3 3

    return 0;
}
