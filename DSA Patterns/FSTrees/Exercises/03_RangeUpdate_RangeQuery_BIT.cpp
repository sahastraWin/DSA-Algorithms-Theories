/*
=============================================================================
QUESTION:
    Implement a Fenwick Tree that supports:
    1. Range Update : Add val to every element in [l..r]
    2. Range Query  : Sum of elements from index l to r
    Both operations must run in O(log n) using TWO BITs.

INTUITION:
    A single difference-array BIT gives range-update + point-query.
    For range-update + range-query we need a smarter decomposition.

    MATHEMATICAL DERIVATION:
      Let D be the difference array: D[i] = A[i] - A[i-1], D[0] = A[0].
      Then A[i] = sum(D[0..i]).

      Prefix sum of A[0..i]:
        S(i) = sum_{j=0}^{i} A[j]
             = sum_{j=0}^{i} sum_{k=0}^{j} D[k]
             = sum_{k=0}^{i} D[k] * (i - k + 1)
             = (i+1) * sum(D[0..i]) - sum(k * D[k], k=0..i)

      So maintain TWO BITs:
        B1 stores D[k]          → B1.prefix(i) = sum D[0..i]
        B2 stores k * D[k]      → B2.prefix(i) = sum k*D[k], 0..i

      prefix_A(i) = (i+1)*B1.query(i) - B2.query(i)
      range_A(l,r) = prefix_A(r) - prefix_A(l-1)

    RANGE UPDATE [l..r] by val:
      Difference update: D[l] += val, D[r+1] -= val
      B1: update(l, +val),       update(r+1, -val)
      B2: update(l, +l*val),     update(r+1, -(r+1)*val)

    Everything reduces to O(log n) BIT point-updates and prefix-queries.

TC: Range Update → O(log n) | Range Query → O(log n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct BIT {
    int n;
    vector<ll> tree;
    BIT(int n) : n(n), tree(n + 2, 0LL) {}

    void update(int i, ll val) {
        for (i += 1; i <= n + 1; i += i & (-i))
            tree[i] += val;
    }
    ll query(int i) {
        ll s = 0;
        for (i += 1; i > 0; i -= i & (-i))
            s += tree[i];
        return s;
    }
};

struct BIT_RURQ {
    int n;
    BIT b1, b2;  // b1: D[k], b2: k*D[k]

    BIT_RURQ(int n) : n(n), b1(n), b2(n) {}

    // Range update: add val to A[l..r] (0-indexed)
    void update(int l, int r, ll val) {
        b1.update(l,      val);
        b1.update(r + 1, -val);
        b2.update(l,      (ll)l * val);
        b2.update(r + 1, -(ll)(r + 1) * val);
    }

    // Prefix sum A[0..i] (0-indexed)
    ll prefixQuery(int i) {
        return (ll)(i + 1) * b1.query(i) - b2.query(i);
    }

    // Range sum A[l..r] (0-indexed)
    ll query(int l, int r) {
        return prefixQuery(r) - (l > 0 ? prefixQuery(l - 1) : 0LL);
    }
};

int main() {
    int n = 8;
    vector<ll> arr = {1, 2, 3, 4, 5, 6, 7, 8};

    BIT_RURQ rq(n);
    for (int i = 0; i < n; i++)
        rq.update(i, i, arr[i]);   // single-element range update to initialise

    cout << "Initial prefix sums:\n";
    for (int i = 0; i < n; i++)
        cout << "  prefix[0.." << i << "] = " << rq.prefixQuery(i) << "\n";

    rq.update(2, 5, 10);
    cout << "\nAfter rangeUpdate([2..5], +10):\n";
    cout << "  sum[0..7] = " << rq.query(0, 7) << "\n";   // 36+40 = 76
    cout << "  sum[2..5] = " << rq.query(2, 5) << "\n";   // 18+40 = 58
    cout << "  sum[0..1] = " << rq.query(0, 1) << "\n";   // 3 (unchanged)
    cout << "  sum[6..7] = " << rq.query(6, 7) << "\n";   // 15 (unchanged)

    rq.update(1, 7, 3);
    cout << "\nAfter rangeUpdate([1..7], +3):\n";
    cout << "  sum[0..7] = " << rq.query(0, 7) << "\n";
    cout << "  sum[3..6] = " << rq.query(3, 6) << "\n";
    return 0;
}
