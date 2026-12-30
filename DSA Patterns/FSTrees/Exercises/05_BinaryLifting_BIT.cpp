/*
=============================================================================
QUESTION:
    Given a BIT with non-negative frequency values, find in O(log n):
    1. The FIRST index i where prefix_sum[0..i] >= k  (k-th order statistic)
    2. Find the k-th inserted element in a live set (order-statistics tree)
    Using binary lifting — walking down the BIT bit-by-bit.

INTUITION:
    NAIVE APPROACH: binary search on prefix query → O(log^2 n).

    BINARY LIFTING ON BIT (O(log n)):
      The BIT's internal tree is already a perfectly structured binary tree.
      We can walk it level-by-level using just bit operations.

    HOW THE WALK WORKS:
      We build the answer index bit-by-bit from the highest power of 2.
      Maintain: pos = 0 (current position), rem = k (remaining count needed).

      For bit = LOG, LOG/2, LOG/4, ... 1:
        candidate = pos + bit
        if candidate <= n  AND  tree[candidate] < rem:
          → The left subtree (covered by tree[candidate]) has fewer than
            rem elements. The k-th element is NOT in this subtree.
          pos += bit         (move right)
          rem -= tree[pos]   (subtract the count just covered)

      Final answer: pos (0-indexed), because pos is the last index
      whose prefix sum is still < k, so pos+1 is the k-th element
      (convert to 0-indexed: return pos).

    WHY IT WORKS:
      In a BIT, tree[i] = sum over range [i - LSB(i) + 1, i].
      Walking bit by bit mirrors a binary search on the implicit tree,
      each step doing O(1) work instead of O(log n) for a full prefix query.

    APPLICATION:
      - k-th smallest element with BIT frequency table
      - Rank queries (count elements ≤ val)

TC: k-th element query → O(log n) | Update → O(log n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct BIT {
    int n;
    vector<ll> tree;

    BIT(int n) : n(n), tree(n + 1, 0LL) {}

    void update(int i, ll val) {
        for (i += 1; i <= n; i += i & (-i))
            tree[i] += val;
    }

    ll query(int i) {
        ll s = 0;
        for (i += 1; i > 0; i -= i & (-i))
            s += tree[i];
        return s;
    }

    // Binary lifting: smallest 0-indexed position where prefix >= k
    // Requires all values >= 0, k >= 1
    int kth(ll k) {
        int pos = 0;
        int LOG = 1;
        while (LOG <= n) LOG <<= 1;
        LOG >>= 1;

        for (int bit = LOG; bit > 0; bit >>= 1) {
            if (pos + bit <= n && tree[pos + bit] < k) {
                pos += bit;
                k   -= tree[pos];
            }
        }
        // pos is last index whose cumulative < k; answer is pos (0-indexed)
        return (pos < n) ? pos : -1;
    }
};

// Order-statistics structure: insert/delete integers, find k-th smallest
struct OrderStats {
    int maxVal;
    BIT bit;

    OrderStats(int maxVal) : maxVal(maxVal), bit(maxVal + 1) {}

    void insert(int v) { bit.update(v, 1); }
    void remove(int v) { bit.update(v, -1); }
    int  kthSmallest(int k) { return bit.kth(k); }
    int  rank(int v) { return (int)bit.query(v); }  // count of elements <= v
};

int main() {
    cout << "=== Binary Lifting: k-th prefix index ===\n";
    int n = 8;
    BIT bit(n);
    // Frequency array (0-indexed): how many of each value exist
    vector<int> freq = {0, 2, 1, 0, 3, 1, 0, 2};
    for (int i = 0; i < n; i++)
        bit.update(i, freq[i]);

    cout << "Frequencies: ";
    for (int i = 0; i < n; i++) cout << freq[i] << " ";
    cout << "\nTotal: " << bit.query(n - 1) << "\n\n";

    for (int k = 1; k <= 9; k++)
        cout << "  " << k << "-th element is at index: " << bit.kth(k) << "\n";

    cout << "\n=== Order-Statistics Tree via BIT ===\n";
    OrderStats ost(20);
    vector<int> vals = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    for (int v : vals) ost.insert(v);

    cout << "Inserted: ";
    for (int v : vals) cout << v << " ";
    cout << "\n";

    for (int k = 1; k <= 9; k++)
        cout << "  " << k << "-th smallest = " << ost.kthSmallest(k) << "\n";

    cout << "\nRank(5) = " << ost.rank(5) << "  (elements <= 5)\n"; // 4
    cout << "Rank(9) = " << ost.rank(9) << "  (elements <= 9)\n"; // 9

    ost.remove(3);
    cout << "\nAfter removing 3:\n";
    cout << "  3rd smallest = " << ost.kthSmallest(3) << "\n"; // 4
    return 0;
}
