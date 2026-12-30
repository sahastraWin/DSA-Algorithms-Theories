/*
 * Problem:
 * Given array arr[] of N integers (0-indexed),
 * count the number of inversions.
 * An inversion is a pair (i, j) where i < j but arr[i] > arr[j].
 *
 * Input:
 * N = 5
 * arr = [2, 4, 1, 3, 5]
 *
 * Output: 3
 * Inversions: (0,2): 2>1, (1,2): 4>1, (1,3): 4>3
 *
 * Intuition:
 * - For each element arr[i], count how many elements to its LEFT
 *   are GREATER than arr[i]
 * - This is: (number of elements processed so far) - (number <= arr[i])
 * - Use Fenwick SUM tree:
 *   Process left to right, maintain frequency of values seen
 *   For arr[i]: inversions += (i) - query(rank[i])
 *   where query(rank[i]) = count of elements so far with value <= arr[i]
 *   Then update: add 1 at position rank[i]
 *
 * WHY DP ON FENWICK:
 * - inv[i] = number of inversions ending at position i
 *           = elements before i that are greater than arr[i]
 *           = i - (count of elements before i with value <= arr[i])
 * - Total inversions = sum of inv[i]
 * - This is DP: inv[i] depends on all previous elements
 * - Fenwick tree accelerates the "count of elements <= X" query
 *
 * TC: O(N log N)
 * SC: O(N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Process array left to right
 * - For each arr[i], count elements already seen that are > arr[i]
 *   = (total elements seen so far) - (elements seen with value <= arr[i])
 *   = i - bit.query(rank[i])
 * - Coordinate compress to map values to [1..N]
 * - Fenwick SUM tree stores count of each value processed so far
 * - After counting inversions for arr[i], add 1 at rank[i]
 */

struct FenwickSum {
    int n;
    vector<int> tree;
    FenwickSum(int n) : n(n), tree(n + 2, 0) {}

    void update(int i, int v) {
        for (; i <= n; i += i & (-i))
            tree[i] += v;
    }

    int query(int i) {
        int res = 0;
        for (; i > 0; i -= i & (-i))
            res += tree[i];
        return res;
    }
};

long long countInversions(vector<int>& arr) {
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
    long long inversions = 0;

    for (int i = 0; i < n; i++) {
        int r = rank_arr[i];

        // Count elements seen so far with value <= arr[i]
        int lessOrEqual = bit.query(r);

        // Inversions from arr[i]: elements seen so far with value > arr[i]
        inversions += (long long)(i - lessOrEqual);

        // Mark arr[i] as seen
        bit.update(r, 1);
    }
    return inversions;
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << countInversions(arr) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
