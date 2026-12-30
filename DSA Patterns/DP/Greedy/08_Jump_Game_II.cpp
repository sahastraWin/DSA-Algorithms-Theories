/*
 * Problem: Given array arr[] where arr[i] = max jump length from index i,
 * find minimum number of jumps to reach last index.
 * Assume it's always possible to reach the end.
 *
 * Input:
 * arr = [2, 3, 1, 1, 4]
 * Output: 2
 * Jump from index 0 (val=2) → index 1 (val=3) → index 4 (end)
 *
 * Input:
 * arr = [2, 3, 0, 1, 4]
 * Output: 2
 *
 * Intuition (Greedy - O(N)):
 * - Think in terms of "jump levels" (like BFS levels)
 * - curEnd = farthest index reachable with current number of jumps
 * - farthest = farthest index reachable with one more jump
 * - When we reach curEnd → we MUST jump (jumps++)
 *   Update curEnd = farthest (greedy: take the jump that goes farthest)
 * - GREEDY CHOICE: among all positions reachable in current jump,
 *   pick the one that can reach farthest in next jump
 *
 * Intuition (DP - O(N^2) for comparison):
 * - dp[i] = min jumps to reach index i
 * - dp[0] = 0, dp[i] = INF initially
 * - For each j < i: if j + arr[j] >= i: dp[i] = min(dp[i], dp[j]+1)
 * - Greedy is just an O(N) optimization of this DP
 *
 * TC: O(N) greedy, O(N^2) DP
 * SC: O(1) greedy, O(N) DP
 */

#include <bits/stdc++.h>
using namespace std;

// Greedy O(N)
int minJumpsGreedy(vector<int>& arr) {
    int n = arr.size();
    if (n == 1) return 0;

    int jumps = 0, curEnd = 0, farthest = 0;

    for (int i = 0; i < n - 1; i++) {
        // Update farthest reachable from current level
        farthest = max(farthest, i + arr[i]);

        if (i == curEnd) {
            // Must jump now: exhausted current level
            jumps++;
            curEnd = farthest;
            if (curEnd >= n - 1) break;  // reached end
        }
    }
    return jumps;
}

// DP O(N^2) for understanding
int minJumpsDP(vector<int>& arr) {
    int n = arr.size();
    vector<int> dp(n, INT_MAX);
    dp[0] = 0;

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] != INT_MAX && j + arr[j] >= i) {
                dp[i] = min(dp[i], dp[j] + 1);
            }
        }
    }
    return dp[n-1];
}

int main() {
    int n; cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << minJumpsGreedy(arr) << "\n";

    /*
     * TC: O(N) greedy / O(N^2) DP
     * SC: O(1) greedy / O(N) DP
     */
}
