/*
 * Problem:
 * Given array arr[] of N pairs (value, weight) (0-indexed).
 * Find maximum total weight of a strictly increasing subsequence
 * (increasing by value, maximize sum of weights).
 *
 * Input:
 * N = 5
 * pairs = [(1,3), (2,1), (3,5), (2,4), (4,2)]
 * (value, weight)
 *
 * Output: 11
 * Best: idx0(1,3) → idx1(2,1) → idx2(3,5) → idx4(4,2): values 1<2<3<4, weight 3+1+5+2 = 11
 * (1,3)→(2,4)→(3,5) is NOT allowed: (2,4) is at index 3, after (3,5) at index 2.
 * idx0 → idx2 → idx4 gives 3+5+2 = 10; idx0 → idx3 → idx4 gives 3+4+2 = 9
 *
 * Intuition:
 * - dp[i] = max total weight of increasing subsequence ending at index i
 * - dp[i] = weight[i] + max(dp[j]) for all j < i where val[j] < val[i]
 * - Use Segment Tree MAX on VALUE axis:
 *   query max dp in [1, rank[val[i]]-1]
 *   update position rank[val[i]] with dp[i]
 * - Same structure as LIS/MSIS, just dp meaning is weight sum
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i] = max weight sum of strictly increasing (by value) subseq ending at i
 * - dp[i] = w[i] + max(dp[j]) for j < i, val[j] < val[i]
 * - Segment tree indexed by compressed value:
 *   seg[rank] = max dp value for elements with this compressed value seen so far
 * - For each i: query max in [1..rank[val[i]]-1], add w[i]
 *   then update position rank[val[i]] with dp[i]
 * - Answer = max dp[i] over all i
 * - Key: coordinate compress only the VALUES (not indices)
 */

struct SegMax {
    int n;
    vector<long long> tree;

    SegMax(int n) : n(n), tree(4 * n + 4, 0) {}

    void update(int node, int s, int e, int idx, long long val) {
        if (s == e) { tree[node] = max(tree[node], val); return; }
        int mid = (s + e) / 2;
        if (idx <= mid) update(2*node, s, mid, idx, val);
        else update(2*node+1, mid+1, e, idx, val);
        tree[node] = max(tree[2*node], tree[2*node+1]);
    }

    long long query(int node, int s, int e, int l, int r) {
        if (r < l || r < s || e < l) return 0;
        if (l <= s && e <= r) return tree[node];
        int mid = (s + e) / 2;
        return max(query(2*node, s, mid, l, r),
                   query(2*node+1, mid+1, e, l, r));
    }

    void update(int idx, long long val) { update(1, 1, n, idx, val); }
    long long query(int l, int r) {
        if (l > r) return 0;
        return query(1, 1, n, l, r);
    }
};

long long weightedLIS(vector<pair<int,int>>& pairs) {
    int n = pairs.size();

    // Coordinate compress VALUES only
    vector<int> vals;
    for (auto& [v, w] : pairs) vals.push_back(v);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = vals.size();

    auto getRank = [&](int v) -> int {
        return lower_bound(vals.begin(), vals.end(), v)
               - vals.begin() + 1;
    };

    SegMax seg(m);
    long long ans = 0;

    for (int i = 0; i < n; i++) {
        auto [v, w] = pairs[i];
        int r = getRank(v);

        // Max dp for values strictly less than v
        long long best = (r > 1) ? seg.query(1, r-1) : 0;
        long long dp_i = best + w;

        seg.update(r, dp_i);
        ans = max(ans, dp_i);
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<pair<int,int>> pairs(n);
    for (int i = 0; i < n; i++) cin >> pairs[i].first >> pairs[i].second;
    cout << weightedLIS(pairs) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
