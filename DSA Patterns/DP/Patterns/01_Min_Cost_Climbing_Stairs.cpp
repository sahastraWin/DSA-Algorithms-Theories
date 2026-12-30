#include <bits/stdc++.h>
using namespace std;

int minCostClimbingStairs(vector<int>& cost) {
    int n = cost.size();

    // dp[i] = minimum cost to stand on stair i
    vector<int> dp(n);
    dp[0] = cost[0];
    dp[1] = cost[1];

    for (int i = 2; i < n; i++) {
        dp[i] = cost[i] + min(dp[i - 1], dp[i - 2]);
    }

    // Top can be reached from the last or second-last stair
    return min(dp[n - 1], dp[n - 2]);
}

// Space optimized version: only the last two states matter
int minCostClimbingStairsOptimized(vector<int>& cost) {
    int n = cost.size();
    int prevTwo = cost[0];
    int prevOne = cost[1];

    for (int i = 2; i < n; i++) {
        int current = cost[i] + min(prevOne, prevTwo);
        prevTwo = prevOne;
        prevOne = current;
    }
    return min(prevOne, prevTwo);
}

int main() {
    vector<int> cost = {10, 15, 20, 0};
    cout << "Tabulation : " << minCostClimbingStairs(cost) << "\n";          // 15
    cout << "Optimized  : " << minCostClimbingStairsOptimized(cost) << "\n"; // 15
    return 0;
}

/*
🧠 INTUITION:
To stand on stair i you must have come from i-1 or i-2, so pick the cheaper
of the two and add the cost of stair i. The top is "one step past" the last
stair, so it can be reached from either of the last two stairs.

⏱️ TC / SC:
Tabulation : Time O(n), Space O(n)
Optimized  : Time O(n), Space O(1)
*/
