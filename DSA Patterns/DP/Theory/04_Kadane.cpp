/*
 * Maximum Subarray - Kadane's Algorithm
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int maxSubarray(vector<int>& arr) {
    int currMax = arr[0], globalMax = arr[0];
    for (int i = 1; i < (int)arr.size(); i++) {
        currMax = max(arr[i], currMax + arr[i]);
        globalMax = max(globalMax, currMax);
    }
    return globalMax;
}

int main() {
    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4}, b = {-3, -1, -2};
    assert(maxSubarray(a) == 6 && maxSubarray(b) == -1);
    cout << "Maximum Subarray: all checks passed\n";
    return 0;
}
