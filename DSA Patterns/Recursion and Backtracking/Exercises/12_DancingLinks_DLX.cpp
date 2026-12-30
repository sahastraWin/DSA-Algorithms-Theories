/*
=============================================================================
    RECURSION PATTERN 12: DANCING LINKS (DLX)
    Category: Advanced CP
    Type: Advanced CP
=============================================================================
INTUITION:
  Dancing Links (DLX) is Donald Knuth's efficient implementation of
  Algorithm X for solving EXACT COVER problems.

  EXACT COVER PROBLEM:
    Given a universe U of elements and a collection of sets S,
    find a subcollection of S that covers every element in U EXACTLY once.

  APPLICATIONS: Sudoku, N-Queens, Pentomino tiling, any constraint puzzle.

  ALGORITHM X (backtracking):
    1. If matrix is empty: solution found! Return.
    2. Choose a column c (constraint to satisfy).
    3. For each row r that has a 1 in column c:
         a. Include row r in partial solution.
         b. COVER all columns that row r satisfies.
         c. Recursively solve the reduced matrix.
         d. If recursion fails: UNCOVER (backtrack).
    4. If no row covers c: return false (infeasible).

  DANCING LINKS trick:
    Use a DOUBLY LINKED LIST for rows and columns.
    "Cover" = remove from the list (but keep pointers for O(1) "uncover").
    This is why it's called Dancing Links — links dance in/out as we cover/uncover.

  COVER COLUMN c:
    Remove c from the column header list.
    For each row r in c: remove all of r's other cells from their column lists.

  UNCOVER COLUMN c (exact reverse of cover):
    For each row r in c (in reverse): re-insert r's other cells.
    Re-insert c into column header list.

  TC: O(n! / pruning) — much faster in practice with MRV (fewest 1s) heuristic.
  SC: O(rows * cols)
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// DANCING LINKS IMPLEMENTATION
// ============================================================
struct Node {
    int row, col, size;
    Node *up, *down, *left, *right, *colHead;
    Node() : row(-1), col(-1), size(0),
             up(this), down(this), left(this), right(this), colHead(nullptr) {}
};

class DLX {
public:
    Node* head; // master header
    vector<Node*> colHeaders;
    vector<Node*> nodes;
    vector<int> solution;
    vector<vector<int>> allSolutions;
    int numCols;

    DLX(int cols) : numCols(cols) {
        head = new Node();
        colHeaders.resize(cols);
        for (int c = 0; c < cols; c++) {
            colHeaders[c] = new Node();
            colHeaders[c]->col = c;
            colHeaders[c]->colHead = colHeaders[c];
            // Insert into header row
            colHeaders[c]->left = head->left;
            colHeaders[c]->right = head;
            head->left->right = colHeaders[c];
            head->left = colHeaders[c];
        }
    }

    void addRow(int row, vector<int>& cols) {
        Node* first = nullptr;
        for (int c : cols) {
            Node* n = new Node();
            n->row = row; n->col = c; n->colHead = colHeaders[c];
            // Insert into column (above column header)
            n->up = colHeaders[c]->up;
            n->down = colHeaders[c];
            colHeaders[c]->up->down = n;
            colHeaders[c]->up = n;
            colHeaders[c]->size++;
            // Insert into row
            if (!first) { first = n; n->left = n; n->right = n; }
            else {
                n->left = first->left; n->right = first;
                first->left->right = n; first->left = n;
            }
            nodes.push_back(n);
        }
    }

    void cover(Node* col) {
        col->right->left = col->left;
        col->left->right = col->right;
        for (Node* r = col->down; r != col; r = r->down)
            for (Node* n = r->right; n != r; n = n->right) {
                n->up->down = n->down;
                n->down->up = n->up;
                n->colHead->size--;
            }
    }

    void uncover(Node* col) {
        for (Node* r = col->up; r != col; r = r->up)
            for (Node* n = r->left; n != r; n = n->left) {
                n->colHead->size++;
                n->up->down = n;
                n->down->up = n;
            }
        col->right->left = col;
        col->left->right = col;
    }

    // Choose column with fewest 1s (MRV heuristic)
    Node* chooseColumn() {
        Node* best = nullptr;
        for (Node* c = head->right; c != head; c = c->right)
            if (!best || c->size < best->size) best = c;
        return best;
    }

    bool solve(int depth = 0) {
        if (head->right == head) { // all columns covered
            allSolutions.push_back(solution);
            return true; // change to false to find ALL solutions
        }
        Node* col = chooseColumn();
        if (col->size == 0) return false; // no row covers this column

        cover(col);
        for (Node* r = col->down; r != col; r = r->down) {
            solution.push_back(r->row);
            for (Node* n = r->right; n != r; n = n->right) cover(n->colHead);

            if (solve(depth + 1)) { /* return true to stop at first solution */ }

            for (Node* n = r->left; n != r; n = n->left) uncover(n->colHead);
            solution.pop_back();
        }
        uncover(col);
        return false;
    }
};

// ============================================================
// DEMO: Exact Cover for a simple universe {0,1,2,3,4,5,6}
// Sets: 0:{0,3,6}, 1:{0,3}, 2:{3,4,6}, 3:{2,4,5}, 4:{1,2,5,6}, 5:{1,6}
// ============================================================
void demoExactCover() {
    // 7 columns (elements 0..6), 6 rows (sets)
    DLX dlx(7);
    vector<vector<int>> rows = {
        {0, 3, 6},   // set 0
        {0, 3},      // set 1
        {3, 4, 6},   // set 2
        {2, 4, 5},   // set 3
        {1, 2, 5, 6},// set 4
        {1, 6}       // set 5
    };
    for (int i = 0; i < (int)rows.size(); i++) dlx.addRow(i, rows[i]);

    dlx.solve();

    cout << "Exact Cover Solutions (row indices):\n";
    for (auto& sol : dlx.allSolutions) {
        cout << "  Rows: ";
        for (int r : sol) cout << r << " ";
        cout << "= Sets: ";
        for (int r : sol) {
            cout << "{";
            for (int i=0; i<(int)rows[r].size(); i++)
                cout << (i?",":"") << rows[r][i];
            cout << "} ";
        }
        cout << "\n";
    }
}

// ============================================================
// DEMO: 4-Queens as Exact Cover (simplified)
// ============================================================
void demoNQueens(int N) {
    // Columns: N rows + N cols + 2N-1 diagonals + 2N-1 anti-diagonals
    // (simplified: just use row+col constraints)
    int cols = N + N; // N row constraints + N col constraints
    DLX dlx(cols);

    int rowIdx = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            vector<int> cover = {r, N + c}; // cover row r, col c
            dlx.addRow(rowIdx++, cover);
        }
    }
    dlx.solve();
    cout << "N=" << N << " Queens (row+col only): " << dlx.allSolutions.size() << " solutions\n";
}

int main() {
    cout << "=== DANCING LINKS (DLX) — Algorithm X ===\n\n";
    demoExactCover();

    cout << "\n=== N-QUEENS (simplified exact cover) ===\n";
    for (int n = 1; n <= 5; n++) demoNQueens(n);

    return 0;
}
