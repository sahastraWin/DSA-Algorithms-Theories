#include <bits/stdc++.h>
using namespace std;

int mergeStones(vector<int>& stones, int k) {
    int n = stones.size();
    if ((n - 1) % (k - 1) != 0) return -1;

    // prefix[i] = sum of stones[0..i-1]
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];

    // dp[i][j] = min cost to merge stones[i..j] into as few piles as possible
    vector<vector<int>> dp(n, vector<int>(n, 0));

    for (int len = k; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;

            // Left part becomes 1 pile, so step the split by (k - 1)
            for (int mid = i; mid < j; mid += (k - 1)) {
                dp[i][j] = min(dp[i][j], dp[i][mid] + dp[mid + 1][j]);
            }

            // If this whole segment can collapse into exactly 1 pile, pay its sum
            if ((len - 1) % (k - 1) == 0) {
                dp[i][j] += prefix[j + 1] - prefix[i];
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    vector<int> stones = {3, 2, 4, 1};
    cout << mergeStones(stones, 2) << "\n"; // 20

    vector<int> stonesTwo = {3, 5, 1, 2, 6};
    cout << mergeStones(stonesTwo, 3) << "\n"; // 25
    return 0;
}

/*
🧠 INTUITION:
dp[i][j] stores the cost of reducing [i..j] as far as possible. Splitting at
mid (stepping by k-1) means the left side collapses into a single pile and
the right side holds the remaining piles. The segment sum is paid only when
the whole segment becomes one pile, because that is the final K-way merge.

⏱️ TC / SC:
Time O(n^3 / k), Space O(n^2)
*/
