/*
 * Interval Problems - The Greedy Sweet Spot
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Given intervals, find minimum number to cover [start, end]
int minIntervalsToCover(vector<pair<int,int>>& intervals, int start, int end) {
    sort(intervals.begin(), intervals.end()); // sort by start
    int count = 0, curr = start;
    int i = 0, n = intervals.size();

    while (curr < end) {
        int farthest = curr;

        // Among all intervals that start ≤ curr, pick the one that ends farthest
        while (i < n && intervals[i].first <= curr) {
            farthest = max(farthest, intervals[i].second);
            i++;
        }

        if (farthest == curr) return -1;  // can't extend — gap exists

        curr = farthest;
        count++;
    }

    return count;
}

// Balloons = intervals [xstart, xend]. Arrow at x bursts all balloons where xstart ≤ x ≤ xend
// Find minimum arrows.

int findMinArrowShots(vector<vector<int>>& points) {
    if (points.empty()) return 0;

    // Sort by end coordinate
    sort(points.begin(), points.end(), [](auto& a, auto& b) {
        return a[1] < b[1];
    });

    int arrows = 1;
    int arrowPos = points[0][1];  // shoot at end of first balloon

    for (int i = 1; i < (int)points.size(); i++) {
        // If current balloon starts AFTER the arrow position, need new arrow
        if (points[i][0] > arrowPos) {
            arrows++;
            arrowPos = points[i][1];  // shoot at end of this balloon
        }
        // Else: current arrow already bursts this balloon
    }

    return arrows;
}
// [1,6],[2,8],[7,12],[10,16] → 2 arrows (at 6 and 12)

int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // Sort by end time — same as activity selection
    sort(intervals.begin(), intervals.end(), [](auto& a, auto& b) {
        return a[1] < b[1];
    });

    int removed = 0;
    int lastEnd = intervals[0][1];

    for (int i = 1; i < (int)intervals.size(); i++) {
        if (intervals[i][0] < lastEnd) {
            // Overlap! Remove the one with later end (current one — since sorted by end,
            // we keep the earlier-ending one which is already recorded in lastEnd)
            removed++;
            // Don't update lastEnd — we're keeping the earlier-ending interval
        } else {
            lastEnd = intervals[i][1];
        }
    }

    return removed;
}
// Answer = total intervals - maximum non-overlapping intervals (Activity Selection)

int minMeetingRooms(vector<vector<int>>& intervals) {
    vector<int> starts, ends;

    for (auto& iv : intervals) {
        starts.push_back(iv[0]);
        ends.push_back(iv[1]);
    }

    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());

    int rooms = 0, maxRooms = 0;
    int i = 0, j = 0;
    int n = intervals.size();

    while (i < n) {
        if (starts[i] < ends[j]) {
            rooms++;           // new meeting starts before any ends → need new room
            i++;
        } else {
            rooms--;           // a meeting ends before next starts → free a room
            j++;
        }
        maxRooms = max(maxRooms, rooms);
    }

    return maxRooms;
}
// [[0,30],[5,10],[15,20]] → 2 rooms

int main() {
    vector<pair<int,int>> iv = {{0, 3}, {2, 6}, {5, 10}, {1, 4}};
    assert(minIntervalsToCover(iv, 0, 10) == 3);
    vector<vector<int>> b = {{10, 16}, {2, 8}, {1, 6}, {7, 12}};
    assert(findMinArrowShots(b) == 2);
    vector<vector<int>> e = {{1, 2}, {2, 3}, {3, 4}, {1, 3}};
    assert(eraseOverlapIntervals(e) == 1);
    vector<vector<int>> m = {{0, 30}, {5, 10}, {15, 20}};
    assert(minMeetingRooms(m) == 2);
    cout << "Interval Problems: all checks passed\n";
    return 0;
}
