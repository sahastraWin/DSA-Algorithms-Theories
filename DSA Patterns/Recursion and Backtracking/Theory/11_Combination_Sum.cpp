/*
 * Combination Sum - Reuse Elements
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(vector<int>& candidates, int target, int start,
               vector<int>& current, vector<vector<int>>& result) {
    if (target == 0) {
        result.push_back(current);   // found valid combination
        return;
    }

    for (int i = start; i < (int)candidates.size(); i++) {
        if (candidates[i] > target) break;   // PRUNE (sorted array)

        current.push_back(candidates[i]);    // MAKE
        backtrack(candidates, target - candidates[i],
                  i, current, result);       // RECURSE (i not i+1 — can reuse!)
        current.pop_back();                  // UNDO
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    sort(candidates.begin(), candidates.end());
    vector<vector<int>> result;
    vector<int> current;
    backtrack(candidates, target, 0, current, result);
    return result;
}
// candidates=[2,3,6,7], target=7 → [[2,2,3],[7]]

int main() {
    vector<int> c = {2, 3, 6, 7};
    assert((combinationSum(c, 7) == vector<vector<int>>{{2, 2, 3}, {7}}));
    cout << "Combination Sum: all checks passed\n";
    return 0;
}
