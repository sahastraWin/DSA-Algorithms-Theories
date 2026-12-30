/*
 * Sudoku Solver
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isValid(vector<vector<char>>& board, int row, int col, char num) {
    // Check row
    for (int c = 0; c < 9; c++)
        if (board[row][c] == num) return false;

    // Check column
    for (int r = 0; r < 9; r++)
        if (board[r][col] == num) return false;

    // Check 3×3 box
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int r = boxRow; r < boxRow + 3; r++)
        for (int c = boxCol; c < boxCol + 3; c++)
            if (board[r][c] == num) return false;

    return true;
}

bool solveSudoku(vector<vector<char>>& board) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board[row][col] != '.') continue;  // already filled

            for (char num = '1'; num <= '9'; num++) {
                if (isValid(board, row, col, num)) {
                    board[row][col] = num;               // MAKE

                    if (solveSudoku(board)) return true; // RECURSE

                    board[row][col] = '.';               // UNDO
                }
            }

            return false;  // no valid number fits → backtrack
        }
    }

    return true;   // all cells filled — puzzle solved!
}

int main() {
    vector<string> s = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1", "7...2...6", ".6....28.", "...419..5", "....8..79"};
    vector<vector<char>> b;
    for (auto& r : s) b.push_back(vector<char>(r.begin(), r.end()));
    assert(solveSudoku(b));
    assert(string(b[0].begin(), b[0].end()) == "534678912");
    cout << "Sudoku Solver: all checks passed\n";
    return 0;
}
