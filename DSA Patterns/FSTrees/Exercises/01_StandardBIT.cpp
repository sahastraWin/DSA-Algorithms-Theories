/*
=============================================================================
QUESTION:
    Implement a Fenwick Tree (Binary Indexed Tree) that supports:
    1. Point Update  : Add a value at index i
    2. Prefix Query  : Sum of elements from index 0 to i
    3. Range Query   : Sum of elements from index l to r
    All operations must run in O(log n).

INTUITION:
    A BIT stores partial sums, not raw values.
    Each index i (internally 1-indexed) is responsible for a range
    determined by its Lowest Set Bit (LSB): i & (-i).

    KEY TRICK — Two's Complement:
      i & (-i) isolates the rightmost set bit.
      Example: i=6 → binary 110 → 6 & (-6) = 2 → covers 2 elements.

    UPDATE (add val at position i):
      Walk UP: i += i & (-i)
      Each ancestor covers a range that includes position i.
      Keep adding val to every ancestor until i > n.

    QUERY (prefix sum [0..i]):
      Walk DOWN: i -= i & (-i)
      Peel off the lowest responsibility chunk at each step.
      Accumulate tree[i] until i reaches 0.

    RANGE QUERY [l..r]:
      = prefix(r) - prefix(l-1)
      Any range sum reduces to two prefix queries.

    0-INDEXED EXTERNAL, 1-INDEXED INTERNAL:
      Shift index by +1 inside all BIT operations.
      Caller always uses 0-based indices.

TC: Update → O(log n) | Query → O(log n) | Build → O(n log n)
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

    // Add val to position i (0-indexed externally)
    void update(int i, ll val) {
        for (i += 1; i <= n; i += i & (-i))
            tree[i] += val;
    }

    // Prefix sum [0..i] (0-indexed)
    ll query(int i) {
        ll sum = 0;
        for (i += 1; i > 0; i -= i & (-i))
            sum += tree[i];
        return sum;
    }

    // Range sum [l..r] (0-indexed)
    ll query(int l, int r) {
        return query(r) - (l > 0 ? query(l - 1) : 0LL);
    }
};

int main() {
    int n = 8;
    vector<int> arr = {3, 2, -1, 6, 5, 4, -3, 3};

    BIT bit(n);
    for (int i = 0; i < n; i++)
        bit.update(i, arr[i]);

    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n\nPrefix sums:\n";
    for (int i = 0; i < n; i++)
        cout << "  prefix[0.." << i << "] = " << bit.query(i) << "\n";

    cout << "\nRange queries:\n";
    cout << "  sum[2..5] = " << bit.query(2, 5) << "\n";   // -1+6+5+4 = 14
    cout << "  sum[0..7] = " << bit.query(0, 7) << "\n";   // total = 19

    bit.update(3, 10);
    cout << "\nAfter update(3, +10):\n";
    cout << "  sum[2..5] = " << bit.query(2, 5) << "\n";   // 14+10 = 24

    // Classic: Count inversions using BIT
    vector<int> a = {2, 4, 1, 3, 5};
    int maxVal = *max_element(a.begin(), a.end());
    BIT inv(maxVal + 1);
    ll inversions = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        inversions += inv.query(a[i] - 1);
        inv.update(a[i], 1);
    }
    cout << "\nInversions in {2,4,1,3,5}: " << inversions << "\n"; // 3
    return 0;
}
