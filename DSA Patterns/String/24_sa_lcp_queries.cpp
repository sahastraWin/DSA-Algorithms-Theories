/*
 * QUESTION:
 * Suffix Array + LCP Queries
 * Answer LCP queries between any two suffixes s[i..] and s[j..] in O(1)
 * after O(n log n) preprocessing using Sparse Table RMQ on the LCP array.
 * Input: String s, queries (i, j) asking LCP(suffix_i, suffix_j)
 * Output: Length of longest common prefix between the two queried suffixes
 *
 * INTUITION:
 * LCP(sa[i], sa[j]) where i < j = min(lcp[i+1], lcp[i+2], ..., lcp[j])
 * This is a Range Minimum Query (RMQ) on the LCP array.
 *
 * To answer arbitrary LCP(pos_a, pos_b) where pos_a and pos_b are original indices:
 *   1. Find their ranks: ra = rank[pos_a], rb = rank[pos_b].
 *   2. Ensure ra < rb (swap if needed).
 *   3. LCP = RMQ(lcp, ra+1, rb) — minimum in lcp[ra+1..rb].
 *
 * Sparse Table for RMQ:
 * sparse[k][i] = index of minimum in lcp[i .. i + 2^k - 1].
 * Build: sparse[0][i] = i; sparse[k][i] = argmin(sparse[k-1][i], sparse[k-1][i+2^(k-1)]).
 * Query(l, r): k = log2(r-l+1); return min(sparse[k][l], sparse[k][r-2^k+1]).
 * Queries are O(1) and RMQ answers "overlap" — valid because min is idempotent.
 *
 * TC: O(n log n) build (SA + LCP + Sparse Table), O(1) per LCP query
 * SC: O(n log n) — sparse table storage
 */

#include <bits/stdc++.h>
using namespace std;

vector<int> buildSA(const string &s) {
    int n = s.size();
    vector<int> sa(n), rank_(n), tmp(n);
    for (int i = 0; i < n; i++) sa[i]=i, rank_[i]=s[i];
    for (int gap=1; gap<n; gap<<=1) {
        auto cmp=[&](int a,int b){
            if(rank_[a]!=rank_[b]) return rank_[a]<rank_[b];
            int ra=(a+gap<n)?rank_[a+gap]:-1,rb=(b+gap<n)?rank_[b+gap]:-1;
            return ra<rb;
        };
        sort(sa.begin(),sa.end(),cmp);
        tmp[sa[0]]=0;
        for(int i=1;i<n;i++) tmp[sa[i]]=tmp[sa[i-1]]+(cmp(sa[i-1],sa[i])?1:0);
        rank_=tmp;
    }
    return sa;
}

vector<int> buildLCP(const string &s, const vector<int> &sa) {
    int n=s.size(); vector<int> rank_(n),lcp(n,0);
    for(int i=0;i<n;i++) rank_[sa[i]]=i;
    int h=0;
    for(int i=0;i<n;i++) if(rank_[i]>0){
        int j=sa[rank_[i]-1];
        while(i+h<n&&j+h<n&&s[i+h]==s[j+h]) h++;
        lcp[rank_[i]]=h; if(h>0)h--;
    }
    return lcp;
}

struct SparseTable {
    vector<vector<int>> sp;
    vector<int> log2_;
    vector<int> arr;
    SparseTable(const vector<int> &a) : arr(a) {
        int n=a.size(), LOG=__lg(n)+1;
        sp.assign(LOG, vector<int>(n));
        log2_.resize(n+1);
        for(int i=2;i<=n;i++) log2_[i]=log2_[i/2]+1;
        for(int i=0;i<n;i++) sp[0][i]=i;
        for(int k=1;k<LOG;k++)
            for(int i=0;i+(1<<k)-1<n;i++)
                sp[k][i]=(arr[sp[k-1][i]]<=arr[sp[k-1][i+(1<<(k-1))]])?sp[k-1][i]:sp[k-1][i+(1<<(k-1))];
    }
    int query(int l, int r) {
        if(l>r) return 0;
        int k=log2_[r-l+1];
        return min(arr[sp[k][l]], arr[sp[k][r-(1<<k)+1]]);
    }
};

struct LCPQuery {
    vector<int> sa, rank_, lcp;
    SparseTable *rmq;
    LCPQuery(const string &s) {
        sa=buildSA(s); lcp=buildLCP(s,sa);
        rank_.resize(s.size());
        for(int i=0;i<(int)s.size();i++) rank_[sa[i]]=i;
        rmq=new SparseTable(lcp);
    }
    int query(int i, int j) {
        int ri=rank_[i], rj=rank_[j];
        if(ri>rj) swap(ri,rj);
        if(ri==rj) return (int)sa.size()-i; // same suffix
        return rmq->query(ri+1, rj);
    }
};

int main() {
    string s = "banana";
    LCPQuery lq(s);
    cout << lq.query(1, 3) << "\n"; // LCP("anana","ana") = 3
    cout << lq.query(0, 2) << "\n"; // LCP("banana","nana") = 0
    return 0;
}
