/*
 * QUESTION:
 * Count Distinct Substrings
 * Count all distinct substrings of a string s efficiently using
 * Suffix Array + LCP Array.
 * Input: String s
 * Output: Number of distinct substrings (excluding empty string)
 *
 * INTUITION:
 * Total substrings of s = n*(n+1)/2.
 * But many are duplicates. The LCP array tells us how many prefixes
 * are shared between consecutive suffixes in sorted order.
 *
 * Key Formula:
 *   distinct substrings = total_substrings - sum(lcp[i])
 *   = n*(n+1)/2 - sum(lcp[i])
 *
 * Why? Each suffix sa[i] contributes (n - sa[i]) substrings (all its prefixes).
 * But the first lcp[i] of those are already counted by sa[i-1].
 * So subtract lcp[i] for each i from 1 to n-1.
 *
 * Build Suffix Array using O(n log n) approach:
 * Sort suffixes by 1-char, then 2-char, then 4-char... prefixes using
 * radix sort / comparison with rank arrays.
 *
 * Build LCP array using Kasai's Algorithm in O(n):
 * Use the inverse suffix array to fill LCP in order of original positions.
 *
 * TC: O(n log n) for SA + O(n) for LCP + O(n) for count = O(n log n)
 * SC: O(n) — suffix array, rank, and LCP arrays
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSA(const string &s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    for (int i = 0; i < n; i++) sa[i] = i, rank_[i] = s[i];
    for (int gap = 1; gap < n; gap <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = a + gap < n ? rank_[a + gap] : -1;
            int rb = b + gap < n ? rank_[b + gap] : -1;
            return ra < rb;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i-1]] + (cmp(sa[i-1], sa[i]) ? 1 : 0);
        rank_ = tmp;
    }
    return sa;
}

vector<int> buildLCP(const string &s, const vector<int> &sa) {
    int n = s.size();
    vector<int> rank_(n), lcp(n, 0);
    for (int i = 0; i < n; i++) rank_[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (rank_[i] > 0) {
            int j = sa[rank_[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rank_[i]] = h;
            if (h > 0) h--;
        }
    }
    return lcp;
}

long long countDistinctSubstrings(const string &s) {
    int n = s.size();
    vector<int> sa = buildSA(s);
    vector<int> lcp = buildLCP(s, sa);
    long long total = (long long)n * (n + 1) / 2;
    for (int i = 0; i < n; i++) total -= lcp[i];
    return total;
}

int main() {
    cout << countDistinctSubstrings("abab") << "\n"; // 7
    cout << countDistinctSubstrings("aaa")  << "\n"; // 3
    return 0;
}
