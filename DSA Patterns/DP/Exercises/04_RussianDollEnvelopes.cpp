/*
=============================================================================
    DP PATTERN 4: RUSSIAN DOLL ENVELOPES
    Category: Linear DP (2D LIS)
    State: dp[i] after sorting by width
=============================================================================
INTUITION:
  You have envelopes with (width, height). Envelope A fits inside B if
  A.width < B.width AND A.height < B.height. Find the max nesting depth.

  REDUCTION TO LIS:
    1. Sort by width ascending. For equal widths, sort by height DESCENDING.
       (Descending height for equal widths prevents picking two with same width.)
    2. Run LIS on the heights only.

  WHY DESCENDING HEIGHT FOR EQUAL WIDTHS?
    If we sort heights ascending for equal widths, LIS might pick multiple
    envelopes with the same width (e.g., [3,3] and [3,4] would both be
    considered). By sorting heights descending for same width, at most one
    can appear in any increasing subsequence.

  TC: O(n log n)   SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

int maxEnvelopes(vector<pair<int,int>>& envelopes) {
    // Sort by width asc; for equal width, height desc
    sort(envelopes.begin(), envelopes.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second; // descending height for equal width
    });

    // LIS on heights using binary search
    vector<int> tails;
    for (auto& [w, h] : envelopes) {
        auto it = lower_bound(tails.begin(), tails.end(), h);
        if (it == tails.end()) tails.push_back(h);
        else                   *it = h;
    }
    return tails.size();
}

int main() {
    vector<pair<int,int>> env1 = {{5,4},{6,4},{6,7},{2,3}};
    cout << "Envelopes [(5,4),(6,4),(6,7),(2,3)]: "
         << maxEnvelopes(env1) << "\n"; // Expected: 3  ->  (2,3) < (5,4) < (6,7)

    vector<pair<int,int>> env2 = {{1,1},{1,1},{1,1}};
    cout << "Envelopes [(1,1),(1,1),(1,1)]:       "
         << maxEnvelopes(env2) << "\n"; // Expected: 1

    vector<pair<int,int>> env3 = {{1,2},{2,3},{3,4},{3,5},{4,5},{5,5},{5,6},{6,7},{7,8}};
    cout << "Envelopes (larger set):              "
         << maxEnvelopes(env3) << "\n"; // Expected: 6

    return 0;
}
