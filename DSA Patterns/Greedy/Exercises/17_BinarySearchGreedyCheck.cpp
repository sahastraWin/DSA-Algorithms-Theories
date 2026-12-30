/*
=============================================================================
        GREEDY PATTERN 17: GREEDY AS CHECK IN BINARY SEARCH
=============================================================================
INTUITION:
  Binary search on the ANSWER combined with a GREEDY FEASIBILITY CHECK.

  PATTERN:
    "Find the minimum/maximum X such that some condition holds."
    Binary search on X. For each candidate X, use a greedy check
    to determine if X is feasible.

  WHY GREEDY CHECK?
    Checking if a given value X is feasible is much easier than
    finding the optimal X directly. The greedy check exploits problem structure.

  EXAMPLES BELOW:
    1. Split array into k parts, minimize the maximum part-sum.
       Binary search on the max-sum. Greedy: greedily fill parts
       without exceeding the limit. Count parts needed <= k?

    2. Place k cows in stalls at given positions, maximize minimum distance.
       Binary search on the distance. Greedy: place first cow, then always
       place next at distance >= d. Count placements >= k?

  TC: O(n log(sum)) or O(n log(range)) — O(n) greedy check x O(log) binary search
  SC: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

// ---- Example 1: Split array into at most k parts, minimize max part-sum ----

bool canSplit(vector<int>& arr, int k, int maxSum) {
    int parts = 1, current = 0;
    for (int x : arr) {
        if (x > maxSum) return false; // single element exceeds limit
        if (current + x > maxSum) { parts++; current = x; }
        else                        current += x;
    }
    return parts <= k;
}

int splitArrayMinMax(vector<int>& arr, int k) {
    int lo = *max_element(arr.begin(), arr.end());
    int hi = 0; for (int x : arr) hi += x;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canSplit(arr, k, mid)) hi = mid;
        else                       lo = mid + 1;
    }
    return lo;
}

// ---- Example 2: Place k cows in stalls, maximize minimum distance ----

bool canPlace(vector<int>& stalls, int k, int minDist) {
    int count = 1, last = stalls[0];
    for (int i = 1; i < (int)stalls.size(); i++) {
        if (stalls[i] - last >= minDist) { count++; last = stalls[i]; }
        if (count >= k) return true;
    }
    return false;
}

int aggressiveCows(vector<int>& stalls, int k) {
    sort(stalls.begin(), stalls.end());
    int lo = 1, hi = stalls.back() - stalls.front();
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (canPlace(stalls, k, mid)) lo = mid;
        else                          hi = mid - 1;
    }
    return lo;
}

int main() {
    vector<int> arr = {7, 2, 5, 10, 8};
    cout << "Split array min-max (k=2): " << splitArrayMinMax(arr, 2) << "\n"; // Expected: 18

    vector<int> stalls = {1, 2, 8, 4, 9};
    cout << "Aggressive cows (k=3):    " << aggressiveCows(stalls, 3) << "\n"; // Expected: 3

    return 0;
}
