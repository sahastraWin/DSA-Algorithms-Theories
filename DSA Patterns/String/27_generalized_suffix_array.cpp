/*
 * QUESTION:
 * Generalized Suffix Array
 * Extend the suffix array to handle multiple strings simultaneously.
 * Useful for problems like: longest common substring of k strings,
 * pattern matching across a corpus, etc.
 * Input: Multiple strings s1, s2, ..., sk
 * Output: Unified suffix array over all strings with string-origin tracking
 *
 * INTUITION:
 * Concatenate all strings with unique separator characters that are
 * lexicographically smaller than any real character:
 *   combined = s1 + "$" + s2 + "#" + s3 + ...
 * Each separator is unique and smaller than alphabet chars.
 * Separators prevent cross-string suffix matching.
 *
 * Build a regular suffix array on the combined string.
 * Each suffix sa[i] now belongs to some original string:
 *   Find which string by comparing sa[i] with the cumulative lengths.
 *
 * Generalized SA enables:
 * - Longest Common Substring of k strings: find max LCP range where
 *   k distinct string IDs appear among the suffixes (sliding window on SA+LCP).
 * - Pattern matching: search pattern in combined SA.
 *
 * The key insight: suffix array already gives us lexicographic order.
 * The LCP array still works — we just ignore pairs crossing separator chars.
 *
 * TC: O(N log^2 N) where N = total length of all strings
 * SC: O(N) — for combined string, SA, and LCP arrays
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSA(const string &s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    for (int i=0;i<n;i++) sa[i]=i, rank_[i]=s[i];
    for (int gap=1;gap<n;gap<<=1) {
        auto cmp=[&](int a,int b){
            if(rank_[a]!=rank_[b]) return rank_[a]<rank_[b];
            int ra=(a+gap<n)?rank_[a+gap]:-1, rb=(b+gap<n)?rank_[b+gap]:-1;
            return ra<rb;
        };
        sort(sa.begin(),sa.end(),cmp);
        tmp[sa[0]]=0;
        for(int i=1;i<n;i++) tmp[sa[i]]=tmp[sa[i-1]]+(cmp(sa[i-1],sa[i])?1:0);
        rank_=tmp;
    }
    return sa;
}

struct GeneralizedSA {
    string combined;
    vector<int> sa, origin; // origin[i] = which string does suffix sa[i] belong to
    vector<int> starts;     // starting index of each string in combined

    GeneralizedSA(const vector<string> &strs) {
        char sep = 1; // use non-printable chars as separators (< 'a')
        for (int i = 0; i < (int)strs.size(); i++) {
            starts.push_back(combined.size());
            combined += strs[i];
            if (i + 1 < (int)strs.size()) combined += (char)(sep + i);
        }
        sa = buildSA(combined);
        int n = combined.size();
        origin.resize(n, -1);
        // assign origin for each position in combined
        vector<int> pos_origin(n);
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (k + 1 < (int)starts.size() && i >= starts[k + 1]) k++;
            pos_origin[i] = k;
        }
        for (int i = 0; i < n; i++) origin[i] = pos_origin[sa[i]];
    }

    void print() {
        for (int i = 0; i < (int)sa.size(); i++) {
            cout << "sa[" << i << "]=" << sa[i]
                 << " origin=" << origin[i]
                 << " suffix=\"" << combined.substr(sa[i]) << "\"\n";
        }
    }
};

int main() {
    vector<string> strs = {"banana", "anagram"};
    GeneralizedSA gsa(strs);
    gsa.print();
    return 0;
}
