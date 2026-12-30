/*
 * Problem: Given arrival and departure times of N trains at a station,
 * find the minimum number of platforms needed so no train waits.
 *
 * Input:
 * N = 6
 * Arrival:   {900, 940, 950, 1100, 1500, 1800}
 * Departure: {910, 1200, 1120, 1130, 1900, 2000}
 *
 * Output: 3
 *
 * Intuition:
 * - GREEDY INSIGHT: Sort arrivals and departures separately
 *   Then use two-pointer technique
 * - At any moment, platforms needed = trains currently AT station
 * - A train is at station from arrival to departure (inclusive)
 * - Process events (arrivals/departures) in chronological order:
 *   → Arrival: need one more platform (platforms++)
 *   → Departure: free one platform (platforms--)
 * - Track maximum platforms needed at any point
 *
 * WHY THIS IS GREEDY:
 * - We greedily assign the earliest departing train to free a platform
 * - Sorting separates the decisions optimally
 * - No DP needed: the greedy ordering is provably optimal
 *   (Exchange argument: any reordering only increases max platforms)
 *
 * TC: O(N log N)
 * SC: O(1) extra (sort in-place)
 */

#include <bits/stdc++.h>
using namespace std;

int minPlatforms(vector<int>& arr, vector<int>& dep) {
    int n = arr.size();
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());

    int platforms = 1, maxPlatforms = 1;
    int i = 1, j = 0;  // i = arrival pointer, j = departure pointer

    while (i < n && j < n) {
        if (arr[i] <= dep[j]) {
            // New train arrives before earliest departure → need one more platform
            platforms++;
            i++;
        } else {
            // A train departs → free one platform
            platforms--;
            j++;
        }
        maxPlatforms = max(maxPlatforms, platforms);
    }
    return maxPlatforms;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n), dep(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    for (int i = 0; i < n; i++) cin >> dep[i];
    cout << minPlatforms(arr, dep) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(1)
     */
}
