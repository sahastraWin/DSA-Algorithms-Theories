/*
 * QUESTION:
 * Sparse Table on LCP Array
 * Use Range Minimum Query (RMQ) with a sparse table on the LCP array
 * to answer O(1) LCP queries between any two suffixes sa[i] and sa[j].
 * Combined with the Suffix Array, this gives a powerful string query engine.
 * Input: String s, queries (i, j) — asking LCP between suffix at pos i and pos j
 * Output: Length of their longest common prefix
 *
 * INTUITION:
 * The LCP between sa[i] and sa[j] (with i < j in SA order) equals:
 *   min(lcp[i+1], lcp[i+2], ..., lcp[j]) = RMQ(lcp, i+1, j)
 * where lcp[k] = LCP between sa[k] and sa[k-1].
 *
 * Sparse Table for Static RMQ:
 * Precompute sparse[k][i] = index of minimum in lcp[i .. i+2^k-1].
 * Build: sparse[0][i] = i (trivially, 1-element range).
 *        sparse[k][i] = argmin(lcp[sparse[k-1][i]], lcp[sparse[k-1][i + 2^(k-1)]])
 * Query(l, r): let k = floor(log2(r-l+1)).
 *   Answer = min(lcp[sparse[k][l]], lcp[sparse[k][r - 2^k + 1]])
 *   The two ranges [l, l+2^k-1] and [r-2^k+1, r] overlap — OK because min is idempotent.
 *
 * Total pipeline: SA (O(n log n)) + Kasai LCP (O(n)) + Sparse Table (O(n log n))
 * → O(1) LCP queries for any two original positions.
 *
 * TC: O(n log n) build, O(1) per LCP query
 * SC: O(n log n) — sparse table dominates
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSA(const string &s)
{
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    for (int i = 0; i < n; i++)
        sa[i] = i, rank_[i] = s[i];
    for (int gap = 1; gap < n; gap <<= 1)
    {
        auto cmp = [&](int a, int b)
        {
            if (rank_[a] != rank_[b])
                return rank_[a] < rank_[b];
            int ra = (a + gap < n) ? rank_[a + gap] : -1, rb = (b + gap < n) ? rank_[b + gap] : -1;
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

vector<int> buildLCP(const string &s, const vector<int> &sa)
{
    int n = s.size();
    vector<int> rank_(n), lcp(n, 0);
    for (int i = 0; i < n; i++)
        rank_[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++)
        if (rank_[i] > 0)
        {
            int j = sa[rank_[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h])
                h++;
            lcp[rank_[i]] = h;
            if (h > 0)
                h--;
        }
    return lcp;
}

struct SparseRMQ
{
    vector<vector<int>> sp;
    vector<int> lg;
    vector<int> arr;

    SparseRMQ() {}
    SparseRMQ(const vector<int> &a) : arr(a)
    {
        int n = a.size(), LOG = __lg(max(n, 1)) + 2;
        sp.assign(LOG, vector<int>(n));
        lg.resize(n + 1, 0);
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;
        for (int i = 0; i < n; i++)
            sp[0][i] = i;
        for (int k = 1; k < LOG; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
            {
                int l = sp[k - 1][i], r = sp[k - 1][i + (1 << (k - 1))];
                sp[k][i] = (arr[l] <= arr[r]) ? l : r;
            }
    }

    int query(int l, int r)
    {
        if (l > r)
            return INT_MAX;
        int k = lg[r - l + 1];
        int L = sp[k][l], R = sp[k][r - (1 << k) + 1];
        return min(arr[L], arr[R]);
    }
};

struct LCPRQ
{
    vector<int> sa, rank_;
    SparseRMQ rmq;
    int n;
    const string &s;

    LCPRQ(const string &str) : s(str), n(str.size())
    {
        sa = buildSA(s);
        vector<int> lcp = buildLCP(s, sa);
        rank_.resize(n);
        for (int i = 0; i < n; i++)
            rank_[sa[i]] = i;
        rmq = SparseRMQ(lcp);
    }

    // LCP between s[i..] and s[j..]
    int query(int i, int j)
    {
        if (i == j)
            return n - i;
        int ri = rank_[i], rj = rank_[j];
        if (ri > rj)
            swap(ri, rj);
        return rmq.query(ri + 1, rj);
    }
};

int main()
{
    string s = "abababab";
    LCPRQ lq(s);
    cout << lq.query(0, 2) << "\n"; // LCP("abababab","ababab") = 6
    cout << lq.query(0, 4) << "\n"; // LCP("abababab","abab")   = 4
    cout << lq.query(1, 3) << "\n"; // LCP("bababab","babab")   = 5
    cout << lq.query(0, 1) << "\n"; // LCP("abababab","bababab")= 0
    return 0;
}
