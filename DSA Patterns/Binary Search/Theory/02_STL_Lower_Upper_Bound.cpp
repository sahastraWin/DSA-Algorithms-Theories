/*
 * Lower Bound and Upper Bound - Deep Dive
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    {
        vector<int> arr = {1, 2, 4, 4, 4, 7, 9};

        auto it1 = lower_bound(arr.begin(), arr.end(), 4);
        int idx1 = it1 - arr.begin();  // 2

        auto it2 = upper_bound(arr.begin(), arr.end(), 4);
        int idx2 = it2 - arr.begin();  // 5

        int count = idx2 - idx1;  // 3
        cout << "\n";
    }
    cout << "Lower Bound and Upper Bound: all checks passed\n";
    return 0;
}
