/*
 * Memoization - Recursion + Caching
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Fibonacci with memoization
unordered_map<int, long long> memo;

long long fib(int n) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];     // return cached result
    memo[n] = fib(n - 1) + fib(n - 2);   // compute and cache
    return memo[n];
}
// Time: O(n) — each subproblem computed once
// Space: O(n) memo + O(n) stack

// Cleaner with vector memo:
vector<long long> dp(100, -1);

long long fibMemo(int n) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = fibMemo(n-1) + fibMemo(n-2);
}

int main() {
    assert(fib(50) == 12586269025LL && fibMemo(50) == 12586269025LL);
    cout << "Memoization: all checks passed\n";
    return 0;
}
