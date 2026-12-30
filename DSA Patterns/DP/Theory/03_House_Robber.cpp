/*
 * House Robber
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

namespace table {

int rob(vector<int>& arr) {
    int n = arr.size();
    if (n == 1) return arr[0];
    vector<int> dp(n);
    dp[0] = arr[0];
    dp[1] = max(arr[0], arr[1]);
    for (int i = 2; i < n; i++)
        dp[i] = max(dp[i - 1], dp[i - 2] + arr[i]);
    return dp[n - 1];
}

}  // namespace table

namespace optimised {

int rob(vector<int>& arr) {
    int prev2 = 0, prev1 = 0;
    for (int x : arr) {
        int curr = max(prev1, prev2 + x);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

}  // namespace optimised

int main() {
    vector<int> a = {2, 7, 9, 3, 1};
    assert(table::rob(a) == 12 && optimised::rob(a) == 12);
    cout << "House Robber: all checks passed\n";
    return 0;
}
