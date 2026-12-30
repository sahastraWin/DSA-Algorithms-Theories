/*
=============================================================================
QUESTION:
    Implement CDQ Divide and Conquer (陈丹琦分治) to solve:
    Given Q operations (updates and queries) on a 2D/3D grid offline,
    compute the answer to each query where a query asks for the sum
    of updates with (t < query.t) AND (x <= query.x) AND (y <= query.y).
    Solve in O(Q log^2 Q) without 2D/3D data structures.

INTUITION:
    CDQ (named after Danqi Chen) solves multi-dimensional range problems
    by reducing a d-dimensional problem to (d-1) dimensions using
    Divide and Conquer.

    KEY INSIGHT — SPLIT TIME ORDERING:
      Sort all operations by the first dimension (e.g., time t).
      Divide into LEFT half and RIGHT half.
      A query in RIGHT half can only be affected by updates in LEFT half
      (because LEFT has earlier timestamps).

    CDQ RECURSION:
      cdq(ops, l, r):
        if l == r: return
        mid = (l + r) / 2
        cdq(ops, l, mid)     ← solve left half independently
        cdq(ops, mid+1, r)   ← solve right half independently
        // Now handle cross contributions: LEFT updates → RIGHT queries
        merge step: sort LEFT by x, sort RIGHT by x
        Use two-pointer + BIT on y dimension to count contributions

    MERGE STEP (cross contribution):
      Two-pointer on x: for each right query, process all left updates
      with x <= query.x, add them into a BIT over y.
      Query the BIT for sum of y <= query.y.
      Clean up the BIT (undo inserts).

    GENERALIZATION:
      1D: just sort and process in order
      2D: CDQ gives O(Q log^2 Q), replacing a 2D BIT (O(Q log^2 Q) same complexity)
      3D: CDQ outer gives O(Q log^3 Q)

    ADVANTAGE over 2D/3D BIT:
      Simpler to implement for high dimensions.
      Works offline (queries known in advance).
      Memory: O(Q log Q) vs O(n^3) for 3D BIT.

TC: O(Q log^2 Q)  for 3D range (2 CDQ dimensions + 1 BIT dimension)
SC: O(Q log Q)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ── 1D BIT for y-dimension ────────────────────────────────────────────────
struct BIT {
    int n;
    vector<ll> tree;
    BIT(int n) : n(n), tree(n + 1, 0LL) {}
    void update(int i, ll v) { for (i++; i<=n; i+=i&(-i)) tree[i]+=v; }
    ll query(int i) { ll s=0; for(i++;i>0;i-=i&(-i)) s+=tree[i]; return s; }
    void clear(int i) { for(i++;i<=n;i+=i&(-i)) tree[i]=0; }
};

// ── Operation structure ───────────────────────────────────────────────────
struct Op {
    int t, x, y;    // 3 dimensions: time, x-coord, y-coord
    ll  val;        // for updates: value added; for queries: answer accumulates here
    int type;       // 0 = update, 1 = query
    int idx;        // original index (for storing answers)
};

int  MAXY = 1000;
BIT  bit(1001);

vector<ll> answers;

// CDQ on dimension x (already sorted by t via recursion structure)
void cdq(vector<Op>& ops, int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(ops, l, mid);
    cdq(ops, mid + 1, r);

    // Cross contribution: left updates → right queries
    // Sort left part by x, right part by x (stable, using merge sort style)
    vector<Op> leftOps, rightOps;
    for (int i = l; i <= mid; i++) if (ops[i].type == 0) leftOps.push_back(ops[i]);
    for (int i = mid+1; i <= r; i++) if (ops[i].type == 1) rightOps.push_back(ops[i]);

    sort(leftOps.begin(), leftOps.end(), [](const Op& a, const Op& b){ return a.x < b.x; });
    sort(rightOps.begin(), rightOps.end(), [](const Op& a, const Op& b){ return a.x < b.x; });

    int j = 0;
    vector<int> toClean;
    for (int i = 0; i < (int)rightOps.size(); i++) {
        while (j < (int)leftOps.size() && leftOps[j].x <= rightOps[i].x) {
            bit.update(leftOps[j].y, leftOps[j].val);
            toClean.push_back(leftOps[j].y);
            j++;
        }
        answers[rightOps[i].idx] += bit.query(rightOps[i].y);
    }
    // Clean up BIT
    for (int y : toClean) bit.clear(y);

    // Merge sort ops[l..r] by x to maintain sorted order for parent calls
    inplace_merge(ops.begin() + l, ops.begin() + mid + 1, ops.begin() + r + 1,
        [](const Op& a, const Op& b){ return a.x < b.x; });
}

int main() {
    // Operations: (type, t, x, y, val/queryIdx)
    // Updates: add val at (t, x, y)
    // Queries: how many updates have t'<t, x'<=x, y'<=y?
    int MAXY = 10;
    bit = BIT(MAXY + 1);

    // Example: 3D dominance counting
    // Update(t=1,x=2,y=3,val=5), Update(t=2,x=4,y=1,val=3), ...
    // Query(t=5,x=4,y=4): sum of updates with t<5, x<=4, y<=4
    vector<Op> ops = {
        {1, 2, 3, 5,  0, -1},   // update: time=1, x=2, y=3, val=5
        {2, 4, 1, 3,  0, -1},   // update: time=2, x=4, y=1, val=3
        {3, 1, 5, 2,  0, -1},   // update: time=3, x=1, y=5, val=2
        {4, 3, 2, 7,  0, -1},   // update: time=4, x=3, y=2, val=7
        {5, 4, 4, 0,  1,  0},   // query: t=5, x<=4, y<=4 → idx 0
        {6, 5, 5, 1,  1,  1},   // query: t=6, x<=5, y<=5 → idx 1
        {7, 2, 6, 0,  1,  2},   // query: t=7, x<=2, y<=6 → idx 2
    };

    int qCnt = 3;
    answers.assign(qCnt, 0LL);

    // Sort by time (first dimension)
    sort(ops.begin(), ops.end(), [](const Op& a, const Op& b){ return a.t < b.t; });

    cdq(ops, 0, (int)ops.size() - 1);

    cout << "CDQ 3D dominance query results:\n";
    cout << "  Query 0 (x<=4, y<=4, t<5): sum = " << answers[0] << "\n"; // 5+3 = 8
    cout << "  Query 1 (x<=5, y<=5, t<6): sum = " << answers[1] << "\n"; // 5+3+2+7 = 17
    cout << "  Query 2 (x<=2, y<=6, t<7): sum = " << answers[2] << "\n"; // 5+2 = 7

    cout << "\nCDQ complexity: O(Q log^2 Q)\n";
    cout << "Advantage: no 3D BIT needed, works offline in O(Q log^2 Q)\n";
    return 0;
}
