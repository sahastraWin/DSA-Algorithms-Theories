/*
=============================================================================
  MERGE INTERVALS
=============================================================================
  INTUITION:
  Sort intervals by start time.
  Maintain a "current" merged interval.
  For each next interval:
    - If it overlaps the current (next.start <= current.end), extend current.end.
    - Otherwise, push current to result and start a new current.

  Think: merging overlapping time slots in a calendar.

  TC: O(n log n)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

vector<pair<int, int>> mergeIntervals(vector<pair<int, int>> &intervals)
{
    sort(intervals.begin(), intervals.end());
    vector<pair<int, int>> result;

    for (int i = 0; i < (int)intervals.size(); i++)
    {
        if (result.empty() || intervals[i].first > result.back().second)
        {
            result.push_back(intervals[i]);
        }
        else
        {
            result.back().second = max(result.back().second, intervals[i].second);
        }
    }
    return result;
}

int main()
{
    vector<pair<int, int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    cout << "Input Intervals: ";
    for (auto &p : intervals)
        cout << "[" << p.first << "," << p.second << "] ";
    cout << "\n";

    auto merged = mergeIntervals(intervals);
    cout << "Merged Intervals: ";
    for (auto &p : merged)
        cout << "[" << p.first << "," << p.second << "] ";
    cout << "\n";
    // Expected: [1,6] [8,10] [15,18]

    vector<pair<int, int>> intervals2 = {{1, 4}, {4, 5}};
    cout << "\nInput Intervals: ";
    for (auto &p : intervals2)
        cout << "[" << p.first << "," << p.second << "] ";
    cout << "\n";

    auto merged2 = mergeIntervals(intervals2);
    cout << "Merged Intervals: ";
    for (auto &p : merged2)
        cout << "[" << p.first << "," << p.second << "] ";
    cout << "\n";
    // Expected: [1,5]

    return 0;
}
