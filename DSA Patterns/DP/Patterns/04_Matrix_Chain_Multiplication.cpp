#include <bits/stdc++.h>
using namespace std;

long long matrixChainMultiplication(vector<int>& dims) {
    int n = dims.size() - 1; // number of matrices

    // dp[i][j] = min cost to multiply matrices i..j
    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;

            // Try every split point k
            for (int k = i; k < j; k++) {
                long long cost = dp[i][k] + dp[k + 1][j]
                               + 1LL * dims[i] * dims[k + 1] * dims[j + 1];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    vector<int> dims = {10, 30, 5, 60};
    cout << matrixChainMultiplication(dims) << "\n"; // 4500
    return 0;
}

/*
🧠 INTUITION:
The last multiplication splits the chain into (i..k) and (k+1..j). Each part
is solved optimally on its own, then we pay to multiply the two resulting
matrices: dims[i] x dims[k+1] times dims[k+1] x dims[j+1].

⏱️ TC / SC:
Time O(n^3), Space O(n^2)
*/
