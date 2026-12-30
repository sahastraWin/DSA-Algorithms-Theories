/*
 * Word Search in Grid
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<vector<char>>& board, string& word, int idx,
         int r, int c) {
    if (idx == (int)word.size()) return true;    // all characters matched

    int rows = board.size(), cols = board[0].size();
    if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
    if (board[r][c] != word[idx]) return false;
    if (board[r][c] == '#') return false;        // visited

    board[r][c] = '#';                           // MAKE: mark visited

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};
    bool found = false;

    for (int d = 0; d < 4; d++)
        if (dfs(board, word, idx + 1, r + dr[d], c + dc[d])) {
            found = true;
            break;
        }

    board[r][c] = word[idx];                     // UNDO: restore cell

    return found;
}

bool exist(vector<vector<char>>& board, string word) {
    int rows = board.size(), cols = board[0].size();

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (dfs(board, word, 0, r, c)) return true;

    return false;
}

int main() {
    vector<vector<char>> b = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
    assert(exist(b, "ABCCED") && exist(b, "SEE") && !exist(b, "ABCB"));
    cout << "Word Search in Grid: all checks passed\n";
    return 0;
}
