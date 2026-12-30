/*
=============================================================================
QUESTION:
    Implement a Fenwick Tree that supports:
    1. Range Update : Add val to every element in [l..r]
    2. Point Query  : Get the current value at a single index i
    Both operations must run in O(log n).

INTUITION:
    A standard BIT handles point-update + prefix-query.
    Flip the roles using a DIFFERENCE ARRAY stored inside the BIT.

    DIFFERENCE ARRAY IDEA:
      Define D[i] = A[i] - A[i-1], with D[0] = A[0].
      Then A[i] = D[0] + D[1] + ... + D[i] = prefix_sum(D, 0..i).

    RANGE UPDATE [l..r] by +val on difference array:
      D[l]   += val   → every A[i] for i >= l gets +val
      D[r+1] -= val   → cancel the effect for i > r
      Only 2 point-updates on D (O(log n) each).

    POINT QUERY at index i:
      A[i] = prefix_sum(D, 0..i)
      Just a prefix query on the BIT storing D (O(log n)).

    WHY THIS WORKS:
      D is stored in the BIT.
      prefix_sum(D, i) collapses back to A[i] by definition of difference array.
      Range update = 2 point BIT updates on D.
      Point query  = 1 prefix BIT query on D.

    COMBINATION SUMMARY:
      update(l, r, val) → bit.point_update(l, +val), bit.point_update(r+1, -val)
      query(i)          → bit.prefix_query(i)

TC: Range Update → O(log n) | Point Query → O(log n)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct BIT_RUPQ {
    int n;
    vector<ll> tree;

    BIT_RUPQ(int n) : n(n), tree(n + 2, 0LL) {}

    // Internal point-update on difference BIT (1-indexed)
    void update(int i, ll val) {
        for (i += 1; i <= n + 1; i += i & (-i))
            tree[i] += val;
    }

    // Internal prefix-query on difference BIT (0-indexed result)
    ll query(int i) {
        ll sum = 0;
        for (i += 1; i > 0; i -= i & (-i))
            sum += tree[i];
        return sum;
    }

    // Range update: add val to A[l..r] (0-indexed)
    void rangeUpdate(int l, int r, ll val) {
        update(l, val);
        if (r + 1 < n) update(r + 1, -val);
    }

    // Point query: get current A[i] (0-indexed)
    ll pointQuery(int i) {
        return query(i);
    }
};

int main() {
    int n = 8;
    vector<ll> arr = {1, 2, 3, 4, 5, 6, 7, 8};

    BIT_RUPQ bit(n);
    // Build: initialise each position via range update [i..i]
    for (int i = 0; i < n; i++)
        bit.rangeUpdate(i, i, arr[i]);

    cout << "Initial array: ";
    for (int i = 0; i < n; i++) cout << bit.pointQuery(i) << " ";
    cout << "\n";

    // Range update [2..5] += 10
    bit.rangeUpdate(2, 5, 10);
    cout << "\nAfter rangeUpdate([2..5], +10):\n";
    for (int i = 0; i < n; i++)
        cout << "  A[" << i << "] = " << bit.pointQuery(i) << "\n";

    // Range update [0..3] += 5
    bit.rangeUpdate(0, 3, 5);
    cout << "\nAfter rangeUpdate([0..3], +5):\n";
    for (int i = 0; i < n; i++)
        cout << "  A[" << i << "] = " << bit.pointQuery(i) << "\n";

    cout << "\nSpot checks:\n";
    cout << "  A[3] = " << bit.pointQuery(3) << "  (expect 4+10+5=19)\n";
    cout << "  A[6] = " << bit.pointQuery(6) << "  (expect 7+10=17)\n";
    cout << "  A[7] = " << bit.pointQuery(7) << "  (expect 8)\n";
    return 0;
}
