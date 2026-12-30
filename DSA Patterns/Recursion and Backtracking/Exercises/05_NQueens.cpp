/*
=============================================================================
    RECURSION PATTERN 5: N-QUEENS PROBLEM
    Category: Classic Backtracking
    Type: Constraint
=============================================================================
INTUITION:
  Place N queens on an N×N board such that no two queens attack each other.
  Queens attack in the same row, column, or diagonal.

  BACKTRACKING APPROACH:
    - Place queens one row at a time (row i = i-th queen).
    - For each row, try each column.
    - If placing a queen here is SAFE (no conflict), place it and recurse.
    - If the recursive call fails (or we try all options), REMOVE the queen
      (backtrack) and try the next column.
    - If all N queens are placed (row == N), we have a solution.

  SAFETY CHECK:
    For a queen at (row, col), check all PREVIOUSLY placed queens (rows 0..row-1):
    - Same column: prevCol == col
    - Same diagonal: |prevRow - row| == |prevCol - col|

  OPTIMIZATION: Use boolean arrays for O(1) safety checks.
    cols[c]    = is column c occupied?
    diag1[r-c] = is the "/" diagonal occupied? (r-c is constant along "/" diag)
    diag2[r+c] = is the "\" diagonal occupied? (r+c is constant along "\" diag)

  TC: O(N!)  SC: O(N)
*/

#include <bits/stdc++.h>
using namespace std;

// ---- SOLUTION 1: Basic backtracking ----
int solutionCount = 0;
vector<vector<string>> allBoards;

bool isSafe(vector<int>& board, int row, int col, int n) {
    for (int r = 0; r < row; r++) {
        if (board[r] == col) return false;                    // same column
        if (abs(board[r] - col) == abs(r - row)) return false; // diagonal
    }
    return true;
}

void solveNQueens(int row, int n, vector<int>& board) {
    if (row == n) {
        solutionCount++;
        // Build board representation
        vector<string> grid(n, string(n, '.'));
        for (int r = 0; r < n; r++) grid[r][board[r]] = 'Q';
        allBoards.push_back(grid);
        return;
    }
    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col, n)) {
            board[row] = col;        // PLACE queen
            solveNQueens(row + 1, n, board);
            board[row] = -1;         // REMOVE queen (backtrack)
        }
    }
}

// ---- SOLUTION 2: Optimized with bitset flags ----
int solveNQueensFast(int n) {
    vector<bool> cols(n, false);
    vector<bool> diag1(2*n-1, false); // r - c + (n-1) for safety
    vector<bool> diag2(2*n-1, false); // r + c
    int count = 0;

    function<void(int)> dfs = [&](int row) {
        if (row == n) { count++; return; }
        for (int col = 0; col < n; col++) {
            int d1 = row - col + (n-1), d2 = row + col;
            if (cols[col] || diag1[d1] || diag2[d2]) continue;
            cols[col] = diag1[d1] = diag2[d2] = true;
            dfs(row + 1);
            cols[col] = diag1[d1] = diag2[d2] = false; // backtrack
        }
    };
    dfs(0);
    return count;
}

// ---- SOLUTION 3: Bitmask-based (fastest) ----
int solveNQueensBitmask(int n) {
    int full = (1 << n) - 1; // all n columns filled
    int count = 0;

    function<void(int,int,int)> dfs = [&](int cols, int d1, int d2) {
        if (cols == full) { count++; return; }
        int available = full & ~(cols | d1 | d2); // free columns this row
        while (available) {
            int bit = available & (-available); // pick lowest set bit
            available &= available - 1;
            dfs(cols|bit, (d1|bit)<<1, (d2|bit)>>1);
        }
    };
    dfs(0, 0, 0);
    return count;
}

void printBoard(vector<string>& board) {
    for (auto& row : board) cout << "  " << row << "\n";
    cout << "\n";
}

int main() {
    cout << "=== N-QUEENS SOLUTIONS COUNT ===\n";
    for (int n = 1; n <= 10; n++) {
        int fast = solveNQueensFast(n);
        int bitmask = solveNQueensBitmask(n);
        cout << "  N=" << n << ": " << fast << " solutions  (bitmask: " << bitmask << ")\n";
    }

    cout << "\n=== ALL BOARDS FOR N=4 ===\n";
    solutionCount = 0;
    allBoards.clear();
    vector<int> board(4, -1);
    solveNQueens(0, 4, board);
    cout << "Found " << solutionCount << " solutions:\n\n";
    for (auto& b : allBoards) printBoard(b);

    cout << "=== ONE SOLUTION FOR N=8 ===\n";
    allBoards.clear();
    board.assign(8, -1);
    solveNQueens(0, 8, board);
    if (!allBoards.empty()) printBoard(allBoards[0]);
    cout << "Total N=8 solutions: " << allBoards.size() << "\n";

    return 0;
}
