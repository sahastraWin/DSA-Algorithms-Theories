/*
 * QUESTION:
 * LCP Array — Kasai's Algorithm
 * Build the Longest Common Prefix array in O(n) given the suffix array.
 * lcp[i] = length of the longest common prefix between suffix sa[i] and sa[i-1].
 * Input: String s, Suffix Array sa
 * Output: LCP array
 *
 * INTUITION:
 * Naive: compare adjacent suffixes in sa directly → O(n^2) worst case.
 *
 * Kasai's Key Observation (LCP Lemma):
 * If suffix starting at position i has LCP of length h with its predecessor
 * in the suffix array, then suffix starting at (i+1) has LCP of at least (h-1)
 * with ITS predecessor in the suffix array.
 *
 * Why? Removing the first character from both suffixes reduces their LCP by at most 1.
 * The relative order of suffix[i+1] and its SA neighbor follows from suffix[i]'s order.
 *
 * Algorithm:
 * Build inverse SA: rank[sa[i]] = i.
 * Iterate through original positions i = 0..n-1 (NOT sorted order):
 *   If rank[i] == 0: lcp[0] = 0, h = 0.
 *   Else: let j = sa[rank[i]-1] (prev suffix in SA).
 *   Extend h while s[i+h] == s[j+h].
 *   Set lcp[rank[i]] = h.
 *   Decrement h by 1 (for next iteration — the LCP lemma).
 *
 * h never decreases by more than 1, but can increase many times → O(n) total.
 *
 * TC: O(n) — h is incremented at most n times total, decremented at most n times
 * SC: O(n) — rank (inverse SA) and lcp arrays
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
            int ra = (a+gap<n)?rank_[a+gap]:-1, rb = (b+gap<n)?rank_[b+gap]:-1;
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
            while (i + h < n && j + h < n && s[i+h] == s[j+h]) h++;
            lcp[rank_[i]] = h;
            if (h > 0) h--;
        }
    }
    return lcp;
}

int main() {
    string s = "banana";
    vector<int> sa = buildSuffixArray(s);
    vector<int> lcp = buildLCP(s, sa);
    cout << "SA\tLCP\tSuffix\n";
    for (int i = 0; i < (int)sa.size(); i++)
        cout << sa[i] << "\t" << lcp[i] << "\t" << s.substr(sa[i]) << "\n";
    return 0;
}
