/*
 * Jump Game Variants - Greedy on Arrays
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool canJump(vector<int>& nums) {
    int maxReach = 0;  // farthest index reachable so far

    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > maxReach) return false;  // can't reach index i
        maxReach = max(maxReach, i + nums[i]);
    }

    return true;
}
// nums = [2,3,1,1,4] → true
// nums = [3,2,1,0,4] → false (stuck at index 3)

int jump(vector<int>& nums) {
    int n = nums.size();
    int jumps = 0;
    int currEnd = 0;   // end of current jump's reach
    int farthest = 0;  // farthest reachable in next jump

    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + nums[i]);

        if (i == currEnd) {
            // We've exhausted current jump's range — must jump
            jumps++;
            currEnd = farthest;

            if (currEnd >= n - 1) break;
        }
    }

    return jumps;
}
// nums = [2,3,1,1,4] → 2 jumps
// Dry run:
// i=0: farthest=max(0,0+2)=2. i==currEnd(0) → jump! jumps=1, currEnd=2
// i=1: farthest=max(2,1+3)=4. i≠currEnd
// i=2: farthest=max(4,2+1)=4. i==currEnd(2) → jump! jumps=2, currEnd=4 ≥ 4 → break
// Answer: 2 ✅

int main() {
    vector<int> a = {2, 3, 1, 1, 4}, b = {3, 2, 1, 0, 4};
    assert(canJump(a) && !canJump(b));
    assert(jump(a) == 2);
    cout << "Jump Game Variants: all checks passed\n";
    return 0;
}
