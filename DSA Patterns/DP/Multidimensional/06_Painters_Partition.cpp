/*
 * Problem:
 * Given N books with pages[] array and K painters/students.
 * Partition books into K contiguous groups.
 * Each painter paints contiguous books.
 * Minimize the maximum pages any single painter gets.
 * (Classic: allocate books to K students, minimize max load)
 *
 * Input:
 * N=4, K=2
 * pages = [10, 20, 30, 40]
 *
 * Output: 60
 * Best split: [10,20,30] | [40] → sums 60 and 40, max = 60
 * [10,20] | [30,40] → max = 70,  [10] | [20,30,40] → max = 90
 *
 * Intuition (3D DP):
 * - dp[i][k] = minimum of (maximum sum) when splitting pages[0..i-1]
 *              into exactly k contiguous groups
 * - Transition: try all split points j for last group:
 *   last group = pages[j..i-1], sum = prefix[i] - prefix[j]
 *   dp[i][k] = min over j of max(dp[j][k-1], sum(j..i-1))
 * - Base: dp[i][1] = prefix[i] (one painter gets all first i books)
 * - Answer: dp[N][K]
 *
 * ALTERNATIVE (Binary Search O(N log Sum)):
 * Binary search on answer (max pages), greedy check feasibility.
 * This is faster but DP approach shows the multidimensional pattern.
 *
 * TC (DP): O(N^2 * K)
 * SC (DP): O(N * K)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i][k] = min possible max-sum when dividing pages[0..i-1] into k groups
 * - For the last group ending at i, it started at some j:
 *   last group sum = prefix[i] - prefix[j]
 *   previous groups: dp[j][k-1]
 *   cost of this partition = max(dp[j][k-1], prefix[i]-prefix[j])
 * - Minimize over all valid j
 * - Base: dp[0][0] = 0 (empty partition)
 *         dp[i][1] = prefix[i] (all books to one painter)
 */

int paintersPartition(vector<int>& pages, int K) {
    int n = pages.size();
    const int INF = 1e9;

    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i+1] = prefix[i] + pages[i];

    // dp[i][k] = min of max-sum, first i books into k groups
    vector<vector<int>> dp(n + 1, vector<int>(K + 1, INF));
    dp[0][0] = 0;

    for (int k = 1; k <= K; k++) {
        for (int i = k; i <= n; i++) {  // need at least k books for k groups
            for (int j = k - 1; j < i; j++) {
                if (dp[j][k-1] == INF) continue;
                int lastGroup = prefix[i] - prefix[j];
                int cost = max(dp[j][k-1], lastGroup);
                dp[i][k] = min(dp[i][k], cost);
            }
        }
    }
    return dp[n][K];
}

// Binary Search approach for comparison
bool canAllocate(vector<int>& pages, int K, int maxPages) {
    int painters = 1, curSum = 0;
    for (int p : pages) {
        if (p > maxPages) return false;
        if (curSum + p > maxPages) { painters++; curSum = p; }
        else curSum += p;
    }
    return painters <= K;
}

int paintersBS(vector<int>& pages, int K) {
    int lo = *max_element(pages.begin(), pages.end());
    int hi = 0;
    for (int p : pages) hi += p;

    int ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canAllocate(pages, K, mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    return ans;
}

int main() {
    int n, K;
    cin >> n >> K;
    vector<int> pages(n);
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << paintersPartition(pages, K) << "\n";
    cout << paintersBS(pages, K) << "\n";

    /*
     * TC (DP): O(N^2 * K)
     * SC (DP): O(N * K)
     * TC (BS): O(N * log(Sum))
     * SC (BS): O(1)
     */
}
