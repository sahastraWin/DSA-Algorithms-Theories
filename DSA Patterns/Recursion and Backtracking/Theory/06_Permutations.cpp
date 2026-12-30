/*
 * Permutations - Swapping Backtracking
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(vector<int>& nums, int start, vector<vector<int>>& result) {
    if (start == (int)nums.size()) {
        result.push_back(nums);              // full permutation found
        return;
    }

    for (int i = start; i < (int)nums.size(); i++) {
        swap(nums[start], nums[i]);          // MAKE: place nums[i] at position start
        backtrack(nums, start + 1, result);  // RECURSE: fix next position
        swap(nums[start], nums[i]);          // UNDO: restore original order
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<vector<int>> result;
    backtrack(nums, 0, result);
    return result;
}
// nums = [1,2,3] → [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,2,1],[3,1,2]]
// Total: n! permutations

void backtrack(vector<int>& nums, vector<bool>& used,
               vector<int>& current, vector<vector<int>>& result) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;              // skip already used

        used[i] = true;                     // MAKE
        current.push_back(nums[i]);
        backtrack(nums, used, current, result);  // RECURSE
        current.pop_back();                 // UNDO
        used[i] = false;
    }
}

int main() {
    vector<int> a = {1, 2, 3}, cur;
    assert(permute(a).size() == 6);
    vector<bool> used(3, false);
    vector<vector<int>> res;
    backtrack(a, used, cur, res);
    assert(res.size() == 6 && is_sorted(res.begin(), res.end()));
    cout << "Permutations: all checks passed\n";
    return 0;
}
