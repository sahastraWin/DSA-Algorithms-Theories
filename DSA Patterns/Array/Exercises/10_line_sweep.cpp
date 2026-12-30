/*
=============================================================================
  LINE SWEEP — Count overlapping intervals / events
=============================================================================
  INTUITION:
  Imagine sweeping a vertical line from left to right across the number line.
  At each "start" event, increment a counter.
  At each "end" event, decrement a counter.
  The maximum counter value during the sweep = max overlapping intervals.

  Think: counting how many meetings are happening at any given time —
  each meeting start adds 1 person in the room, each end removes 1.

  TC: O(n log n)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

int maxOverlap(vector<pair<int, int>> &intervals)
{
    vector<pair<int, int>> events;
    for (int i = 0; i < (int)intervals.size(); i++)
    {
        events.push_back({intervals[i].first, 1});   // start event
        events.push_back({intervals[i].second, -1}); // end event
    }
    sort(events.begin(), events.end());

    int cur = 0, maxCount = 0;
    for (int i = 0; i < (int)events.size(); i++)
    {
        cur += events[i].second;
        maxCount = max(maxCount, cur);
    }
    return maxCount;
}

int main()
{
    vector<pair<int, int>> intervals = {{1, 4}, {2, 5}, {7, 9}};
    cout << "Intervals: ";
    for (auto &p : intervals)
        cout << "[" << p.first << "," << p.second << "] ";
    cout << "\n";
    cout << "Max overlapping at any point: " << maxOverlap(intervals) << "\n";
    // Expected: 2 (intervals [1,4] and [2,5] overlap)

    vector<pair<int, int>> intervals2 = {{1, 3}, {2, 4}, {3, 6}, {4, 8}};
    cout << "\nIntervals: ";
    for (auto &p : intervals2)
        cout << "[" << p.first << "," << p.second << "] ";
    cout << "\n";
    cout << "Max overlapping at any point: " << maxOverlap(intervals2) << "\n";

    return 0;
}
