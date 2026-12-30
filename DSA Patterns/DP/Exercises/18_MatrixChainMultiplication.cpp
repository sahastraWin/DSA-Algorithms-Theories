/*
=============================================================================
    DP PATTERN 18: MATRIX CHAIN MULTIPLICATION
    Category: Interval DP
    State: dp[i][j] = min(dp[i][k] + dp[k+1][j] + cost) for i <= k < j
=============================================================================
INTUITION:
  Given a chain of matrices, find the optimal parenthesization that minimizes
  total scalar multiplications. Matrices are given as dimensions p[].
  Matrix i has dimensions p[i-1] x p[i].

  INTERVAL DP (fill by increasing chain length):
    dp[i][j] = min cost to multiply matrices i through j.
    Base: dp[i][i] = 0 (single matrix, no cost).
    For chain length > 1, try every split point k:
      dp[i][j] = min over all k from i to j-1:
                   dp[i][k] + dp[k+1][j] + p[i-1]*p[k]*p[j]
    The last term is the cost of multiplying two resulting matrices.

  TC: O(n^3)   SC: O(n^2)
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// p[i] = dimensions array: matrix i has p[i-1] x p[i]
// Returns minimum number of scalar multiplications
int matrixChainMultiplication(vector<int>& p) {
    int n = p.size() - 1; // number of matrices
    vector<vector<int>> dp(n, vector<int>(n, 0));
    vector<vector<int>> split(n, vector<int>(n, 0)); // for reconstruction

    // len = chain length
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k+1][j] + p[i] * p[k+1] * p[j+1];
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }
    return dp[0][n-1];
}

// Reconstruct optimal parenthesization
void printOptimal(vector<vector<int>>& split, int i, int j) {
    if (i == j) { cout << "M" << (i+1); return; }
    cout << "(";
    printOptimal(split, i, split[i][j]);
    printOptimal(split, split[i][j]+1, j);
    cout << ")";
}

int main() {
    cout << "Matrix Chain Multiplication:\n";

    // 3 matrices: 10x30, 30x5, 5x60
    vector<int> p1 = {10, 30, 5, 60};
    cout << "  Dims [10,30,5,60]: " << matrixChainMultiplication(p1) << "\n"; // Expected: 27000

    // 4 matrices: 40x20, 20x30, 30x10, 10x30
    vector<int> p2 = {40, 20, 30, 10, 30};
    cout << "  Dims [40,20,30,10,30]: " << matrixChainMultiplication(p2) << "\n"; // Expected: 26000

    // Reconstruction
    int n = p2.size() - 1;
    vector<vector<int>> dp(n, vector<int>(n, 0));
    vector<vector<int>> split(n, vector<int>(n, 0));
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1; dp[i][j] = INF;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k+1][j] + p2[i]*p2[k+1]*p2[j+1];
                if (cost < dp[i][j]) { dp[i][j] = cost; split[i][j] = k; }
            }
        }
    }
    cout << "  Optimal parenthesization: ";
    printOptimal(split, 0, n-1);
    cout << "\n";

    return 0;
}
