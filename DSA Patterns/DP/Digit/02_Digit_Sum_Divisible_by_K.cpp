/*
 * Problem:
 * Given integers L, R and K, count numbers in [L, R]
 * whose digit sum is divisible by K.
 *
 * Input:
 * L = 1, R = 20, K = 5
 * Output: 3
 * Numbers whose digit sum is divisible by 5: 5 (5), 14 (5), 19 (10)
 *
 * Intuition:
 * - Extra state: sum = current digit sum modulo K
 * - dp[pos][tight][started][sum] where sum = digit_sum % K
 * - At each position, add digit d to current sum: (sum + d) % K
 * - Base case: if started and sum == 0 → valid number
 * - started needed to exclude 0 itself (digit sum of 0 is 0, divisible by K,
 *   but we usually count positive integers)
 * - count(L,R) = countUpTo(R) - countUpTo(L-1)
 *
 * TC: O(log(R) * 2 * 2 * K * 10) = O(K * log R)
 * SC: O(log(R) * 2 * 2 * K) = O(K * log R)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - State: (pos, tight, started, sum)
 *   sum = running digit sum modulo K so far
 * - When number is complete (pos == len):
 *   valid if started=1 AND sum==0 (digit sum divisible by K)
 * - Transition: try each digit d, update sum = (sum + d) % K
 * - Memo indexed by [pos][tight][started][sum]
 */

string num;
int K;
long long memo[20][2][2][200];  // sum can be 0..K-1, max K=200

long long solve(int pos, int tight, int started, int sum) {
    if (pos == (int)num.size())
        return (started && sum == 0) ? 1 : 0;

    if (memo[pos][tight][started][sum] != -1)
        return memo[pos][tight][started][sum];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);
        // If not started yet and d==0: leading zero, don't add to sum
        int newSum     = newStarted ? (sum + d) % K : 0;

        result += solve(pos + 1, newTight, newStarted, newSum);
    }

    return memo[pos][tight][started][sum] = result;
}

long long countUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(memo, -1, sizeof(memo));
    return solve(0, 1, 0, 0);
}

int main() {
    long long L, R;
    cin >> L >> R >> K;
    cout << countUpTo(R) - countUpTo(L - 1) << "\n";

    /*
     * TC: O(log(R) * 2 * 2 * K * 10)
     * SC: O(log(R) * 4 * K)
     */
}
