/*
=============================================================================
QUESTION:
    Implement a Li-Chao Tree that supports:
    1. Insert Line  : Add a line y = mx + b to the structure
    2. Query Min    : For a given x, find the minimum y among all inserted lines
    Both operations in O(log MAX_X).

INTUITION:
    PROBLEM:
      Given many lines y = m*x + b, repeatedly query: what is the minimum y
      value at a given x coordinate? This appears in Convex Hull Trick DP.

    BRUTE FORCE: check all lines for each query → O(Q * L) (too slow).

    LI-CHAO TREE IDEA:
      A segment tree over the x-coordinate range.
      Each node covers an x-interval [l..r] and stores at most ONE "dominant" line.

    INSERT LINE (m, b):
      Walk from root to leaves.
      At each node covering [l..r], compare the candidate line with the
      node's current line at x = mid = (l+r)/2.
      Keep whichever is smaller at mid (call it the "dominant" line).
      The loser might still win in one of the two halves — push it into
      the appropriate child and recurse.

    WHY THIS WORKS:
      Both lines are linear. If line A is better at mid, it's better for
      an entire connected segment around mid. The loser can only beat A
      on one side (left or right). So we recurse into at most one child.

    QUERY MIN at x:
      Walk root to the leaf for x.
      At each node, evaluate the stored line at x and track the minimum.
      Total O(log MAX_X) evaluations.

    STATIC X RANGE:
      Pre-define x range [0..MAXX]. Works for integer x coordinates.
      For arbitrary real x: use dynamic/sparse Li-Chao tree.

TC: Insert → O(log MAXX) | Query → O(log MAXX)
SC: O(MAXX) static, or O(Q log MAXX) dynamic
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll INF = 4e18;
const int MAXX = 100001;  // x in [0..MAXX-1]

struct Line {
    ll m, b;
    ll eval(ll x) const { return m * x + b; }
};

const Line NONE = {0, INF};  // identity line (never wins)

struct LiChao {
    int n;
    vector<Line> tree;

    LiChao(int n) : n(n), tree(4 * n, NONE) {}

    void insert(int v, int l, int r, Line seg) {
        int mid = (l + r) / 2;
        bool leftBetter  = seg.eval(l)   < tree[v].eval(l);
        bool midBetter   = seg.eval(mid) < tree[v].eval(mid);

        if (midBetter) swap(tree[v], seg); // dominant at mid stays in node

        if (l == r) return;

        if (leftBetter != midBetter)
            insert(2 * v, l, mid, seg);
        else
            insert(2 * v + 1, mid + 1, r, seg);
    }

    void insert(Line seg) { insert(1, 0, n - 1, seg); }

    ll query(int v, int l, int r, int x) {
        ll res = tree[v].eval(x);
        if (l == r) return res;
        int mid = (l + r) / 2;
        if (x <= mid) return min(res, query(2 * v, l, mid, x));
        else          return min(res, query(2 * v + 1, mid + 1, r, x));
    }

    ll query(int x) { return query(1, 0, n - 1, x); }
};

// DP with Li-Chao: minimum cost to cut rod into segments
// dp[i] = min over j < i of dp[j] + m[j]*x[i] + b[j]
// Each state j contributes a line: y = m[j] * x + b[j]
ll lichaoDp(vector<int>& x, vector<ll>& cost) {
    int n = x.size();
    LiChao lct(MAXX);
    vector<ll> dp(n, INF);
    dp[0] = 0;
    // Insert line for state 0: dp[0] + 0*x + 0 (example)
    lct.insert({-x[0], dp[0]});  // slope = -x[j], intercept = dp[j] (problem-specific)
    for (int i = 1; i < n; i++) {
        dp[i] = lct.query(x[i]) + cost[i];
        lct.insert({-x[i], dp[i]});
    }
    return dp[n - 1];
}

int main() {
    LiChao lct(MAXX);

    // Insert some lines: y = m*x + b
    vector<pair<ll,ll>> lines = {
        {2, 1},    // y = 2x + 1
        {-1, 10},  // y = -x + 10
        {0, 5},    // y = 5
        {1, 0},    // y = x
        {3, -5}    // y = 3x - 5
    };

    for (auto [m, b] : lines) {
        lct.insert({m, b});
        cout << "Inserted: y = " << m << "*x + " << b << "\n";
    }

    cout << "\nMinimum y at various x:\n";
    vector<int> queries = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (int x : queries) {
        ll minY = lct.query(x);
        cout << "  x=" << x << " → min y = " << minY << "\n";
    }

    // Verify by brute force
    cout << "\nVerification (brute force):\n";
    for (int x : queries) {
        ll minY = INF;
        for (auto [m, b] : lines)
            minY = min(minY, m * x + b);
        cout << "  x=" << x << " → min y = " << minY << "\n";
    }
    return 0;
}
