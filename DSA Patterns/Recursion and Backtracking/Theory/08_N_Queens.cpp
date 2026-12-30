/*
 * N-Queens - The Classic Backtracking Problem
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isSafe(vector<string>& board, int row, int col, int n) {
    // Check column
    for (int r = 0; r < row; r++)
        if (board[r][col] == 'Q') return false;

    // Check upper-left diagonal
    for (int r = row - 1, c = col - 1; r >= 0 && c >= 0; r--, c--)
        if (board[r][c] == 'Q') return false;

    // Check upper-right diagonal
    for (int r = row - 1, c = col + 1; r >= 0 && c < n; r--, c++)
        if (board[r][c] == 'Q') return false;

    return true;
}

void backtrack(vector<string>& board, int row, int n,
               vector<vector<string>>& result) {
    if (row == n) {
        result.push_back(board);             // all queens placed!
        return;
    }

    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col, n)) {
            board[row][col] = 'Q';           // MAKE: place queen
            backtrack(board, row + 1, n, result);  // RECURSE: next row
            board[row][col] = '.';           // UNDO: remove queen
        }
    }
}

vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> result;
    vector<string> board(n, string(n, '.'));
    backtrack(board, 0, n, result);
    return result;
}
// n=4 → 2 solutions

void backtrackFast(int row, int n,
                   vector<bool>& cols, vector<bool>& diag1, vector<bool>& diag2,
                   vector<int>& placement, vector<vector<string>>& result) {
    if (row == n) {
        // Build board from placement
        vector<string> board(n, string(n, '.'));
        for (int r = 0; r < n; r++)
            board[r][placement[r]] = 'Q';
        result.push_back(board);
        return;
    }

    for (int col = 0; col < n; col++) {
        int d1 = row - col + n;   // diagonal identifier (top-left to bottom-right)
        int d2 = row + col;       // anti-diagonal identifier

        if (cols[col] || diag1[d1] || diag2[d2]) continue;  // PRUNE

        cols[col] = diag1[d1] = diag2[d2] = true;           // MAKE
        placement[row] = col;
        backtrackFast(row + 1, n, cols, diag1, diag2, placement, result);  // RECURSE
        cols[col] = diag1[d1] = diag2[d2] = false;          // UNDO
    }
}
// Time: O(n!) worst case, O(1) per validity check

int main() {
    assert(solveNQueens(4).size() == 2 && solveNQueens(6).size() == 4);
    int n = 8;
    vector<bool> cols(n, false), d1(2 * n, false), d2(2 * n, false);
    vector<int> place(n);
    vector<vector<string>> res;
    backtrackFast(0, n, cols, d1, d2, place, res);
    assert(res.size() == 92);
    cout << "N-Queens: all checks passed\n";
    return 0;
}
