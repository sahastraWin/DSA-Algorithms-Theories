/*
 * Problem:
 * Given array arr[] of N integers and constraints:
 * Find the longest subsequence such that:
 * 1. It is strictly increasing
 * 2. The sum of elements is <= S
 * 3. The count of odd numbers in it is <= P
 *
 * Input:
 * N=6, S=20, P=2
 * arr = [1, 3, 5, 2, 4, 6]
 *
 * Output: 4
 * Subsequence [1,2,4,6]: increasing ✓, sum=13<=20 ✓, odds=1(just 1)<=2 ✓, length=4 ✓
 * Can we get 5? [1,2,4,6,...] only 4 elements increasing from this array
 * [1,3,4,6]: increasing? 1<3<4<6 ✓, sum=14<=20 ✓, odds=2<=2 ✓, length=4
 * [1,2,4,6]: length 4. [1,3,5,...]: 1+3+5=9, need 4th > 5: none in array.
 * Seems max is 4.
 *
 * Intuition:
 * - 3D DP: dp[i][s][p] = length of longest valid subsequence
 *   ending at index i, with sum exactly s, and p odd numbers used
 * - This is too large: i up to N, s up to S, p up to P
 * - Better: dp[i][p] = minimum sum to achieve longest IS of length i
 *   using at most p odd numbers (length encoded differently)
 * - PRACTICAL: dp[i][s][p] where i=current index, s=sum used, p=odds used
 *   dp[i][s][p] = max length of valid subseq ending at arr[i],
 *                 with sum s (including arr[i]), p odds (including arr[i])
 * - For each i, iterate all j < i where arr[j] < arr[i]:
 *   extend dp[j][s-arr[i]][p - (arr[i]%2)]
 *
 * TC: O(N^2 * S * P)
 * SC: O(N * S * P)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - dp[i][s][p] = longest increasing subsequence ENDING at arr[i],
 *   where total sum = s, total odd count = p
 * - For every j < i with arr[j] < arr[i]:
 *   If arr[i] is odd: dp[i][s][p] from dp[j][s-arr[i]][p-1]
 *   If arr[i] is even: dp[i][s][p] from dp[j][s-arr[i]][p]
 * - Base: dp[i][arr[i]][arr[i]%2] = 1 (subsequence of just arr[i])
 * - Answer: max over all valid (i,s,p) of dp[i][s][p]
 * - Space: use 3D array, feasible if N<=100, S<=100, P<=10
 */

int multiConstraintLIS(vector<int>& arr, int S, int P) {
    int n = arr.size();
    // dp[i][s][p] = max length of valid subseq ending at arr[i],
    //               sum = s, odd count = p
    // s ranges 0..S, p ranges 0..P
    vector<vector<vector<int>>> dp(n,
        vector<vector<int>>(S + 1, vector<int>(P + 1, 0)));

    int ans = 0;

    for (int i = 0; i < n; i++) {
        int ai = arr[i];
        if (ai > S) continue;  // single element already exceeds sum limit

        int isOdd = ai % 2;
        if (isOdd > P) continue;  // too many odds

        // Base: subsequence containing only arr[i]
        dp[i][ai][isOdd] = 1;

        // Extend from all j < i where arr[j] < arr[i]
        for (int j = 0; j < i; j++) {
            if (arr[j] >= arr[i]) continue;  // not increasing

            for (int s = ai; s <= S; s++) {
                int ps = s - ai;  // sum before adding arr[i]
                for (int p = isOdd; p <= P; p++) {
                    int pp = p - isOdd;  // odd count before adding arr[i]
                    if (dp[j][ps][pp] == 0) continue;
                    dp[i][s][p] = max(dp[i][s][p], dp[j][ps][pp] + 1);
                }
            }
        }

        // Track global answer
        for (int s = 0; s <= S; s++)
            for (int p = 0; p <= P; p++)
                ans = max(ans, dp[i][s][p]);
    }
    return ans;
}

int main() {
    int n, S, P;
    cin >> n >> S >> P;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << multiConstraintLIS(arr, S, P) << "\n";

    /*
     * TC: O(N^2 * S * P)
     * SC: O(N * S * P)
     */
}
