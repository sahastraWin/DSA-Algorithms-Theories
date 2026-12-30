/*
=============================================================================
  INTERPOLATION SEARCH
=============================================================================
  INTUITION:
  Binary search always probes the MIDDLE of [lo, hi].
  But what if data is UNIFORMLY DISTRIBUTED? We can estimate the position!

  Instead of mid = (lo + hi) / 2, use:
    pos = lo + (target - arr[lo]) * (hi - lo) / (arr[hi] - arr[lo])

  This is like "proportional guessing": if target is close to arr[lo],
  the probe is near the start; if close to arr[hi], near the end.

  Think: searching for "Smith" in a phone book, you open near the end;
  for "Adams", you open near the beginning. You naturally estimate the
  position based on the value.

  For UNIFORM data: O(log log n) expected comparisons.
  For non-uniform data: can degrade to O(n) worst case.

  TC: O(log log n) average (uniform data), O(n) worst case
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int interpolationSearch(vector<int>& arr, int target) {
    int lo = 0, hi = (int)arr.size() - 1;
    int iterations = 0;

    while (lo <= hi && target >= arr[lo] && target <= arr[hi]) {
        iterations++;
        if (lo == hi) {
            if (arr[lo] == target) return lo;
            return -1;
        }
        // Estimate position proportionally
        int pos = lo + (long long)(target - arr[lo]) * (hi - lo)
                      / (arr[hi] - arr[lo]);
        if (arr[pos] == target) {
            cout << "  (found in " << iterations << " step(s))\n";
            return pos;
        }
        else if (arr[pos] < target) lo = pos + 1;
        else                        hi = pos - 1;
    }
    return -1;
}

int main() {
    cout << "===== Interpolation Search on Uniformly Distributed Data =====\n";
    vector<int> uniform = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    cout << "Array: ";
    for (int x : uniform) cout << x << " ";
    cout << "\n\n";

    for (int t : {10, 50, 70, 100, 35}) {
        cout << "Search " << t << ": ";
        int idx = interpolationSearch(uniform, t);
        if (idx != -1) cout << "index " << idx << "\n";
        else           cout << "not found\n";
    }

    cout << "\n===== Comparison: Binary vs Interpolation =====\n";
    // Large uniform array
    int N = 1000;
    vector<int> large(N);
    for (int i = 0; i < N; i++) large[i] = i * 10; // 0, 10, 20, ..., 9990

    cout << "Array of " << N << " elements (0, 10, 20, ..., 9990)\n";
    cout << "Searching for 70 (near start): ";
    interpolationSearch(large, 70);

    cout << "Searching for 4990 (middle): ";
    interpolationSearch(large, 4990);

    cout << "Searching for 9980 (near end): ";
    interpolationSearch(large, 9980);

    return 0;
}
