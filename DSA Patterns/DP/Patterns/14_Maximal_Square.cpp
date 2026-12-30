#include <bits/stdc++.h>
using namespace std;

int maximalSquare(vector<vector<char>>& matrix) {
    int rows = matrix.size(), cols = matrix[0].size();
    int maxSide = 0;

    // dp[r][c] = side of the largest all-1 square with bottom-right corner (r, c)
    vector<vector<int>> dp(rows, vector<int>(cols, 0));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (matrix[r][c] == '1') {
                if (r == 0 || c == 0) dp[r][c] = 1;
                else dp[r][c] = min({dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1]}) + 1;
                maxSide = max(maxSide, dp[r][c]);
            }
        }
    }
    return maxSide * maxSide;
}

int main() {
    vector<vector<char>> matrix = {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}
    };
    cout << maximalSquare(matrix) << "\n"; // 4
    return 0;
}

/*
🧠 INTUITION:
A square growing from the bottom-right corner is limited by its weakest
neighbour (up, left, diagonal). Taking the minimum of the three and adding 1
gives the biggest square that fits.

⏱️ TC / SC:
Time O(rows * cols), Space O(rows * cols) -> O(cols) with a rolling row
*/
