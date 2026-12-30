/*
 * Pruning - The Art of Making Backtracking Fast
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(vector<int>& nums, int start,
               vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);

    for (int i = start; i < (int)nums.size(); i++) {
        // DUPLICATE PRUNING: skip same value at same level
        if (i > start && nums[i] == nums[i - 1]) continue;

        current.push_back(nums[i]);
        backtrack(nums, i + 1, current, result);
        current.pop_back();
    }
}

vector<vector<int>> subsetsWithDup(vector<int>& nums) {
    sort(nums.begin(), nums.end());  // MUST sort first
    vector<vector<int>> result;
    vector<int> current;
    backtrack(nums, 0, current, result);
    return result;
}
// nums=[1,2,2] → [[],[1],[1,2],[1,2,2],[2],[2,2]]

void backtrack(vector<int>& nums, vector<bool>& used,
               vector<int>& current, vector<vector<int>>& result) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;

        // DUPLICATE PRUNING:
        // If nums[i] == nums[i-1] and nums[i-1] NOT used,
        // then nums[i] would create a duplicate permutation
        if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;

        used[i] = true;
        current.push_back(nums[i]);
        backtrack(nums, used, current, result);
        current.pop_back();
        used[i] = false;
    }
}

vector<vector<int>> permuteUnique(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<bool> used(nums.size(), false);
    vector<int> current;
    backtrack(nums, used, current, result);
    return result;
}
// nums=[1,1,2] → [[1,1,2],[1,2,1],[2,1,1]]

int main() {
    vector<int> a = {1, 2, 2}, b = {1, 1, 2};
    assert(subsetsWithDup(a).size() == 6);
    assert(permuteUnique(b).size() == 3);
    cout << "Pruning: all checks passed\n";
    return 0;
}
