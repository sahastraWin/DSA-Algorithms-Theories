/*
 * Bit Counting Tricks - All Variants
 * Theory code from the "Bit-Manipulation" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> countBitsDP(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++)
        dp[i] = dp[i >> 1] + (i & 1);
        // dp[i] = dp[i/2] + (is i odd?)
        // Right shift removes LSB, recursing on i/2
    return dp;
}

int main() {
    vector<int> want = {0, 1, 1, 2, 1, 2};
    assert(countBitsDP(5) == want);
    cout << "Bit Counting Tricks: all checks passed\n";
    return 0;
}
