#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 9. FENWICK TREE (BIT — Binary Indexed Tree)
// ============================================================================
/*
INTUITION:
  A Fenwick Tree (BIT) supports PREFIX SUM queries and POINT UPDATES in O(log n),
  using a flat array — simpler and faster than a Segment Tree in practice.

  KEY BIT TRICK: bit[i] stores the sum of a specific range determined by
  the LOWEST SET BIT of i.
    i = ...XY10...0  (trailing zeros)
    bit[i] = sum of arr[i - lowbit(i) + 1 ... i]
    where lowbit(i) = i & (-i) = the lowest set bit of i.

  PREFIX SUM query(i) = sum of arr[0..i]:
    Add bit[i], then "remove" the lowest set bit to jump to the previous range.
    i -= lowbit(i); repeat until i = 0.

  POINT UPDATE update(i, delta):
    Add delta to bit[i], then "add" the lowest set bit to propagate upward.
    i += lowbit(i); repeat until i > n.

  Think: BIT is like a "hierarchical cash register." Each register covers
  a power-of-2-sized range. To get a prefix sum, you visit O(log n) registers
  whose ranges perfectly tile [0, i]. Updates propagate up O(log n) registers.
*/
struct FenwickTree {
    int n;
    vector<ll> bit;

    FenwickTree(int n) : n(n), bit(n + 1, 0) {} // 1-indexed internally

    void update(int i, ll delta) {
        i++; // convert to 1-indexed
        while (i <= n) {
            bit[i] += delta;
            i += i & (-i); // jump to next responsible range
        }
    }

    ll prefixSum(int i) {
        i++; // convert to 1-indexed
        ll sum = 0;
        while (i > 0) {
            sum += bit[i];
            i -= i & (-i); // remove lowest set bit → parent range
        }
        return sum;
    }

    ll rangeSum(int l, int r) {
        return prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0);
    }

    void build(vector<int>& arr) {
        for (int i = 0; i < n; i++) update(i, arr[i]);
    }
};
/*
  Update:      TC: O(log n), SC: O(1)
  Prefix Sum:  TC: O(log n), SC: O(1)
  Range Sum:   TC: O(log n), SC: O(1)
  Total SC:    O(n)
*/

int main() {
    cout << "===== 9. FENWICK TREE =====\n";
    vector<int> arr = {1,3,5,7,9,11};
    FenwickTree ft(6);
    ft.build(arr);
    cout << "Prefix sum [0..3]: " << ft.prefixSum(3) << "\n"; // 16
    cout << "Range sum [2..4]: " << ft.rangeSum(2,4) << "\n";  // 21
    ft.update(2, 5); // arr[2] += 5
    cout << "Range sum [2..4] after +5: " << ft.rangeSum(2,4) << "\n"; // 26
    return 0;
}
