/*
=============================================================================
        GREEDY PATTERN 1: ACTIVITY SELECTION
=============================================================================
INTUITION:
  Given n activities each with a start time and finish time, select the
  MAXIMUM number of non-overlapping activities.

  GREEDY CHOICE: always pick the activity that FINISHES EARLIEST among
  those compatible with the last selected activity.

  WHY EARLIEST FINISH TIME?
    Finishing earliest leaves the most room for future activities.

  ALGORITHM:
    1. Sort activities by finish time.
    2. Always select the activity with the next earliest finish time
       that starts AFTER the last selected activity ends.

  TC: O(n log n) — dominated by sort; O(n) scan after
  SC: O(1) extra (in-place sort)
*/

#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;

// Returns count of max non-overlapping activities
int activitySelection(vector<pii>& activities) {
    sort(activities.begin(), activities.end(),
         [](const pii& a, const pii& b){ return a.second < b.second; });

    int count = 1;
    int lastFinish = activities[0].second;

    for (int i = 1; i < (int)activities.size(); i++) {
        if (activities[i].first >= lastFinish) {
            count++;
            lastFinish = activities[i].second;
        }
    }
    return count;
}

// Returns indices of selected activities (0-indexed after sort)
vector<int> activitySelectionIndices(vector<pii>& activities) {
    sort(activities.begin(), activities.end(),
         [](const pii& a, const pii& b){ return a.second < b.second; });
    vector<int> selected = {0};
    int lastFinish = activities[0].second;
    for (int i = 1; i < (int)activities.size(); i++) {
        if (activities[i].first >= lastFinish) {
            selected.push_back(i);
            lastFinish = activities[i].second;
        }
    }
    return selected;
}

int main() {
    // Each activity: (start, finish)
    vector<pii> acts = {{1,4},{3,5},{0,6},{5,7},{3,9},{5,9},{6,10},{8,11},{8,12},{2,14},{12,16}};
    cout << "Max activities: " << activitySelection(acts) << "\n"; // Expected: 4

    vector<pii> acts2 = {{1,4},{3,5},{0,6},{5,7},{3,9},{5,9},{6,10},{8,11},{8,12},{2,14},{12,16}};
    auto indices = activitySelectionIndices(acts2);
    cout << "Selected indices (after sort by finish): ";
    for (int i : indices) cout << i << " ";
    cout << "\n";

    return 0;
}
