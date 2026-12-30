/*
=============================================================================
        GREEDY PATTERN 9: GAS STATION PROBLEM
=============================================================================
INTUITION:
  n gas stations in a circle. gas[i] = fuel at station i.
  cost[i] = fuel needed to travel from i to i+1.
  Find a starting station from which you can complete the circuit.
  (If a solution exists, it's unique.)

  KEY INSIGHT:
    1. If sum(gas) >= sum(cost), a solution EXISTS.
    2. GREEDY: start candidate at station 0. Track cumulative tank.
       If tank goes negative, reset: new candidate is the NEXT station.

  WHY RESET AT NEXT STATION?
    If you can't reach station j from current candidate i,
    then you can't reach j from any station between i and j either.

  TC: O(n) — single pass
  SC: O(1)
*/

#include <bits/stdc++.h>
using namespace std;

int gasStation(vector<int>& gas, vector<int>& cost) {
    int n = gas.size();
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < n; i++) {
        int net = gas[i] - cost[i];
        tank  += net;
        total += net;
        if (tank < 0) {
            start = i + 1; // try starting from next station
            tank  = 0;
        }
    }
    return total >= 0 ? start : -1; // -1 if impossible
}

int main() {
    vector<int> gas  = {1, 2, 3, 4, 5};
    vector<int> cost = {3, 4, 5, 1, 2};
    cout << "Start station: " << gasStation(gas, cost) << "\n"; // Expected: 3

    vector<int> gas2  = {2, 3, 4};
    vector<int> cost2 = {3, 4, 3};
    cout << "Start station: " << gasStation(gas2, cost2) << "\n"; // Expected: -1 (impossible)

    return 0;
}
