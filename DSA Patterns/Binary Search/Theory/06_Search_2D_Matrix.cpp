/*
 * Binary Search on 2D Matrix
 * Theory code from the "BS" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool searchMatrix(vector<vector<int>>& mat, int target) {
    int rows = mat.size(), cols = mat[0].size();
    int lo = 0, hi = rows * cols - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int val = mat[mid / cols][mid % cols];  // 2D index from 1D mid

        if (val == target)  return true;
        if (val < target)   lo = mid + 1;
        else                hi = mid - 1;
    }

    return false;
}

int main() {
    vector<vector<int>> m = {{1, 3, 5}, {7, 9, 11}, {13, 15, 17}};
    assert(searchMatrix(m, 9));
    assert(!searchMatrix(m, 8));
    cout << "Binary Search on 2D Matrix: all checks passed\n";
    return 0;
}
