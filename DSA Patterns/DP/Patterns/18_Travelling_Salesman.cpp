#include <bits/stdc++.h>
using namespace std;

int tsp(vector<vector<int>>& dist) {
    int n = dist.size();
    int FULL = (1 << n) - 1;

    // dp[mask][v] = min cost to be at city v having visited the cities in mask
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX));
    dp[1 << 0][0] = 0;

    for (int mask = 0; mask <= FULL; mask++) {
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] == INT_MAX) continue;
            if (!(mask & (1 << v))) continue;

            for (int u = 0; u < n; u++) {
                if (mask & (1 << u)) continue; // already visited

                int newMask = mask | (1 << u);
                dp[newMask][u] = min(dp[newMask][u], dp[mask][v] + dist[v][u]);
            }
        }
    }

    int answer = INT_MAX;
    for (int v = 0; v < n; v++) {
        if (dp[FULL][v] != INT_MAX) answer = min(answer, dp[FULL][v] + dist[v][0]);
    }
    return answer;
}

int main() {
    vector<vector<int>> dist = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    cout << tsp(dist) << "\n"; // 80
    return 0;
}

/*
🧠 INTUITION:
Which cities are visited (mask) plus where we stand now (v) is all the future
needs to know. The order we took earlier does not matter, only the set and the
current city.

⏱️ TC / SC:
Time O(2^n * n^2), Space O(2^n * n)
*/
