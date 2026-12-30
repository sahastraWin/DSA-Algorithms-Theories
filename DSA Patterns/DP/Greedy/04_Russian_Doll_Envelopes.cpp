/*
 * Problem: You have N envelopes with width W and height H.
 * An envelope can fit inside another if BOTH W and H are strictly smaller.
 * Find the maximum number of envelopes you can nest (Russian doll style).
 *
 * Input:
 * N = 5
 * Envelopes: {5,4}, {6,4}, {6,7}, {2,3}, {1,2}
 *
 * Output: 4
 * Nesting: {1,2} → {2,3} → {5,4}? 2<5 and 3<4 ✓ → {6,7}? 5<6 and 4<7 ✓
 * So: {1,2}→{2,3}→{5,4}→{6,7} = 4 envelopes ✓
 *
 * Intuition:
 * - This is 2D LIS: find longest chain where both dimensions increase
 * - GREEDY KEY INSIGHT:
 *   Sort by WIDTH ascending, then HEIGHT DESCENDING (for same width)
 *   Why descending height for same width?
 *   → If two envelopes have same width, one can't fit inside the other
 *   → By sorting height DESC for same width, LIS on heights
 *     will NEVER pick two envelopes with same width (since heights decrease)
 *   → This reduces 2D problem to 1D LIS on heights!
 *
 * Example sort: {1,2},{2,3},{5,4},{6,7},{6,4}
 * After sort by (W asc, H desc): {1,2},{2,3},{5,4},{6,7},{6,4}
 * Heights: [2, 3, 4, 7, 4]
 * LIS of heights: [2,3,4,7] = length 4 ✓
 * Note: we can't pick both {6,7} and {6,4} since after sort
 * {6,7} comes before {6,4}, and 4 < 7 so 4 would replace 7 in tails
 * → correctly prevents using same-width envelopes
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

int maxEnvelopes(vector<pair<int,int>>& envelopes) {
    // GREEDY SORT: width asc, height DESC for same width
    sort(envelopes.begin(), envelopes.end(), [](const pair<int,int>& a,
                                                const pair<int,int>& b) {
        if (a.first == b.first) return a.second > b.second; // DESC height
        return a.first < b.first;  // ASC width
    });

    // LIS on heights using greedy + binary search
    vector<int> tails;
    for (auto& [w, h] : envelopes) {
        auto it = lower_bound(tails.begin(), tails.end(), h);
        if (it == tails.end()) tails.push_back(h);
        else *it = h;
    }
    return tails.size();
}

int main() {
    int n; cin >> n;
    vector<pair<int,int>> env(n);
    for (int i = 0; i < n; i++) cin >> env[i].first >> env[i].second;
    cout << maxEnvelopes(env) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
