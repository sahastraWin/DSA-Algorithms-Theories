/*
=============================================================================
  SUFFIX ARRAY (naive O(n log^2 n) construction)
=============================================================================
  INTUITION:
  A suffix array is the sorted order of all suffixes of a string.
  For string "banana", suffixes are: "banana", "anana", "nana", "ana", "na", "a"
  Sorted: "a", "ana", "anana", "banana", "na", "nana"
  Suffix Array (indices in sorted order): [5, 3, 1, 0, 4, 2]

  Build by:
  1. Rank all single characters.
  2. Double the comparison window each step using previous ranks.
  3. Repeat until all suffixes are uniquely ranked.

  Used for substring search, LCP computation, and string matching.

  TC: O(n log^2 n)
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSuffixArray(string &s)
{
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    for (int i = 0; i < n; i++)
        sa[i] = i, rank_[i] = s[i];

    for (int gap = 1; gap < n; gap *= 2)
    {
        auto cmp = [&](int a, int b)
        {
            if (rank_[a] != rank_[b])
                return rank_[a] < rank_[b];
            int ra = a + gap < n ? rank_[a + gap] : -1;
            int rb = b + gap < n ? rank_[b + gap] : -1;
            return ra < rb;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        rank_ = tmp;
    }
    return sa;
}

int main()
{
    string str = "banana";
    cout << "String: " << str << "\n";

    auto sa = buildSuffixArray(str);

    cout << "Suffix Array: ";
    for (int x : sa)
        cout << x << " ";
    cout << "\n";
    // Expected: 5 3 1 0 4 2

    cout << "\nSorted Suffixes:\n";
    for (int i = 0; i < (int)sa.size(); i++)
        cout << "  sa[" << i << "] = " << sa[i] << "  \"" << str.substr(sa[i]) << "\"\n";

    return 0;
}
