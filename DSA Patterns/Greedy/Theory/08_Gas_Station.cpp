/*
 * Gas Station - Circular Greedy
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int totalGas = 0, currentGas = 0, startStation = 0;

    for (int i = 0; i < (int)gas.size(); i++) {
        int net = gas[i] - cost[i];
        totalGas += net;
        currentGas += net;

        // If we can't reach the next station, reset and try starting from i+1
        if (currentGas < 0) {
            startStation = i + 1;
            currentGas = 0;
        }
    }

    // If total gas < total cost, no solution exists
    return totalGas >= 0 ? startStation : -1;
}
// gas=[1,2,3,4,5], cost=[3,4,5,1,2] → start at station 3

int main() {
    vector<int> g = {1, 2, 3, 4, 5}, c = {3, 4, 5, 1, 2}, g2 = {2, 3, 4}, c2 = {3, 4, 3};
    assert(canCompleteCircuit(g, c) == 3 && canCompleteCircuit(g2, c2) == -1);
    cout << "Gas Station: all checks passed\n";
    return 0;
}
