/*
 * Subsets - The Foundational Backtracking Problem
 * Theory code from the "Recursion & Backtracking" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void backtrack(vector<int>& nums, int start,
               vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);   // every state is a valid subset (including empty)

    for (int i = start; i < (int)nums.size(); i++) {
        current.push_back(nums[i]);              // MAKE choice: include nums[i]
        backtrack(nums, i + 1, current, result); // RECURSE
        current.pop_back();                      // UNDO choice
    }
}

vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> current;
    backtrack(nums, 0, current, result);
    return result;
}
// nums = [1,2,3] → [[], [1], [1,2], [1,2,3], [1,3], [2], [2,3], [3]]
// Total: 2^n subsets

int main() {
    vector<int> a = {1, 2, 3};
    assert(subsets(a).size() == 8);
    cout << "Subsets: all checks passed\n";
    return 0;
}
