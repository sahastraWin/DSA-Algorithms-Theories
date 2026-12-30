/*
=============================================================================
    RECURSION PATTERN 8: SUBSETS / PERMUTATIONS
    Category: Classic Backtracking
    Type: Combinatorial
=============================================================================
INTUITION:
  Generate all combinatorial structures recursively.

  SUBSETS (Power Set):
    At each element, make a binary choice: INCLUDE or EXCLUDE.
    2^n subsets total.
    Recursive tree: at depth i, branch left (include nums[i]) or right (skip).

  PERMUTATIONS:
    At each position, choose one of the remaining unused elements.
    n! permutations total.
    Use a "used" boolean array or swap-based approach.

  COMBINATIONS (k-subsets):
    Choose exactly k elements from n. C(n,k) results.
    Only go forward (no revisiting earlier elements) to avoid duplicates.

  HANDLING DUPLICATES:
    Sort first, then skip duplicate elements at the same recursion level.
    "If nums[i] == nums[i-1] and nums[i-1] not used this level, skip."

  TC (Subsets): O(2^n * n)   SC: O(n) recursion + O(2^n * n) output
  TC (Permutations): O(n! * n)  SC: O(n) recursion + O(n! * n) output
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// 1. SUBSETS (no duplicates)
// ============================================================
void subsetsHelper(vector<int>& nums, int start, vector<int>& current,
                   vector<vector<int>>& result) {
    result.push_back(current); // every prefix is a valid subset
    for (int i = start; i < (int)nums.size(); i++) {
        current.push_back(nums[i]);         // include
        subsetsHelper(nums, i+1, current, result);
        current.pop_back();                 // exclude (backtrack)
    }
}
vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> current;
    subsetsHelper(nums, 0, current, result);
    return result;
}

// ============================================================
// 2. SUBSETS WITH DUPLICATES
// ============================================================
void subsetsWithDupHelper(vector<int>& nums, int start, vector<int>& cur,
                          vector<vector<int>>& result) {
    result.push_back(cur);
    for (int i = start; i < (int)nums.size(); i++) {
        if (i > start && nums[i] == nums[i-1]) continue; // skip duplicate
        cur.push_back(nums[i]);
        subsetsWithDupHelper(nums, i+1, cur, result);
        cur.pop_back();
    }
}
vector<vector<int>> subsetsWithDup(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<int> cur;
    subsetsWithDupHelper(nums, 0, cur, result);
    return result;
}

// ============================================================
// 3. PERMUTATIONS (no duplicates)
// ============================================================
void permHelper(vector<int>& nums, vector<bool>& used, vector<int>& cur,
                vector<vector<int>>& result) {
    if ((int)cur.size() == (int)nums.size()) { result.push_back(cur); return; }
    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;
        used[i] = true;
        cur.push_back(nums[i]);
        permHelper(nums, used, cur, result);
        cur.pop_back();
        used[i] = false;
    }
}
vector<vector<int>> permutations(vector<int>& nums) {
    vector<vector<int>> result;
    vector<bool> used(nums.size(), false);
    vector<int> cur;
    permHelper(nums, used, cur, result);
    return result;
}

// ============================================================
// 4. PERMUTATIONS WITH DUPLICATES
// ============================================================
void permDupHelper(vector<int>& nums, vector<bool>& used, vector<int>& cur,
                   vector<vector<int>>& result) {
    if ((int)cur.size() == (int)nums.size()) { result.push_back(cur); return; }
    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;
        if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue; // skip dup
        used[i] = true;
        cur.push_back(nums[i]);
        permDupHelper(nums, used, cur, result);
        cur.pop_back();
        used[i] = false;
    }
}
vector<vector<int>> permutationsWithDup(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<bool> used(nums.size(), false);
    vector<int> cur;
    permDupHelper(nums, used, cur, result);
    return result;
}

// ============================================================
// 5. COMBINATIONS (choose k from n)
// ============================================================
void combHelper(vector<int>& nums, int start, int k, vector<int>& cur,
                vector<vector<int>>& result) {
    if ((int)cur.size() == k) { result.push_back(cur); return; }
    for (int i = start; i < (int)nums.size(); i++) {
        cur.push_back(nums[i]);
        combHelper(nums, i+1, k, cur, result);
        cur.pop_back();
    }
}
vector<vector<int>> combinations(vector<int>& nums, int k) {
    vector<vector<int>> result;
    vector<int> cur;
    combHelper(nums, 0, k, cur, result);
    return result;
}

void print(const string& label, vector<vector<int>>& res) {
    cout << label << " (" << res.size() << "):\n";
    for (auto& v : res) {
        cout << "  [";
        for (int i = 0; i < (int)v.size(); i++) cout << (i?",":"") << v[i];
        cout << "]\n";
    }
}

int main() {
    cout << "=== SUBSETS of [1,2,3] ===\n";
    vector<int> a = {1,2,3};
    auto sub = subsets(a);
    print("Subsets", sub);

    cout << "\n=== SUBSETS with duplicates [1,2,2] ===\n";
    vector<int> b = {1,2,2};
    auto subDup = subsetsWithDup(b);
    print("Subsets+Dup", subDup);

    cout << "\n=== PERMUTATIONS of [1,2,3] ===\n";
    auto perms = permutations(a);
    print("Permutations", perms);

    cout << "\n=== PERMUTATIONS with duplicates [1,1,2] ===\n";
    vector<int> c = {1,1,2};
    auto permsDup = permutationsWithDup(c);
    print("Perms+Dup", permsDup);

    cout << "\n=== COMBINATIONS C(4,2) ===\n";
    vector<int> d = {1,2,3,4};
    auto combs = combinations(d, 2);
    print("Combinations", combs);

    return 0;
}
