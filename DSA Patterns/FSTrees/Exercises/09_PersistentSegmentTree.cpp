/*
=============================================================================
QUESTION:
    Implement a Persistent Segment Tree that supports:
    1. Update  : Create a new VERSION after each point update (O(log n) nodes)
    2. Query   : Query the sum at ANY past version in O(log n)
    3. k-th    : Find k-th smallest in array range [l..r] using
                 two version roots (offline order statistics).

INTUITION:
    PERSISTENCE = keep every past version of the data structure alive.

    NAIVE COPY: copy the whole tree each update → O(n) per version.

    PERSISTENT TRICK — PATH COPYING:
      When updating, the changed leaf causes O(log n) ancestors to change.
      Create NEW nodes ONLY for those O(log n) nodes on the update path.
      Every other node is SHARED with the previous version (pointer copy).
      Return a NEW ROOT for the new version; old root still valid.

    STRUCTURE:
      roots[0] = root of version 0 (empty or initial)
      roots[i] = root of version i

    UPDATE (new version):
      Walk root-to-leaf for the changed position.
      Allocate new node at each level, copy unchanged child from old node.
      Return new root node index.

    QUERY (any version):
      Call query(roots[v], ...) — everything below roots[v] is frozen.

    k-TH SMALLEST IN ARRAY RANGE [l..r]:
      Build a frequency segment tree over value domain [0..maxVal].
      Insert arr[0], arr[1], ..., arr[n-1] one by one → n versions.
      roots[r+1] minus roots[l] gives a virtual tree counting only
      elements in positions [l..r].
      Walk the virtual tree with binary lifting to find k-th smallest.

TC: Build  → O(n log n) | Update → O(log n) | Query → O(log n)
SC: O(n + Q * log n)  total nodes
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 5000000;

struct Node
{
    int left, right;
    ll sum;
} pool[MAXN];

int poolCnt = 0;

int newNode()
{
    pool[++poolCnt] = {0, 0, 0};
    return poolCnt;
}

// Build initial empty tree [l..r], returns root
int build(int l, int r)
{
    int v = newNode();
    if (l == r)
        return v;
    int mid = (l + r) / 2;
    pool[v].left = build(l, mid);
    pool[v].right = build(mid + 1, r);
    return v;
}

// Point update: add val at position i; returns new root
int update(int prev, int l, int r, int i, ll val)
{
    int v = newNode();
    pool[v] = pool[prev]; // copy old node (share unchanged child)
    if (l == r)
    {
        pool[v].sum += val;
        return v;
    }
    int mid = (l + r) / 2;
    if (i <= mid)
        pool[v].left = update(pool[prev].left, l, mid, i, val);
    else
        pool[v].right = update(pool[prev].right, mid + 1, r, i, val);
    pool[v].sum = pool[pool[v].left].sum + pool[pool[v].right].sum;
    return v;
}

// Range sum query on version rooted at v
ll query(int v, int l, int r, int ql, int qr)
{
    if (!v || qr < l || r < ql)
        return 0LL;
    if (ql <= l && r <= qr)
        return pool[v].sum;
    int mid = (l + r) / 2;
    return query(pool[v].left, l, mid, ql, qr) + query(pool[v].right, mid + 1, r, ql, qr);
}

// k-th smallest between two version roots (difference tree walk)
int kth(int lRoot, int rRoot, int l, int r, int k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    ll leftCnt = pool[pool[rRoot].left].sum - pool[pool[lRoot].left].sum;
    if (k <= leftCnt)
        return kth(pool[lRoot].left, pool[rRoot].left, l, mid, k);
    else
        return kth(pool[lRoot].right, pool[rRoot].right, mid + 1, r, k - (int)leftCnt);
}

int main()
{
    int n = 8;
    vector<int> arr = {3, 1, 4, 1, 5, 9, 2, 6};
    int maxVal = 9;

    // Build version 0 (empty frequency tree over [0..maxVal])
    vector<int> roots;
    roots.push_back(build(0, maxVal));

    cout << "Array: ";
    for (int x : arr)
        cout << x << " ";
    cout << "\n\nBuilding persistent frequency tree:\n";

    for (int i = 0; i < n; i++)
    {
        roots.push_back(update(roots.back(), 0, maxVal, arr[i], 1));
        cout << "  Version " << i + 1 << " (inserted arr[" << i << "]=" << arr[i] << ")\n";
    }

    cout << "\n--- k-th smallest in arr[2..5] = {4,1,5,9} ---\n";
    // roots[2] covers arr[0..1], roots[6] covers arr[0..5]
    // difference = elements only in arr[2..5]
    for (int k = 1; k <= 4; k++)
    {
        int ans = kth(roots[2], roots[6], 0, maxVal, k);
        cout << "  " << k << "-th smallest = " << ans << "\n";
    }
    // Expected: 1, 4, 5, 9

    cout << "\n--- Range sum queries ---\n";
    cout << "  Version 3, freq[0..4] = "
         << query(roots[3], 0, maxVal, 0, 4) << "\n"; // in {3,1,4}: values<=4: 3

    cout << "\nTotal nodes used: " << poolCnt << "\n";
    return 0;
}
