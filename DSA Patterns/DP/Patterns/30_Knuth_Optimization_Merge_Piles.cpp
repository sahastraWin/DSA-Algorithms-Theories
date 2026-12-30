#include <bits/stdc++.h>
using namespace std;

long long knuthOptimization(vector<int>& piles) {
    int n = piles.size();

    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + piles[i];

    vector<vector<long long>> dp(n, vector<long long>(n, 0));
    vector<vector<int>> opt(n, vector<int>(n, 0)); // best split point

    for (int i = 0; i < n; i++) opt[i][i] = i;

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;

            // Knuth bounds: opt[i][j-1] <= opt[i][j] <= opt[i+1][j]
            int low = opt[i][j - 1];
            int high = min(opt[i + 1][j], j - 1);

            for (int k = low; k <= high; k++) {
                long long total = dp[i][k] + dp[k + 1][j] + (prefix[j + 1] - prefix[i]);
                if (total < dp[i][j]) {
                    dp[i][j] = total;
                    opt[i][j] = k;
                }
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    vector<int> piles = {3, 4, 5, 6};
    cout << knuthOptimization(piles) << "\n"; // 36
    return 0;
}

/*
🧠 INTUITION:
When the cost function behaves "nicely" (quadrangle inequality), the best split
point never moves backward as the interval grows. So instead of scanning every
k in [i, j-1], we only scan between the two neighbouring optima. Summed over a
whole diagonal, the scan ranges telescope to O(n).

⏱️ TC / SC:
Time O(n^2) (vs O(n^3)), Space O(n^2)
*/
