/*
 * Recursion vs Backtracking - The Complete Difference
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// PURE RECURSION — no explicit undo, computes one answer
int sum(vector<int>& arr, int n) {
    if (n == 0) return 0;
    return arr[n-1] + sum(arr, n-1);  // no choice to undo
}

// BACKTRACKING — explicit undo, explores all possibilities
void findSubsets(vector<int>& nums, int start,
                 vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);    // record current state

    for (int i = start; i < nums.size(); i++) {
        current.push_back(nums[i]);              // MAKE choice
        findSubsets(nums, i+1, current, result); // RECURSE
        current.pop_back();                      // UNDO choice ← backtracking
    }
}

int main() {
    vector<int> a = {1, 2, 3}, cur;
    vector<vector<int>> res;
    assert(sum(a, 3) == 6);
    findSubsets(a, 0, cur, res);
    assert(res.size() == 8);
    cout << "Recursion vs Backtracking: all checks passed\n";
    return 0;
}
