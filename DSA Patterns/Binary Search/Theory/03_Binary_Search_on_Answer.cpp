/*
 * Binary Search on Answer - The Most Powerful Concept
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Given arr[i] = bloom day of flower i
// Make m bouquets, each needs k adjacent flowers
// Find minimum days needed

bool canMake(vector<int>& arr, int m, int k, int days) {
    int bouquets = 0, consecutive = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] <= days) {
            consecutive++;
            if (consecutive == k) {
                bouquets++;
                consecutive = 0;
            }
        } else {
            consecutive = 0;
        }
    }
    return bouquets >= m;
}

int minDays(vector<int>& arr, int m, int k) {
    int lo = 1, hi = *max_element(arr.begin(), arr.end());
    int ans = -1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canMake(arr, m, k, mid)) {
            ans = mid;
            hi = mid - 1;  // try to do better (fewer days)
        } else {
            lo = mid + 1;
        }
    }

    return ans;
}

int main() {
    vector<int> bloom = {1, 10, 3, 10, 2};
    assert(minDays(bloom, 3, 1) == 3);
    assert(minDays(bloom, 3, 2) == -1);  // 6 flowers needed, only 5 exist
    cout << "Binary Search on Answer: all checks passed\n";
    return 0;
}
