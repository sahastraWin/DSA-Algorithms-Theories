/*
 * The Two Styles - Top-Down vs Bottom-Up
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

namespace top_down {

// Fibonacci — Top Down
unordered_map<int, long long> memo;

long long fib(int n) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];     // cache hit
    return memo[n] = fib(n - 1) + fib(n - 2); // cache miss → compute and store
}

}  // namespace top_down

namespace bottom_up {

// Fibonacci — Bottom Up
long long fib(int n) {
    if (n <= 1) return n;
    vector<long long> dp(n + 1);
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

}  // namespace bottom_up

namespace two_variables {

// Fibonacci — O(1) space
long long fib(int n) {
    if (n <= 1) return n;
    long long prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

}  // namespace two_variables

int main() {
    assert(top_down::fib(50) == 12586269025LL);
    assert(bottom_up::fib(50) == 12586269025LL);
    assert(two_variables::fib(50) == 12586269025LL);
    cout << "The Two Styles: all checks passed\n";
    return 0;
}
