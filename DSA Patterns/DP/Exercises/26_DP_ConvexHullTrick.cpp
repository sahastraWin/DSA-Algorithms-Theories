/*
=============================================================================
    DP PATTERN 26: DP WITH CONVEX HULL TRICK (CHT)
    Category: Advanced DP
    State: dp[i] = min(m[j]*x[i] + b[j]) optimized with line queries
=============================================================================
INTUITION:
  The Convex Hull Trick speeds up DP transitions of the form:
    dp[i] = min over j < i of: f(j) + cost(j, i)
  when cost(j, i) can be written as: a(j) * b(i) + c(j)
  i.e., a LINE: y = m*x + b where m = a(j), b = c(j), x = b(i).

  APPROACH:
    Maintain a set of lines (each j contributes a line).
    For each new query x = b(i), find the minimum y among all lines.
    This minimum can be found in O(1) amortized using a monotone deque
    (if query points are monotone) or O(log n) with sorted set.

  CLASSIC EXAMPLE: Minimum cost to partition array.
    dp[i] = min cost to split array[0..i-1] into groups.
    dp[i] = dp[j] + (prefix[i] - prefix[j])^2  =>  This expands to:
    dp[i] = dp[j] + prefix[i]^2 - 2*prefix[i]*prefix[j] + prefix[j]^2
          = (dp[j] + prefix[j]^2) - (2*prefix[j]) * prefix[i] + prefix[i]^2
    Line: m = -2*prefix[j],  b = dp[j] + prefix[j]^2,  x = prefix[i]
    dp[i] = min_line(m, b)(x) + prefix[i]^2

  TC: O(n log n) with sorted set, O(n) with monotone deque (if monotone queries)
  SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll LINF = 1e18;

// Line: y = m*x + b
struct Line {
    ll m, b;
    ll eval(ll x) const { return m * x + b; }
    // Intersection x-coordinate of this line and line l
    // Returns numerator/denominator (to avoid float)
    bool bad(const Line& l1, const Line& l2) const {
        // 'this' line is never optimal if it's above the intersection of l1 and l2
        // Using cross multiplication to avoid division
        return (__int128)(l2.b - b) * (m - l1.m) <= (__int128)(b - l1.b) * (l2.m - m);
    }
};

// Convex Hull Trick structure (monotone queries, monotone slopes)
struct CHT {
    deque<Line> hull;

    void addLine(ll m, ll b) {
        Line l = {m, b};
        while (hull.size() >= 2 && hull.back().bad(hull[hull.size()-2], l))
            hull.pop_back();
        hull.push_back(l);
    }

    // Query minimum (for monotone increasing x)
    ll queryMin(ll x) {
        while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x))
            hull.pop_front();
        return hull[0].eval(x);
    }
};

// EXAMPLE: Minimum cost to split array
// Cost of a segment [i+1..j] = (sum[i+1..j])^2
// dp[j] = min over i < j: dp[i] + (prefix[j] - prefix[i])^2
vector<ll> minCostSplit(vector<int>& arr) {
    int n = arr.size();
    vector<ll> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i+1] = prefix[i] + arr[i];

    vector<ll> dp(n + 1, LINF);
    dp[0] = 0;

    CHT cht;
    // Add line for j=0: m = -2*prefix[0], b = dp[0] + prefix[0]^2
    cht.addLine(-2 * prefix[0], dp[0] + prefix[0] * prefix[0]);

    for (int i = 1; i <= n; i++) {
        ll x = prefix[i];
        dp[i] = cht.queryMin(x) + x * x;
        // Add line for j=i
        cht.addLine(-2 * prefix[i], dp[i] + prefix[i] * prefix[i]);
    }
    return dp;
}

// EXAMPLE 2: Slope Trick hint — simplest CHT application
// For each i, dp[i] = min over j<i of (dp[j] + (i-j)*(i-j))
vector<ll> minCostQuadratic(int n) {
    vector<ll> dp(n + 1, LINF);
    dp[0] = 0;
    CHT cht;
    cht.addLine(0, 0); // j=0: m=-2*0=0, b=dp[0]+0=0, after rearranging

    // Simplified version without CHT for clarity:
    // dp[i] = min(dp[j] + (i-j)^2) = min(dp[j] + j^2 - 2*i*j + i^2)
    // Line for j: m = -2j, b = dp[j]+j^2,  query at x=i
    // Rebuild properly:
    CHT cht2;
    cht2.addLine(-2 * 0, dp[0] + 0 * 0);
    for (int i = 1; i <= n; i++) {
        dp[i] = cht2.queryMin(i) + (ll)i * i;
        cht2.addLine(-2 * i, dp[i] + (ll)i * i);
    }
    return dp;
}

int main() {
    cout << "DP with Convex Hull Trick:\n";

    cout << "Min cost split (segments with squared sum cost):\n";
    vector<int> arr = {1, 2, 3, 4, 5};
    auto dp = minCostSplit(arr);
    cout << "  Array [1,2,3,4,5], dp[5] = " << dp[5] << "\n"; // Min cost to cover all

    cout << "\nMin quadratic DP (dp[i] = min(dp[j] + (i-j)^2)):\n";
    auto dp2 = minCostQuadratic(5);
    for (int i = 0; i <= 5; i++)
        cout << "  dp[" << i << "] = " << dp2[i] << "\n";

    return 0;
}
