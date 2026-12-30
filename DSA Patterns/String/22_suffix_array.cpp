/*
 * QUESTION:
 * Suffix Array — O(n log n) Construction
 * Build a lexicographically sorted array of all suffixes of string s.
 * sa[i] = starting index of the i-th smallest suffix.
 * Input: String s
 * Output: Suffix array sa[]
 *
 * INTUITION:
 * Naive: sort all n suffixes by string comparison → O(n^2 log n). Too slow.
 *
 * Efficient approach: Prefix Doubling (DC3-like idea without DC3 complexity):
 * Round 0: Sort suffixes by their first 1 character.
 *           Assign rank based on sort order.
 * Round 1: Sort suffixes by (rank[i], rank[i+1]) — first 2 chars.
 *           Update ranks using the new order.
 * Round k: Sort by (rank[i], rank[i+2^(k-1)]) — first 2^k chars.
 *           Update ranks.
 * Stop when all ranks are distinct (sa is fully determined).
 *
 * At each round, rank[i] encodes the relative order of suffix[i] among
 * all suffixes, looking at the first 2^k characters.
 * Since we double the look-ahead each time, we converge in O(log n) rounds.
 * Each round's sort: O(n log n) using std::sort.
 *
 * Total: O(n log^2 n) with std::sort; O(n log n) with radix sort.
 *
 * TC: O(n log^2 n) — log n rounds × O(n log n) sort per round
 * SC: O(n) — rank, sa, tmp arrays
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSuffixArray(const string &s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    for (int i = 0; i < n; i++) sa[i] = i, rank_[i] = s[i];

    for (int gap = 1; gap < n; gap <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = (a + gap < n) ? rank_[a + gap] : -1;
            int rb = (b + gap < n) ? rank_[b + gap] : -1;
            return ra < rb;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i-1]] + (cmp(sa[i-1], sa[i]) ? 1 : 0);
        rank_ = tmp;
        if (rank_[sa[n-1]] == n-1) break; // all ranks distinct
    }
    return sa;
}

int main() {
    string s = "banana";
    vector<int> sa = buildSuffixArray(s);
    cout << "Suffix Array:\n";
    for (int i = 0; i < (int)sa.size(); i++)
        cout << sa[i] << " → " << s.substr(sa[i]) << "\n";
    // 5 3 1 0 4 2
    // a → "a"
    // ana → "ana"
    // anana → "anana"
    // banana → "banana"
    // na → "na"
    // nana → "nana"
    return 0;
}
