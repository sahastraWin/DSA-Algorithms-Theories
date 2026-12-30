/*
 * Problem: There are N gas stations in a circle.
 * gas[i] = gas available at station i
 * cost[i] = gas needed to travel from station i to i+1
 * net[i] = gas[i] - cost[i]
 * Find the starting station index to complete the full circle.
 * If impossible return -1. Guaranteed unique solution if exists.
 *
 * Input:
 * gas  = [1, 2, 3, 4, 5]
 * cost = [3, 4, 5, 1, 2]
 * Output: 3
 *
 * Intuition:
 * - GREEDY OBSERVATION 1:
 *   If sum(gas) < sum(cost) → impossible (return -1)
 *   If sum(gas) >= sum(cost) → a solution always exists
 * - GREEDY OBSERVATION 2:
 *   Start from station 0, maintain running tank
 *   If tank goes negative at station i:
 *   → Can't start from any station 0..i (they all fail at i)
 *   → Try starting from i+1 (greedy reset)
 * - WHY i+1? If starting from 0..i all fail at some point ≤ i,
 *   starting fresh from i+1 is the only remaining option
 *   (and we know solution exists if total sum ≥ 0)
 *
 * EXCHANGE ARGUMENT:
 * Suppose solution starts at k > i+1.
 * Then starting at i+1 and reaching k requires non-negative tank
 * (since net[i+1] + ... + net[k-1] ≥ 0 by definition of k being optimal)
 * So i+1 also works → greedy choice is valid
 *
 * TC: O(N)
 * SC: O(1)
 */

#include <bits/stdc++.h>
using namespace std;

int gasStation(vector<int>& gas, vector<int>& cost) {
    int n = gas.size();
    int totalSurplus = 0, tank = 0, start = 0;

    for (int i = 0; i < n; i++) {
        int net = gas[i] - cost[i];
        tank += net;
        totalSurplus += net;

        if (tank < 0) {
            // Can't reach i+1 from current start → reset
            start = i + 1;
            tank = 0;
        }
    }
    return (totalSurplus >= 0) ? start : -1;
}

int main() {
    int n; cin >> n;
    vector<int> gas(n), cost(n);
    for (int i = 0; i < n; i++) cin >> gas[i];
    for (int i = 0; i < n; i++) cin >> cost[i];
    cout << gasStation(gas, cost) << "\n";

    /*
     * TC: O(N)
     * SC: O(1)
     */
}
