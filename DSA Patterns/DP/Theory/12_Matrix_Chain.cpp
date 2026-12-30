/*
 * Matrix Chain Multiplication
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int matrixChain(vector<int>& dims) {
    // dims has n+1 values: matrix i has dims dims[i] x dims[i+1]
    int n = dims.size() - 1;  // number of matrices
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // l = chain length
    for (int l = 2; l <= n; l++) {
        for (int i = 0; i <= n - l; i++) {
            int j = i + l - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k + 1][j]
                           + dims[i] * dims[k + 1] * dims[j + 1];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    vector<int> d = {10, 30, 5, 60};
    assert(matrixChain(d) == 4500);
    cout << "Matrix Chain Multiplication: all checks passed\n";
    return 0;
}
