/*
=============================================================================
  DANCING LINKS (DLX) — Exact Cover / Sudoku Solver
=============================================================================
  INTUITION:
  Dancing Links (DLX) is Knuth's Algorithm X implemented efficiently using
  a CIRCULAR DOUBLY LINKED LIST in 4 directions (left, right, up, down).

  It solves the EXACT COVER problem:
    Given a matrix of 0s and 1s, select a set of rows such that every
    column has exactly ONE 1 among selected rows.

  Applications: Sudoku, N-Queens, Pentomino tiling.

  KEY TRICK — "Dancing":
    Removing a node from the list: O(1) by adjusting neighbors.
    Restoring it (backtracking): O(1) — the node still remembers its old
    neighbors (they were never overwritten).
    This makes backtracking extremely fast.

  Cover column c:
    - Remove c from the column header list (left/right).
    - For each row r in column c:
        - For each node in row r (except c):
            - Remove that node from its column (up/down).

  Uncover is the exact reverse.

  cover/uncover:  TC: O(1) per node
  Solve:          TC: O(exponential worst case, very fast in practice)
  SC:             O(R * C) where R = rows, C = columns
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct DLXNode {
    DLXNode* left;
    DLXNode* right;
    DLXNode* up;
    DLXNode* down;
    DLXNode* colHeader;
    int size;    // column header: count of 1s remaining
    int rowId;
    int colId;

    DLXNode() : left(this), right(this), up(this), down(this),
                colHeader(nullptr), size(0), rowId(-1), colId(-1) {}
};

struct DLX {
    DLXNode* root;
    vector<DLXNode*> colHeaders;
    vector<int> solution;
    bool solved;
    int calls; // count backtracking calls

    DLX(int numCols) : solved(false), calls(0) {
        root = new DLXNode();
        for (int i = 0; i < numCols; i++) {
            DLXNode* col = new DLXNode();
            col->colId = i;
            col->colHeader = col;
            col->left = root->left;
            col->right = root;
            root->left->right = col;
            root->left = col;
            colHeaders.push_back(col);
        }
    }

    void addRow(int rowId, vector<int>& cols) {
        DLXNode* first = nullptr;
        for (int c : cols) {
            DLXNode* col = colHeaders[c];
            DLXNode* node = new DLXNode();
            node->colHeader = col;
            node->rowId = rowId;
            node->colId = c;
            node->up = col->up;
            node->down = col;
            col->up->down = node;
            col->up = node;
            col->size++;
            if (!first) { first = node; }
            else {
                node->left = first->left;
                node->right = first;
                first->left->right = node;
                first->left = node;
            }
        }
    }

    void cover(DLXNode* col) {
        col->right->left = col->left;
        col->left->right = col->right;
        for (DLXNode* row = col->down; row != col; row = row->down)
            for (DLXNode* node = row->right; node != row; node = node->right) {
                node->down->up = node->up;
                node->up->down = node->down;
                node->colHeader->size--;
            }
    }

    void uncover(DLXNode* col) {
        for (DLXNode* row = col->up; row != col; row = row->up)
            for (DLXNode* node = row->left; node != row; node = node->left) {
                node->colHeader->size++;
                node->down->up = node;
                node->up->down = node;
            }
        col->right->left = col;
        col->left->right = col;
    }

    // MRV heuristic: choose column with minimum size
    DLXNode* chooseCol() {
        DLXNode* best = nullptr;
        for (DLXNode* col = root->right; col != root; col = col->right)
            if (!best || col->size < best->size) best = col;
        return best;
    }

    void solve() {
        calls++;
        if (root->right == root) { solved = true; return; }
        DLXNode* col = chooseCol();
        if (col->size == 0) return; // dead end
        cover(col);
        for (DLXNode* row = col->down; row != col && !solved; row = row->down) {
            solution.push_back(row->rowId);
            for (DLXNode* node = row->right; node != row; node = node->right)
                cover(node->colHeader);
            solve();
            if (!solved) {
                solution.pop_back();
                for (DLXNode* node = row->left; node != row; node = node->left)
                    uncover(node->colHeader);
            }
        }
        uncover(col);
    }
};

int main() {
    cout << "===== Exact Cover — Example 1 =====\n";
    /*
      Matrix (7 columns: 0-6):
        Row 0: {0,3,6}
        Row 1: {0,3}
        Row 2: {3,4,6}
        Row 3: {2,4,5}
        Row 4: {1,2,5,6}
        Row 5: {1,6}
      Exact Cover solution: rows 1,3,5 → cover columns {0,3}, {2,4,5}, {1,6}
    */
    DLX dlx(7);
    vector<int> r0={0,3,6}, r1={0,3}, r2={3,4,6}, r3={2,4,5}, r4={1,2,5,6}, r5={1,6};
    dlx.addRow(0, r0); dlx.addRow(1, r1); dlx.addRow(2, r2);
    dlx.addRow(3, r3); dlx.addRow(4, r4); dlx.addRow(5, r5);
    dlx.solve();
    if (dlx.solved) {
        cout << "Solution rows: ";
        sort(dlx.solution.begin(), dlx.solution.end());
        for (int r : dlx.solution) cout << r << " ";
        cout << "\n"; // 1 3 5
    } else cout << "No solution\n";
    cout << "Backtracking calls: " << dlx.calls << "\n";

    cout << "\n===== Exact Cover — No Solution =====\n";
    DLX dlx2(3);
    vector<int> ra={0,1}, rb={1,2}; // no row covers column 0 alone or all 3
    dlx2.addRow(0, ra); dlx2.addRow(1, rb);
    dlx2.solve();
    cout << (dlx2.solved ? "Solution found" : "No solution") << "\n"; // No solution

    cout << "\n===== N-Queens via Exact Cover (N=4) =====\n";
    /*
      4-Queens: encode as exact cover.
      Rows = 16 (each queen placement in row r, col c).
      Columns = 4 rows + 4 cols + 7 diags + 7 anti-diags = 22 constraints.
      For simplicity, just encode row + col constraints (14 columns).
    */
    int N = 4;
    DLX dlxQ(N + N); // N row-constraints + N col-constraints
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++) {
            vector<int> cols = {r, N + c}; // row r occupied, col c occupied
            dlxQ.addRow(r * N + c, cols);
        }
    dlxQ.solve();
    if (dlxQ.solved) {
        cout << "One valid (row,col) assignment (row+col constraints only):\n";
        for (int id : dlxQ.solution) {
            int r = id / N, c = id % N;
            cout << "  Queen at row " << r << ", col " << c << "\n";
        }
    }

    return 0;
}
