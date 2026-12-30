/*
 * Fractional Knapsack - Greedy Beats DP Here
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

double fractionalKnapsack(vector<pair<int,int>>& items, int W) {
    // items[i] = {value, weight}
    // Sort by value/weight ratio descending
    sort(items.begin(), items.end(), [](auto& a, auto& b) {
        return (double)a.first / a.second > (double)b.first / b.second;
    });

    double totalValue = 0.0;
    int remaining = W;

    for (auto& [val, wt] : items) {
        if (remaining <= 0) break;

        if (wt <= remaining) {
            totalValue += val;          // take whole item
            remaining -= wt;
        } else {
            totalValue += (double)val * remaining / wt;  // take fraction
            remaining = 0;
        }
    }

    return totalValue;
}
// Time: O(n log n)
// Space: O(1) extra

int main() {
    vector<pair<int,int>> items = {{60, 10}, {100, 20}, {120, 30}};
    assert(fabs(fractionalKnapsack(items, 50) - 240) < 1e-9);
    cout << "Fractional Knapsack: all checks passed\n";
    return 0;
}
