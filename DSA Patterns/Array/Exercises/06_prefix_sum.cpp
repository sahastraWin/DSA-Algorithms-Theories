/*
=============================================================================
  PREFIX SUM — Range Sum Query
=============================================================================
  INTUITION:
  Precompute prefix[i] = sum of arr[0..i-1].
  Then the sum of any range [l, r] is simply prefix[r+1] - prefix[l].
  One O(n) preprocessing step → O(1) per query.

  Think: If you know how much money you've spent from day 1 to day 100,
  and from day 1 to day 30, then days 31–100 = total - first30.

  TC: O(n) build, O(1) per query
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

vector<int> buildPrefix(vector<int> &arr)
{
    int n = arr.size();
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] + arr[i];
    return prefix;
}

int rangeSum(vector<int> &prefix, int l, int r)
{
    return prefix[r + 1] - prefix[l]; // sum of arr[l..r]
}

int main()
{
    vector<int> arr = {3, 0, -4, 6, 1, 2};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    auto prefix = buildPrefix(arr);

    cout << "Prefix array: ";
    for (int x : prefix) cout << x << " ";
    cout << "\n";

    cout << "Sum of arr[1..3]: " << rangeSum(prefix, 1, 3) << "\n"; // 0 + (-4) + 6 = 2
    cout << "Sum of arr[0..5]: " << rangeSum(prefix, 0, 5) << "\n"; // sum of all = 8
    cout << "Sum of arr[2..4]: " << rangeSum(prefix, 2, 4) << "\n"; // -4+6+1 = 3

    return 0;
}
