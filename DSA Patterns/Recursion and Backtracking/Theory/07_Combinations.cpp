/*
 * Combinations - Constrained Selection
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(int start, int n, int k,
               vector<int>& current, vector<vector<int>>& result) {
    if ((int)current.size() == k) {
        result.push_back(current);          // valid combination found
        return;
    }

    // PRUNING: remaining elements not enough to fill k spots
    int remaining = k - (int)current.size();
    if (n - start + 1 < remaining) return; // ← KEY PRUNING

    for (int i = start; i <= n; i++) {
        current.push_back(i);              // MAKE
        backtrack(i + 1, n, k, current, result);  // RECURSE
        current.pop_back();                // UNDO
    }
}

vector<vector<int>> combine(int n, int k) {
    vector<vector<int>> result;
    vector<int> current;
    backtrack(1, n, k, current, result);
    return result;
}
// n=4, k=2 → [[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]

int main() {
    assert(combine(5, 3).size() == 10);
    cout << "Combinations: all checks passed\n";
    return 0;
}
