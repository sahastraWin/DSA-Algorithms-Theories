/*
=============================================================================
    RECURSION PATTERN 15: MEMOIZATION
    Category: Advanced CP / DP Foundation
    Type: DP Foundation
=============================================================================
INTUITION:
  Memoization = "remember results of recursive calls to avoid redundant work."
  It is TOP-DOWN dynamic programming — write recursion naturally, then add a cache.

  WHEN TO MEMOIZE?
    The same subproblem is computed MULTIPLE TIMES (overlapping subproblems).
    Example: fib(5) calls fib(4) and fib(3); fib(4) calls fib(3) again.
    Memoizing fib(3) avoids recomputing it.

  HOW TO MEMOIZE:
    1. Add a cache (map, array, or hash map) to store results.
    2. Before computing: check if result is already cached. If yes, return it.
    3. After computing: store result in cache before returning.

  MEMOIZATION vs TABULATION (Bottom-Up):
    Memoization (Top-Down):
      - Write recursion naturally
      - Cache stores only needed states
      - Easier to implement
      - Has recursion stack overhead
    Tabulation (Bottom-Up):
      - Fill a table iteratively
      - No recursion stack → often faster
      - Requires knowing the order of computation

  IDENTIFYING MEMOIZABLE PROBLEMS:
    - Optimal substructure: optimal solution built from optimal sub-solutions
    - Overlapping subproblems: same states computed multiple times
    - Pure functions: same input → same output (no side effects)

  STATE DESIGN:
    Parameters of the recursive function = keys of the memo table.
    Reduce parameters to the MINIMUM needed to distinguish subproblems.

  TC: O(unique states)    SC: O(unique states)
*/

#include <bits/stdc++.h>
using namespace std;

// ========================================
// 1. FIBONACCI — naive vs memoized
// ========================================
long long naiveCalls = 0, memoCalls = 0;

long long fibNaive(int n) {
    naiveCalls++;
    if (n <= 1) return n;
    return fibNaive(n-1) + fibNaive(n-2);
}

map<int, long long> fibCache;
long long fibMemo(int n) {
    memoCalls++;
    if (n <= 1) return n;
    if (fibCache.count(n)) return fibCache[n]; // cache hit
    return fibCache[n] = fibMemo(n-1) + fibMemo(n-2); // cache miss → compute + store
}

// ========================================
// 2. LONGEST COMMON SUBSEQUENCE (memoized)
// ========================================
map<pair<int,int>, int> lcsCache;
int lcs(const string& s, const string& t, int i, int j) {
    if (i < 0 || j < 0) return 0;
    auto key = make_pair(i, j);
    if (lcsCache.count(key)) return lcsCache[key];
    if (s[i] == t[j]) return lcsCache[key] = 1 + lcs(s, t, i-1, j-1);
    return lcsCache[key] = max(lcs(s, t, i-1, j), lcs(s, t, i, j-1));
}

// ========================================
// 3. COIN CHANGE (min coins) — memoized
// ========================================
map<int, int> coinCache;
int coinChange(vector<int>& coins, int amount) {
    if (amount < 0) return -1;
    if (amount == 0) return 0;
    if (coinCache.count(amount)) return coinCache[amount];
    int best = INT_MAX;
    for (int c : coins) {
        int sub = coinChange(coins, amount - c);
        if (sub != -1) best = min(best, 1 + sub);
    }
    return coinCache[amount] = (best == INT_MAX ? -1 : best);
}

// ========================================
// 4. 0/1 KNAPSACK — memoized
// ========================================
map<pair<int,int>, int> ksCache;
int knapsack(vector<int>& wt, vector<int>& val, int n, int W) {
    if (n == 0 || W == 0) return 0;
    auto key = make_pair(n, W);
    if (ksCache.count(key)) return ksCache[key];
    if (wt[n-1] > W) return ksCache[key] = knapsack(wt, val, n-1, W);
    return ksCache[key] = max(knapsack(wt, val, n-1, W),
                              val[n-1] + knapsack(wt, val, n-1, W - wt[n-1]));
}

// ========================================
// 5. PARTITION INTO K EQUAL SUBSETS — memoized
// ========================================
unordered_map<int, bool> partCache;
bool canPartitionK(vector<int>& nums, int idx, int k, int target, int cur, int mask) {
    if (k == 0) return true;
    if (cur == target) return canPartitionK(nums, 0, k-1, target, 0, mask);
    if (partCache.count(mask)) return partCache[mask]; // memo by visited mask
    for (int i = idx; i < (int)nums.size(); i++) {
        if (mask & (1<<i)) continue; // already used
        if (cur + nums[i] > target) continue; // exceed
        if (canPartitionK(nums, i+1, k, target, cur+nums[i], mask|(1<<i)))
            return partCache[mask|(1<<i)] = true;
    }
    return partCache[mask] = false;
}

// ========================================
// 6. UNIQUE PATHS — memoized
// ========================================
map<pair<int,int>, int> pathCache;
int uniquePaths(int m, int n) {
    if (m == 1 || n == 1) return 1;
    auto key = make_pair(m, n);
    if (pathCache.count(key)) return pathCache[key];
    return pathCache[key] = uniquePaths(m-1, n) + uniquePaths(m, n-1);
}

int main() {
    cout << "=== FIBONACCI: Naive vs Memoized ===\n";
    naiveCalls = 0; memoCalls = 0; fibCache.clear();
    long long fNaive = fibNaive(20);
    long long fMemo = fibMemo(20);
    cout << "  fib(20) = " << fNaive << " = " << fMemo << "\n";
    cout << "  Naive calls:  " << naiveCalls << "\n";
    cout << "  Memoized calls: " << memoCalls << "\n";
    cout << "  Speedup: " << naiveCalls / memoCalls << "x\n";

    cout << "\n=== LCS (memoized) ===\n";
    lcsCache.clear();
    string s = "AGGTAB", t = "GXTXAYB";
    cout << "  LCS(\"AGGTAB\", \"GXTXAYB\") = "
         << lcs(s, t, s.size()-1, t.size()-1) << "\n"; // Expected: 4

    cout << "\n=== COIN CHANGE (memoized) ===\n";
    coinCache.clear();
    vector<int> coins = {1, 5, 6, 9};
    cout << "  Min coins for 11: " << coinChange(coins, 11) << "\n"; // Expected: 2

    cout << "\n=== 0/1 KNAPSACK (memoized) ===\n";
    ksCache.clear();
    vector<int> wt = {1,3,4,5}, val = {1,4,5,7};
    cout << "  Max value (W=7): " << knapsack(wt, val, 4, 7) << "\n"; // Expected: 9

    cout << "\n=== PARTITION INTO K SUBSETS (memoized) ===\n";
    partCache.clear();
    vector<int> nums = {4,3,2,3,5,2,1};
    int total = 0; for(int x:nums) total+=x;
    bool ok = (total % 4 == 0) && canPartitionK(nums, 0, 4, total/4, 0, 0);
    cout << "  [4,3,2,3,5,2,1] into 4 equal parts: " << boolalpha << ok << "\n"; // true

    cout << "\n=== UNIQUE PATHS (memoized) ===\n";
    pathCache.clear();
    cout << "  3x7 grid: " << uniquePaths(3, 7) << " paths\n"; // Expected: 28
    cout << "  5x5 grid: " << uniquePaths(5, 5) << " paths\n"; // Expected: 70

    cout << "\n=== MEMOIZATION TEMPLATE ===\n";
    cout << "  // Pattern:\n";
    cout << "  // map<StateType, ResultType> memo;\n";
    cout << "  // ResultType solve(State s) {\n";
    cout << "  //   if (base case) return base_value;\n";
    cout << "  //   if (memo.count(s)) return memo[s];\n";
    cout << "  //   ResultType result = ...(recursive calls)...;\n";
    cout << "  //   return memo[s] = result;\n";
    cout << "  // }\n";

    return 0;
}
