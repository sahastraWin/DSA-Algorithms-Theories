/*
 * Activity Selection - The Canonical Greedy Problem
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int activitySelection(vector<pair<int,int>>& activities) {
    // Sort by end time
    sort(activities.begin(), activities.end(), [](auto& a, auto& b) {
        return a.second < b.second;
    });

    int count = 1;
    int lastEnd = activities[0].second;

    for (int i = 1; i < (int)activities.size(); i++) {
        if (activities[i].first >= lastEnd) {
            count++;
            lastEnd = activities[i].second;
        }
    }

    return count;
}
// Time: O(n log n) for sort + O(n) for scan = O(n log n)
// Space: O(1) extra

int main() {
    vector<pair<int,int>> a = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {8, 9}, {5, 9}};
    assert(activitySelection(a) == 3);
    cout << "Activity Selection: all checks passed\n";
    return 0;
}
