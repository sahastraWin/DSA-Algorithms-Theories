/*
=============================================================================
        GREEDY PATTERN 2: FRACTIONAL KNAPSACK
=============================================================================
INTUITION:
  Items have weight and value. Knapsack capacity = W.
  Unlike 0/1 Knapsack, you can take FRACTIONS of items.

  GREEDY CHOICE: always take as much as possible of the item with the
  HIGHEST VALUE-TO-WEIGHT RATIO (value per unit weight).

  ALGORITHM:
    1. Sort items by (value / weight) descending.
    2. Greedily take full items as long as capacity allows.
    3. For the first item that doesn't fully fit, take a fraction.

  TC: O(n log n) — sort dominates
  SC: O(n) — items array
*/

#include <bits/stdc++.h>
using namespace std;

double fractionalKnapsack(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<pair<double,int>> items(n);
    for (int i = 0; i < n; i++)
        items[i] = {(double)val[i] / wt[i], i};
    sort(items.begin(), items.end(), greater<pair<double,int>>());

    double totalValue = 0.0;
    int remaining = W;

    for (auto& [ratio, idx] : items) {
        if (remaining <= 0) break;
        if (wt[idx] <= remaining) {
            totalValue += val[idx];
            remaining  -= wt[idx];
        } else {
            totalValue += ratio * remaining;
            remaining   = 0;
        }
    }
    return totalValue;
}

int main() {
    vector<int> wt  = {10, 20, 30};
    vector<int> val = {60, 100, 120};
    int W = 50;

    cout << fixed << setprecision(2);
    cout << "Max value (W=50): " << fractionalKnapsack(wt, val, W) << "\n"; // Expected: 240.00

    return 0;
}
