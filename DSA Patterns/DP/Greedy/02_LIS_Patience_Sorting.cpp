/*
 * Problem: Same LIS problem but solve in O(N log N)
 * using Greedy + Binary Search (Patience Sorting idea)
 *
 * Input:
 * N = 8
 * arr = [10, 9, 2, 5, 3, 7, 101, 18]
 *
 * Output: 4
 *
 * Intuition (Greedy + Binary Search):
 * - Maintain array 'tails' where tails[i] = SMALLEST possible
 *   tail element of all increasing subsequences of length i+1
 * - WHY smallest tail? Because a smaller tail gives MORE chances
 *   for future elements to extend the subsequence (greedy!)
 * - For each new element x:
 *   → If x > tails.back(): x extends the longest subsequence → append
 *   → Else: find the FIRST tail >= x using binary search
 *     Replace it with x (x is smaller = better tail, same length!)
 * - Length of 'tails' array at any point = current LIS length
 *
 * CRITICAL: 'tails' does NOT store the actual LIS!
 * It only gives the correct LENGTH.
 * To reconstruct: use parent array (see below)
 *
 * Example walkthrough:
 * arr = [10, 9, 2, 5, 3, 7, 101, 18]
 * tails = []
 * x=10: tails=[10]
 * x=9:  replace 10 with 9 → tails=[9]
 * x=2:  replace 9 with 2  → tails=[2]
 * x=5:  append            → tails=[2,5]
 * x=3:  replace 5 with 3  → tails=[2,3]
 * x=7:  append            → tails=[2,3,7]
 * x=101:append            → tails=[2,3,7,101]
 * x=18: replace 101 w 18  → tails=[2,3,7,18]
 * Length = 4 ✓
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

int lisGreedy(vector<int>& arr) {
    int n = arr.size();
    vector<int> tails;  // tails[i] = smallest tail of IS of length i+1

    for (int i = 0; i < n; i++) {
        int x = arr[i];

        // Binary search: first index in tails where tails[idx] >= x
        int lo = 0, hi = tails.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (tails[mid] < x) lo = mid + 1;
            else hi = mid;
        }
        // lo = position to place x
        if (lo == (int)tails.size())
            tails.push_back(x);   // x extends longest subsequence
        else
            tails[lo] = x;        // x is better tail for length lo+1
    }
    return tails.size();
}

// Using STL lower_bound (cleaner):
int lisSTL(vector<int>& arr) {
    vector<int> tails;
    for (int x : arr) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}

// Reconstruct actual LIS using parent tracking
vector<int> reconstructLIS(vector<int>& arr) {
    int n = arr.size();
    vector<int> tails, tailIdx, parent(n, -1), idx(n);

    for (int i = 0; i < n; i++) {
        int x = arr[i];
        int pos = lower_bound(tails.begin(), tails.end(), x) - tails.begin();

        if (pos == (int)tails.size()) {
            tails.push_back(x);
            tailIdx.push_back(i);
        } else {
            tails[pos] = x;
            tailIdx[pos] = i;
        }
        idx[i] = pos;
        if (pos > 0) parent[i] = tailIdx[pos - 1];
    }

    // Trace back from last element of LIS
    vector<int> lis;
    int cur = tailIdx.back();
    while (cur != -1) {
        lis.push_back(arr[cur]);
        cur = parent[cur];
    }
    reverse(lis.begin(), lis.end());
    return lis;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << lisGreedy(arr) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
