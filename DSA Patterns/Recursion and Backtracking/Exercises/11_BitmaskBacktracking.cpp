/*
=============================================================================
    RECURSION PATTERN 11: BITMASK BACKTRACKING
    Category: Advanced CP
    Type: Optimization
=============================================================================
INTUITION:
  Use BITWISE OPERATIONS to compactly represent and manipulate state,
  replacing boolean arrays with a single integer bitmask.

  WHY BITMASK?
    - A 32-bit integer stores 32 boolean flags → O(1) set/check/clear.
    - Bitwise AND/OR/XOR are faster than array access.
    - Enables efficient subset enumeration and state comparison.
    - Natural for problems involving "used elements" (permutations, assignments).

  KEY OPERATIONS:
    Check bit i:    mask & (1 << i)
    Set bit i:      mask | (1 << i)
    Clear bit i:    mask & ~(1 << i)
    Toggle bit i:   mask ^ (1 << i)
    All n bits set: (1 << n) - 1
    Lowest set bit: mask & (-mask)
    Enumerate subsets of mask: for (int sub=mask; sub>0; sub=(sub-1)&mask)

  CLASSIC PROBLEMS:
    1. Permutations: mask tracks used indices.
    2. Assignment Problem: assign n people to n tasks.
    3. Hamiltonian Path: visited set as bitmask.
    4. Set cover / Exact Cover.

  TC: O(n! / pruning) for permutations   SC: O(n) stack + O(1) per state
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

// ========================================
// 1. PERMUTATIONS using bitmask
// ========================================
void permBitmask(vector<int>& nums, int mask, vector<int>& current,
                 vector<vector<int>>& result) {
    int n = nums.size();
    if (mask == (1<<n)-1) { result.push_back(current); return; }
    for (int i = 0; i < n; i++) {
        if (mask & (1<<i)) continue;  // already used
        current.push_back(nums[i]);
        permBitmask(nums, mask|(1<<i), current, result);
        current.pop_back();            // backtrack
    }
}

// ========================================
// 2. ASSIGNMENT PROBLEM (min cost to assign n people to n tasks)
// ========================================
int assignMinCost;

void assignBitmask(vector<vector<int>>& cost, int person, int taskMask, int n, int currentCost) {
    if (person == n) { assignMinCost = min(assignMinCost, currentCost); return; }
    // PRUNING: if already worse than best, skip
    if (currentCost >= assignMinCost) return;
    for (int task = 0; task < n; task++) {
        if (taskMask & (1<<task)) continue; // task already assigned
        assignBitmask(cost, person+1, taskMask|(1<<task), n,
                      currentCost + cost[person][task]);
    }
}

// ========================================
// 3. HAMILTONIAN PATH (visit all nodes, bitmask DP-style backtracking)
// ========================================
bool hamiltonianPath(vector<vector<int>>& adj, int curr, int mask, int n,
                     vector<int>& path) {
    if (mask == (1<<n)-1) { // all nodes visited
        path.push_back(curr);
        return true;
    }
    for (int next = 0; next < n; next++) {
        if ((mask & (1<<next)) || !adj[curr][next]) continue;
        path.push_back(curr);
        if (hamiltonianPath(adj, next, mask|(1<<next), n, path)) return true;
        path.pop_back(); // backtrack
    }
    return false;
}

// ========================================
// 4. ENUMERATE ALL SUBSETS OF A MASK
// ========================================
void enumerateSubsets(int mask) {
    cout << "Subsets of mask=" << bitset<4>(mask) << " (" << mask << "):\n";
    for (int sub = mask; sub > 0; sub = (sub-1) & mask) {
        cout << "  " << bitset<4>(sub) << " = " << sub << "\n";
    }
    cout << "  0000 = 0 (empty subset)\n";
}

// ========================================
// 5. WORD BREAK / SET COVER with bitmask
//    Find if n elements can be covered by exactly 1 set per element
// ========================================
bool setCoverExact(vector<int>& sets, int target) {
    // Can we combine some sets (OR) to get exactly target?
    int n = sets.size();
    for (int mask = 1; mask < (1<<n); mask++) {
        int combined = 0;
        for (int i = 0; i < n; i++)
            if (mask & (1<<i)) combined |= sets[i];
        if (combined == target) return true;
    }
    return false;
}

int main() {
    cout << "=== PERMUTATIONS (bitmask) of [1,2,3] ===\n";
    vector<int> nums = {1,2,3};
    vector<vector<int>> perms;
    vector<int> cur;
    permBitmask(nums, 0, cur, perms);
    cout << "Found " << perms.size() << " permutations:\n";
    for (auto& p : perms) {
        cout << "  [";
        for(int i=0;i<(int)p.size();i++) cout<<(i?",":"")<<p[i];
        cout << "]\n";
    }

    cout << "\n=== ASSIGNMENT PROBLEM ===\n";
    vector<vector<int>> cost = {{9,2,7,8},{6,4,3,7},{5,8,1,8},{7,6,9,4}};
    assignMinCost = INF;
    assignBitmask(cost, 0, 0, 4, 0);
    cout << "Min assignment cost (4x4): " << assignMinCost << "\n"; // Expected: 13

    cout << "\n=== HAMILTONIAN PATH ===\n";
    // Graph: 0-1-2-3-4 (path graph)
    int n = 5;
    vector<vector<int>> adj(n, vector<int>(n, 0));
    adj[0][1]=adj[1][0]=1; adj[1][2]=adj[2][1]=1;
    adj[2][3]=adj[3][2]=1; adj[3][4]=adj[4][3]=1;
    adj[0][3]=adj[3][0]=1; // extra edge for interest
    vector<int> hPath;
    if (hamiltonianPath(adj, 0, 1<<0, n, hPath)) {
        cout << "Hamiltonian path found: ";
        for(int x:hPath) cout<<x<<" ";
        cout << "\n";
    }

    cout << "\n=== ENUMERATE SUBSETS of 1011 (11) ===\n";
    enumerateSubsets(11);

    cout << "\n=== SET COVER CHECK ===\n";
    vector<int> sets = {0b0011, 0b0101, 0b1010, 0b1100};
    cout << "Can cover 0b1111 (all 4 bits): "
         << boolalpha << setCoverExact(sets, 0b1111) << "\n"; // true (e.g., sets 0+1+3 or 0+2+3)

    return 0;
}
