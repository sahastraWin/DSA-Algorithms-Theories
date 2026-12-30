/*
 * Problem: Given N matrices, find the minimum number of scalar
 * multiplications to compute their product.
 * Matrix i has dimensions dims[i-1] x dims[i].
 * (Matrix i is dims[i-1] rows × dims[i] cols, 1-indexed)
 *
 * Input:
 * N = 4 matrices
 * dims = [10, 30, 5, 60, 10]
 * Matrix 1: 10x30, Matrix 2: 30x5, Matrix 3: 5x60, Matrix 4: 60x10
 *
 * Output: 5000, split ((M1 x M2) x (M3 x M4))
 * (M1*M2): 10*30*5 = 1500 → 10x5
 * (M3*M4): 5*60*10 = 3000 → 5x10
 * Multiply both: 10*5*10 = 500, total = 1500+3000+500 = 5000
 * Compare: ((M1*M2)*M3)*M4   = 1500+3000+6000 = 10500
 *          M1*(M2*(M3*M4))   = 3000+1500+3000 = 7500
 *          (M1*(M2*M3))*M4   = 9000+18000+6000 = 33000
 *
 * Intuition:
 * - dp[i][j] = min multiplications to compute product of matrices i..j
 * - Split at position k: (M_i * ... * M_k) * (M_{k+1} * ... * M_j)
 * - Cost of split at k:
 *   dp[i][k] + dp[k+1][j] + dims[i-1] * dims[k] * dims[j]
 *   (the last term = cost to multiply the two resulting matrices)
 * - dp[i][j] = min over k in [i, j-1] of above
 * - Base: dp[i][i] = 0 (single matrix, no multiplication needed)
 * - Fill by increasing LENGTH of interval (len = j - i + 1)
 *
 * HOW TO THINK:
 * "Where do I place the LAST multiplication?"
 * That split point k divides [i..j] into two groups.
 * Left group and right group are solved recursively.
 * The final multiplication costs dims[i-1]*dims[k]*dims[j].
 *
 * TC: O(N^3) — O(N^2) states, O(N) transitions each
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int dp[105][105];
int dims[105];  // dims[i-1] x dims[i] = size of matrix i (1-indexed)
int n;          // number of matrices

int matrixChain() {
    /*
     * Intuition:
     * - dp[i][j] = min cost to multiply matrices i through j
     * - Try every split point k: left=(i..k), right=(k+1..j)
     * - Merge cost = dims[i-1] * dims[k] * dims[j]
     *   (multiplying (dims[i-1] x dims[k]) by (dims[k] x dims[j]) matrix)
     * - Fill table by increasing interval length
     */

    // Base case: single matrices cost 0
    for (int i = 1; i <= n; i++) dp[i][i] = 0;

    // Fill by increasing length
    for (int len = 2; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;

            // Try all split points k
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k+1][j]
                           + dims[i-1] * dims[k] * dims[j];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    return dp[1][n];
}

// Reconstruct optimal parenthesization
int split[105][105];  // split[i][j] = best k for interval [i,j]

void printOptimal(int i, int j) {
    if (i == j) {
        cout << "M" << i;
        return;
    }
    cout << "(";
    printOptimal(i, split[i][j]);
    cout << " x ";
    printOptimal(split[i][j] + 1, j);
    cout << ")";
}

int matrixChainWithSplit() {
    for (int i = 1; i <= n; i++) dp[i][i] = 0;

    for (int len = 2; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k+1][j]
                           + dims[i-1] * dims[k] * dims[j];
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }
    return dp[1][n];
}

int main() {
    cin >> n;
    for (int i = 0; i <= n; i++) cin >> dims[i];
    cout << matrixChainWithSplit() << "\n";
    printOptimal(1, n);
    cout << "\n";

    /*
     * TC: O(N^3)
     * SC: O(N^2)
     */
}
