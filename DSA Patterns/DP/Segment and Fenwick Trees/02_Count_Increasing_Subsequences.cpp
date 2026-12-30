/*
 * Problem:
 * Given array arr[] of N integers (0-indexed),
 * count the number of strictly increasing subsequences.
 * Answer modulo 1e9+7.
 *
 * Input:
 * N = 4
 * arr = [3, 1, 2, 4]
 *
 * Output: 9
 * Length 1: {3},{1},{2},{4} = 4
 * Length 2: {1,2},{1,4},{2,4},{3,4} = 4
 * Length 3: {1,2,4} = 1
 * Total = 4+4+1 = 9
 * As DP: dp = [1, 1, 2, 5] (dp[3] = 1 + 1 + 1 + 2), sum = 9
 *
 * Intuition:
 * - dp[i] = count of increasing subsequences ENDING at arr[i]
 *   (including the single element {arr[i]})
 * - dp[i] = 1 + sum(dp[j]) for all j < i where arr[j] < arr[i]
 *   (1 for the subsequence containing only arr[i],
 *    plus extend every IS ending at arr[j] with arr[i])
 * - Naive: O(N^2) — sum all valid dp[j]
 * - With Fenwick SUM tree on VALUE axis:
 *   query prefix sum [1, rank[i]-1] = sum of dp[j] where arr[j] < arr[i]
 *   update position rank[i] by adding dp[i]
 * - Answer = sum of all dp[i]
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i] = number of strictly increasing subsequences ending at arr[i]
 * - dp[i] = 1 + (sum of dp[j] for all j < i with arr[j] < arr[i])
 *   The "1" = the single-element subsequence {arr[i]}
 *   The sum = extending all previous valid IS with arr[i]
 * - Use Fenwick SUM tree indexed by compressed value:
 *   → Query: prefix sum [1..rank[i]-1] gives sum of dp[j] for arr[j] < arr[i]
 *   → Update: add dp[i] at position rank[i]
 * - Total answer = sum of all dp[i] values
 */

const int MOD = 1e9 + 7;

struct FenwickSum {
    int n;
    vector<long long> tree;
    FenwickSum(int n) : n(n), tree(n + 2, 0) {}

    void update(int i, long long v) {
        for (; i <= n; i += i & (-i))
            tree[i] = (tree[i] + v) % MOD;
    }

    long long query(int i) {
        long long res = 0;
        for (; i > 0; i -= i & (-i))
            res = (res + tree[i]) % MOD;
        return res;
    }
};

long long countIncreasingSubseq(vector<int>& arr) {
    int n = arr.size();

    // Coordinate compress
    vector<int> sorted_arr = arr;
    sort(sorted_arr.begin(), sorted_arr.end());
    sorted_arr.erase(unique(sorted_arr.begin(), sorted_arr.end()),
                     sorted_arr.end());
    int m = sorted_arr.size();

    vector<int> rank_arr(n);
    for (int i = 0; i < n; i++) {
        rank_arr[i] = lower_bound(sorted_arr.begin(),
                                   sorted_arr.end(), arr[i])
                      - sorted_arr.begin() + 1;
    }

    FenwickSum bit(m);
    long long ans = 0;

    for (int i = 0; i < n; i++) {
        int r = rank_arr[i];

        // Sum of dp[j] for all arr[j] < arr[i] (strictly less)
        long long prevSum = (r > 1) ? bit.query(r - 1) : 0;

        // dp[i] = 1 (just arr[i] alone) + prevSum (extend previous IS)
        long long dp_i = (1 + prevSum) % MOD;

        bit.update(r, dp_i);
        ans = (ans + dp_i) % MOD;
    }
    return ans;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << countIncreasingSubseq(arr) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
