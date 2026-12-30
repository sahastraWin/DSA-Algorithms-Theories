/*
=============================================================================
    DP PATTERN 16: MAXIMAL SQUARE
    Category: Grid & Matrix
    State: dp[i][j] = 1 + min(top, left, diagonal)
=============================================================================
INTUITION:
  Find the largest square containing only 1s in a binary matrix.
  Return its area.

  KEY INSIGHT:
    dp[i][j] = side length of the largest square whose bottom-right corner
    is at (i, j).

  RECURRENCE:
    If matrix[i][j] == '0':  dp[i][j] = 0
    Else:
      dp[i][j] = 1 + min(dp[i-1][j],   // top
                         dp[i][j-1],   // left
                         dp[i-1][j-1]) // diagonal

  WHY MIN? The square at (i,j) is limited by the smallest square among
  its top, left, and diagonal neighbors. All three must be at least k
  for a k-side square to exist at (i,j).

  MAXIMAL RECTANGLE: use histogram approach with monotonic stack.

  TC: O(m*n)   SC: O(m*n) or O(n) space-optimized
*/

#include <bits/stdc++.h>
using namespace std;

int maximalSquare(vector<vector<char>>& matrix) {
    int m = matrix.size(), n = matrix[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    int maxSide = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == '0') { dp[i][j] = 0; continue; }
            if (i == 0 || j == 0) { dp[i][j] = 1; }
            else dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
            maxSide = max(maxSide, dp[i][j]);
        }
    }
    return maxSide * maxSide; // return area
}

// Count all squares of all sizes
int countSquares(vector<vector<int>>& matrix) {
    int m = matrix.size(), n = matrix[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    int count = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 0) continue;
            dp[i][j] = (i == 0 || j == 0) ? 1 : 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
            count += dp[i][j]; // dp[i][j] = number of squares ending here
        }
    }
    return count;
}

int main() {
    cout << "Maximal Square:\n";
    vector<vector<char>> m1 = {{'1','0','1','0','0'},
                                {'1','0','1','1','1'},
                                {'1','1','1','1','1'},
                                {'1','0','0','1','0'}};
    cout << "  Matrix 4x5: " << maximalSquare(m1) << "\n"; // Expected: 4

    vector<vector<char>> m2 = {{'0','1'},{'1','0'}};
    cout << "  Matrix 2x2: " << maximalSquare(m2) << "\n"; // Expected: 1

    cout << "\nCount All Squares:\n";
    vector<vector<int>> m3 = {{0,1,1,1},{1,1,1,1},{0,1,1,1}};
    cout << "  3x4 matrix: " << countSquares(m3) << "\n"; // Expected: 15

    return 0;
}
