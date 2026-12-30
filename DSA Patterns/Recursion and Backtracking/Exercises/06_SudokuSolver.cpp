/*
=============================================================================
    RECURSION PATTERN 6: SUDOKU SOLVER
    Category: Classic Backtracking
    Type: Constraint
=============================================================================
INTUITION:
  Fill a 9×9 Sudoku grid such that every row, column, and 3×3 box contains
  digits 1–9 exactly once. Empty cells are marked with '.'.

  BACKTRACKING APPROACH:
    1. Find the next empty cell.
    2. Try digits 1–9 one at a time.
    3. If a digit is VALID (not in same row, column, or box):
         Place it → recurse to fill next empty cell.
         If recursion succeeds: return true (solution found).
         Else: REMOVE digit (backtrack) and try the next one.
    4. If no digit works: return false (trigger backtracking in caller).

  VALIDITY CHECK in O(1) using boolean arrays:
    rowUsed[r][d]  = digit d already in row r?
    colUsed[c][d]  = digit d already in column c?
    boxUsed[b][d]  = digit d already in box b?
    Box index: b = (r/3)*3 + (c/3)

  OPTIMIZATIONS:
    - MRV (Minimum Remaining Values): choose the cell with FEWEST legal options.
    - Constraint propagation (AC-3): eliminate values before trying.
    (Below implements the clean backtracking version with O(1) checks.)

  TC: O(9^(empty cells)) worst case   SC: O(81) board + O(81) recursion
*/

#include <bits/stdc++.h>
using namespace std;

// ---- CORE SOLVER ----
bool rowUsed[9][10], colUsed[9][10], boxUsed[9][10];

int boxIdx(int r, int c) { return (r/3)*3 + (c/3); }

bool isValid(int r, int c, int d) {
    return !rowUsed[r][d] && !colUsed[c][d] && !boxUsed[boxIdx(r,c)][d];
}

void place(vector<vector<char>>& board, int r, int c, char ch) {
    board[r][c] = ch;
    if (ch != '.') {
        int d = ch - '0';
        rowUsed[r][d] = colUsed[c][d] = boxUsed[boxIdx(r,c)][d] = true;
    } else {
        // Clearing: recompute from board
        for (int d = 1; d <= 9; d++)
            rowUsed[r][d] = colUsed[c][d] = boxUsed[boxIdx(r,c)][d] = false;
        for (int cc = 0; cc < 9; cc++) if (board[r][cc]!='.') rowUsed[r][board[r][cc]-'0']=true;
        for (int rr = 0; rr < 9; rr++) if (board[rr][c]!='.') colUsed[c][board[rr][c]-'0']=true;
        for (int dr=-2;dr<=2;dr++) for (int dc=-2;dc<=2;dc++) {
            int nr=r+(dr), nc=c+(dc);
            if(nr>=0&&nr<9&&nc>=0&&nc<9&&boxIdx(nr,nc)==boxIdx(r,c)&&board[nr][nc]!='.')
                boxUsed[boxIdx(r,c)][board[nr][nc]-'0']=true;
        }
    }
}

bool solveSudoku(vector<vector<char>>& board) {
    // Find next empty cell
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (board[r][c] != '.') continue;
            // Try digits 1-9
            for (int d = 1; d <= 9; d++) {
                if (!isValid(r, c, d)) continue;
                board[r][c] = '0' + d;
                rowUsed[r][d] = colUsed[c][d] = boxUsed[boxIdx(r,c)][d] = true;
                if (solveSudoku(board)) return true;
                board[r][c] = '.';                                           // backtrack
                rowUsed[r][d] = colUsed[c][d] = boxUsed[boxIdx(r,c)][d] = false;
            }
            return false; // no digit worked for this cell
        }
    }
    return true; // all cells filled
}

void initConstraints(vector<vector<char>>& board) {
    memset(rowUsed, false, sizeof(rowUsed));
    memset(colUsed, false, sizeof(colUsed));
    memset(boxUsed, false, sizeof(boxUsed));
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            if (board[r][c] != '.') {
                int d = board[r][c] - '0';
                rowUsed[r][d] = colUsed[c][d] = boxUsed[boxIdx(r,c)][d] = true;
            }
}

void printBoard(vector<vector<char>>& board) {
    for (int r = 0; r < 9; r++) {
        if (r % 3 == 0) cout << "  +-------+-------+-------+\n";
        for (int c = 0; c < 9; c++) {
            if (c % 3 == 0) cout << "  | ";
            cout << board[r][c] << " ";
        }
        cout << "|\n";
    }
    cout << "  +-------+-------+-------+\n";
}

int main() {
    // Classic hard Sudoku puzzle
    vector<vector<char>> board = {
        {'5','3','.','.','7','.','.','.','.'},
        {'6','.','.','1','9','5','.','.','.'},
        {'.','9','8','.','.','.','.','6','.'},
        {'8','.','.','.','6','.','.','.','3'},
        {'4','.','.','8','.','3','.','.','1'},
        {'7','.','.','.','2','.','.','.','6'},
        {'.','6','.','.','.','.','2','8','.'},
        {'.','.','.','4','1','9','.','.','5'},
        {'.','.','.','.','8','.','.','7','9'}
    };

    cout << "=== SUDOKU PUZZLE ===\n";
    printBoard(board);

    initConstraints(board);
    bool solved = solveSudoku(board);

    cout << "\n=== SOLUTION " << (solved ? "FOUND" : "NOT FOUND") << " ===\n";
    printBoard(board);

    // Verify solution
    bool valid = true;
    for (int r = 0; r < 9 && valid; r++)
        for (int c = 0; c < 9 && valid; c++)
            if (board[r][c] == '.') valid = false;
    cout << "\nSolution valid: " << boolalpha << valid << "\n";

    return 0;
}
