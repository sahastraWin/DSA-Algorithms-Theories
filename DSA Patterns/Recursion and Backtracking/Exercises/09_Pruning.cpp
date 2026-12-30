/*
=============================================================================
    RECURSION PATTERN 9: PRUNING
    Category: Advanced CP
    Type: Optimization
=============================================================================
INTUITION:
  Pruning eliminates branches of the search tree that CANNOT possibly lead
  to a valid or optimal solution. Instead of exploring the full O(k^n) space,
  we cut branches early when we detect infeasibility.

  KEY INSIGHT: The sooner we prune, the more time we save.

  TYPES OF PRUNING:
  1. FEASIBILITY PRUNING: Stop if constraints are already violated.
     Example: Sum exceeds target → no need to add more elements.

  2. OPTIMALITY PRUNING: Stop if current partial solution is already
     worse than the best found so far.
     Example: Current cost > best known cost → prune.

  3. BOUND PRUNING: Compute an UPPER BOUND on what's achievable from here.
     If upper_bound <= best → prune.
     Example: Branch and Bound, A* heuristic.

  4. SYMMETRY PRUNING: Avoid exploring symmetric/equivalent states.
     Example: In N-Queens, explore only first half of columns in row 0.

  WITHOUT PRUNING: try ALL combinations → O(k^n)
  WITH PRUNING:    skip dead branches → often much faster in practice

  The code below demonstrates pruning in several classic problems.
*/

#include <bits/stdc++.h>
using namespace std;

// ========================================
// 1. COMBINATION SUM with pruning
//    Find all subsets that sum to target (unlimited repetition)
// ========================================
int callsWithPruning = 0, callsWithout = 0;

void combSumPruned(vector<int>& candidates, int start, int remaining,
                   vector<int>& current, vector<vector<int>>& result) {
    callsWithPruning++;
    if (remaining == 0) { result.push_back(current); return; }
    for (int i = start; i < (int)candidates.size(); i++) {
        if (candidates[i] > remaining) break; // PRUNE: sorted, so all further are larger
        current.push_back(candidates[i]);
        combSumPruned(candidates, i, remaining - candidates[i], current, result);
        current.pop_back();
    }
}

void combSumNoPrune(vector<int>& candidates, int start, int remaining,
                    vector<int>& current, vector<vector<int>>& result) {
    callsWithout++;
    if (remaining < 0) return; // detect too late
    if (remaining == 0) { result.push_back(current); return; }
    for (int i = start; i < (int)candidates.size(); i++) {
        current.push_back(candidates[i]);
        combSumNoPrune(candidates, i, remaining - candidates[i], current, result);
        current.pop_back();
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    sort(candidates.begin(), candidates.end());
    vector<vector<int>> result;
    vector<int> current;
    callsWithPruning = 0;
    combSumPruned(candidates, 0, target, current, result);
    return result;
}

// ========================================
// 2. SUBSET SUM — prune when sum exceeds target
// ========================================
int subsetSumCount = 0;

bool subsetSumPruned(vector<int>& nums, int idx, int remaining) {
    subsetSumCount++;
    if (remaining == 0) return true;
    if (idx >= (int)nums.size() || remaining < 0) return false;
    // Pruning: if remaining is negative, stop (nums are sorted ascending)
    if (nums[idx] > remaining) return false; // PRUNE (sorted array)
    return subsetSumPruned(nums, idx+1, remaining - nums[idx]) ||
           subsetSumPruned(nums, idx+1, remaining);
}

// ========================================
// 3. N-QUEENS with symmetry pruning
//    Only try first n/2 columns in row 0 (first queen)
// ========================================
int queensSolutions = 0;
void nQueensPruned(int row, int n, vector<bool>& cols,
                   vector<bool>& d1, vector<bool>& d2, bool symmetric) {
    if (row == n) { queensSolutions++; return; }
    int maxCol = (row == 0 && symmetric) ? n/2 : n; // symmetry prune first row
    for (int col = 0; col < maxCol; col++) {
        int dd1 = row - col + n, dd2 = row + col;
        if (cols[col] || d1[dd1] || d2[dd2]) continue; // feasibility prune
        cols[col] = d1[dd1] = d2[dd2] = true;
        nQueensPruned(row+1, n, cols, d1, d2, symmetric);
        cols[col] = d1[dd1] = d2[dd2] = false;
    }
}

// ========================================
// 4. 0/1 KNAPSACK with bounding prune
//    Upper bound = current value + greedy fill remaining capacity
// ========================================
int bestVal = 0;

double greedyBound(vector<pair<int,int>>& items, int idx, int capacity, int currentVal) {
    double bound = currentVal;
    for (int i = idx; i < (int)items.size() && capacity > 0; i++) {
        auto [w, v] = items[i];
        if (w <= capacity) { bound += v; capacity -= w; }
        else { bound += (double)v * capacity / w; break; }
    }
    return bound;
}

void knapsackBranch(vector<pair<int,int>>& items, int idx, int capacity,
                    int currentVal, int n) {
    if (idx == n || capacity == 0) { bestVal = max(bestVal, currentVal); return; }
    // BOUND PRUNING: if max possible is not better than best, prune
    if (greedyBound(items, idx, capacity, currentVal) <= bestVal) return;
    auto [w, v] = items[idx];
    if (w <= capacity)
        knapsackBranch(items, idx+1, capacity-w, currentVal+v, n); // include
    knapsackBranch(items, idx+1, capacity, currentVal, n);          // exclude
}

int main() {
    cout << "=== COMBINATION SUM with Pruning ===\n";
    vector<int> candidates = {2, 3, 6, 7};
    callsWithPruning = 0; callsWithout = 0;
    auto res = combinationSum(candidates, 7);
    cout << "Target=7, Candidates=[2,3,6,7]\n";
    cout << "Solutions:\n";
    for (auto& v : res) {
        cout << "  ["; for(int i=0;i<(int)v.size();i++) cout<<(i?",":"")<<v[i]; cout << "]\n";
    }
    cout << "Calls WITH pruning: " << callsWithPruning << "\n";

    // Without pruning
    vector<vector<int>> res2; vector<int> cur;
    callsWithout = 0;
    combSumNoPrune(candidates, 0, 7, cur, res2);
    cout << "Calls WITHOUT pruning: " << callsWithout << "\n";

    cout << "\n=== SUBSET SUM with Pruning ===\n";
    vector<int> nums = {1, 2, 3, 4, 5, 6};
    sort(nums.begin(), nums.end());
    subsetSumCount = 0;
    bool found = subsetSumPruned(nums, 0, 11);
    cout << "Sum=11 in [1..6]: " << boolalpha << found
         << " (calls: " << subsetSumCount << ")\n";

    cout << "\n=== N-QUEENS WITH SYMMETRY PRUNING ===\n";
    for (int n = 4; n <= 10; n++) {
        queensSolutions = 0;
        vector<bool> cols(n,false), d1(2*n,false), d2(2*n,false);
        nQueensPruned(0, n, cols, d1, d2, true);
        int full = queensSolutions * 2 - (n%2 ? queensSolutions%2 : 0);
        // Approximate; exact accounting depends on even/odd
        cout << "  N=" << n << ": explored " << queensSolutions
             << " half-solutions (with symmetry prune)\n";
    }

    cout << "\n=== KNAPSACK BRANCH AND BOUND ===\n";
    // items: (weight, value), sorted by value/weight ratio
    vector<pair<int,int>> items = {{2,6},{2,10},{3,12},{5,13},{7,15}};
    sort(items.begin(), items.end(), [](auto& a, auto& b){
        return (double)a.second/a.first > (double)b.second/b.first;
    });
    bestVal = 0;
    knapsackBranch(items, 0, 10, 0, items.size());
    cout << "Max value (W=10): " << bestVal << "\n";

    return 0;
}
