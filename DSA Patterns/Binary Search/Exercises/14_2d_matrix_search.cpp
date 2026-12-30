/*
=============================================================================
  2D MATRIX SEARCH
=============================================================================
  INTUITION (Two variants):

  Variant A: Fully sorted matrix (row-major order)
    Each row is sorted, AND the first element of each row > last element of previous.
    → Treat the entire matrix as a 1D sorted array.
    → Map 1D index mid to 2D: row = mid / cols, col = mid % cols.
    → Standard binary search: O(log(n*m)).

  Variant B: Row-sorted and column-sorted (staircase search)
    Each row is sorted left to right, each column top to bottom.
    → Start at TOP-RIGHT corner (row=0, col=m-1).
    → If arr[row][col] == target → found.
    → If arr[row][col]  > target → col-- (too big, go left).
    → If arr[row][col]  < target → row++ (too small, go down).
    → At each step we eliminate an entire row or column.
    → O(n + m).

  Think for A: flatten to 1D and do standard BS.
  Think for B: staircase — you're always moving closer to the target
  by eliminating one row or column at a time.

  Variant A: TC: O(log(n*m)), SC: O(1)
  Variant B: TC: O(n + m),    SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Variant A: row-major fully sorted matrix
bool searchMatrixA(vector<vector<int>>& mat, int target) {
    int n = mat.size(), m = mat[0].size();
    int lo = 0, hi = n * m - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int val = mat[mid / m][mid % m]; // map 1D index back to 2D
        if (val == target) return true;
        else if (val < target) lo = mid + 1;
        else                   hi = mid - 1;
    }
    return false;
}

// Variant B: row-sorted and column-sorted (staircase search)
bool searchMatrixB(vector<vector<int>>& mat, int target) {
    int n = mat.size(), m = mat[0].size();
    int row = 0, col = m - 1; // start top-right corner
    while (row < n && col >= 0) {
        if (mat[row][col] == target) return true;
        else if (mat[row][col] > target) col--; // too big: eliminate this column
        else                             row++; // too small: eliminate this row
    }
    return false;
}

void printMatrix(vector<vector<int>>& mat) {
    for (auto& row : mat) {
        for (int x : row) cout << setw(4) << x;
        cout << "\n";
    }
}

int main() {
    cout << "===== Variant A: Row-major Sorted Matrix =====\n";
    vector<vector<int>> matA = {
        { 1,  3,  5,  7},
        {10, 11, 16, 20},
        {23, 30, 34, 60}
    };
    printMatrix(matA);
    cout << "\n";

    for (int t : {1, 3, 16, 34, 60, 13, 99}) {
        cout << "Search " << setw(3) << t << ": "
             << (searchMatrixA(matA, t) ? "Found" : "Not found") << "\n";
    }

    cout << "\n===== Variant B: Row + Column Sorted Matrix =====\n";
    vector<vector<int>> matB = {
        { 1,  4,  7, 11},
        { 2,  5,  8, 12},
        { 3,  6,  9, 16},
        {10, 13, 14, 17}
    };
    printMatrix(matB);
    cout << "\n";

    for (int t : {5, 14, 17, 1, 20}) {
        cout << "Search " << setw(3) << t << ": "
             << (searchMatrixB(matB, t) ? "Found" : "Not found") << "\n";
    }

    return 0;
}
