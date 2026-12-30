/*
=============================================================================
    RECURSION PATTERN 10: MEET IN THE MIDDLE
    Category: Advanced CP
    Type: Search Strategy
=============================================================================
INTUITION:
  Split the search space into TWO HALVES, enumerate each half independently,
  then COMBINE results. Reduces O(2^n) → O(2^(n/2)) by splitting.

  CLASSIC PROBLEM: Subset Sum
    Given n numbers, does any subset sum to target?
    Naive: 2^n subsets.
    Meet in Middle:
      Split into LEFT (first n/2) and RIGHT (second n/2).
      Enumerate all 2^(n/2) subset sums of LEFT → store in set/sorted array.
      Enumerate all 2^(n/2) subset sums of RIGHT.
      For each right sum r: check if (target - r) exists in LEFT sums.
    TC: O(2^(n/2) * n) vs O(2^n).

  For n=40: 2^40 ≈ 10^12 ops (too slow) → 2^20 ≈ 10^6 ops (fast).

  GENERAL PATTERN:
    1. Split problem at midpoint.
    2. Generate all states reachable from START to MID.
    3. Generate all states reachable from END to MID (working backwards).
    4. Find pairs that "meet" at the middle with a valid combination.

  APPLICATIONS:
    - Subset sum with large n
    - Baby-step Giant-step for discrete log
    - 4-sum, 4-subset problems
    - TSP with n up to 40 (combined with DP)

  TC: O(2^(n/2) * n)   SC: O(2^(n/2))
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ========================================
// 1. SUBSET SUM — does any subset equal target?
// ========================================
void generateAllSums(vector<int>& nums, int lo, int hi,
                     ll currentSum, vector<ll>& sums) {
    if (lo > hi) { sums.push_back(currentSum); return; }
    generateAllSums(nums, lo+1, hi, currentSum, sums);           // exclude lo
    generateAllSums(nums, lo+1, hi, currentSum + nums[lo], sums); // include lo
}

bool subsetSumMeetMiddle(vector<int>& nums, ll target) {
    int n = nums.size();
    int mid = n / 2;

    // Enumerate all subset sums of left half
    vector<ll> leftSums;
    generateAllSums(nums, 0, mid-1, 0, leftSums);
    sort(leftSums.begin(), leftSums.end());

    // Enumerate all subset sums of right half, check complement in left
    vector<ll> rightSums;
    generateAllSums(nums, mid, n-1, 0, rightSums);

    for (ll r : rightSums) {
        ll need = target - r;
        if (binary_search(leftSums.begin(), leftSums.end(), need)) return true;
    }
    return false;
}

// ========================================
// 2. COUNT SUBSETS WITH SUM = target
// ========================================
ll countSubsetsMeetMiddle(vector<int>& nums, ll target) {
    int n = nums.size();
    int mid = n / 2;

    vector<ll> leftSums;
    generateAllSums(nums, 0, mid-1, 0, leftSums);
    sort(leftSums.begin(), leftSums.end());

    vector<ll> rightSums;
    generateAllSums(nums, mid, n-1, 0, rightSums);

    ll count = 0;
    for (ll r : rightSums) {
        ll need = target - r;
        auto lo = lower_bound(leftSums.begin(), leftSums.end(), need);
        auto hi = upper_bound(leftSums.begin(), leftSums.end(), need);
        count += hi - lo; // count occurrences of 'need'
    }
    return count;
}

// ========================================
// 3. CLOSEST SUBSET SUM to target
// ========================================
int closestSubsetSum(vector<int>& nums, int target) {
    int n = nums.size();
    int mid = n / 2;

    vector<ll> leftSums;
    generateAllSums(nums, 0, mid-1, 0, leftSums);
    sort(leftSums.begin(), leftSums.end());

    vector<ll> rightSums;
    generateAllSums(nums, mid, n-1, 0, rightSums);

    ll best = LLONG_MAX;
    for (ll r : rightSums) {
        ll need = target - r;
        // Find closest to need in leftSums
        auto it = lower_bound(leftSums.begin(), leftSums.end(), need);
        if (it != leftSums.end()) {
            ll diff = abs((*it + r) - target);
            best = min(best, diff);
        }
        if (it != leftSums.begin()) {
            --it;
            ll diff = abs((*it + r) - target);
            best = min(best, diff);
        }
    }
    return best; // minimum absolute difference from target
}

// ========================================
// 4. COMPARISON: naive vs meet-in-middle call counts
// ========================================
int naiveCalls = 0, meetCalls = 0;

void naiveSubsetSum(vector<int>& nums, int idx, ll sum, ll target) {
    naiveCalls++;
    if (idx == (int)nums.size()) return;
    naiveSubsetSum(nums, idx+1, sum, target);
    naiveSubsetSum(nums, idx+1, sum + nums[idx], target);
}

int main() {
    cout << "=== SUBSET SUM (Meet in Middle) ===\n";
    vector<int> nums1 = {3, 34, 4, 12, 5, 2};
    cout << "Array: [3,34,4,12,5,2]\n";
    cout << "  Target=9:  " << boolalpha << subsetSumMeetMiddle(nums1, 9) << "\n"; // true
    cout << "  Target=30: " << subsetSumMeetMiddle(nums1, 30) << "\n";              // false
    cout << "  Target=15: " << subsetSumMeetMiddle(nums1, 15) << "\n";              // true (3+12)

    cout << "\n=== COUNT SUBSETS ===\n";
    vector<int> nums2 = {1, 2, 3, 4, 5};
    cout << "Array [1,2,3,4,5], target=5: "
         << countSubsetsMeetMiddle(nums2, 5) << " subsets\n"; // 3: {5},{1,4},{2,3}

    cout << "\n=== CLOSEST SUBSET SUM ===\n";
    vector<int> nums3 = {1, 3, 5, 7, 9};
    cout << "Array [1,3,5,7,9], target=16: closest diff = "
         << closestSubsetSum(nums3, 16) << "\n"; // 0 (e.g., 7+9=16)
    cout << "Array [1,3,5,7,9], target=14: closest diff = "
         << closestSubsetSum(nums3, 14) << "\n";

    cout << "\n=== PERFORMANCE COMPARISON ===\n";
    // Larger array to compare call counts
    vector<int> large = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    int n = large.size();
    naiveCalls = 0;
    naiveSubsetSum(large, 0, 0, 50);

    meetCalls = 0;
    vector<ll> ls, rs;
    generateAllSums(large, 0, n/2-1, 0, ls);
    generateAllSums(large, n/2, n-1, 0, rs);
    meetCalls = ls.size() + rs.size();

    cout << "n=" << n << " elements:\n";
    cout << "  Naive recursive calls:   " << naiveCalls << " (2^n=" << (1<<n) << ")\n";
    cout << "  Meet-in-Middle subsets:  " << meetCalls
         << " (2*2^(n/2)=" << 2*(1<<(n/2)) << ")\n";

    return 0;
}
