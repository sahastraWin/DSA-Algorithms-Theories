/*
 * Problem:
 * Count integers in [L, R] that are divisible by K.
 * (Without using R/K - L/K formula — use Digit DP to understand the pattern)
 *
 * Input:
 * L = 1, R = 20, K = 3
 * Output: 6  (3,6,9,12,15,18)
 *
 * Intuition:
 * - Extra state: current number mod K (the remainder so far)
 * - As we build the number digit by digit:
 *   if current number so far = X, and we add digit d at the right:
 *   new number = X * 10 + d
 *   new remainder = (X * 10 + d) % K = (rem * 10 + d) % K
 * - State: (pos, tight, started, rem)
 *   rem = value of number formed so far modulo K
 * - Base: if started and rem == 0 → divisible by K → count it
 * - This works for any K (especially when K doesn't divide 10^k nicely)
 *
 * NOTE: For simple divisibility, R/K - (L-1)/K is O(1).
 * Digit DP shines when combined with OTHER digit constraints.
 * E.g., "divisible by K AND digit sum divisible by M AND no digit 4"
 *
 * TC: O(log(R) * 2 * 2 * K * 10)
 * SC: O(log(R) * 2 * 2 * K)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - rem = (number built so far) % K
 * - When we append digit d: rem = (rem * 10 + d) % K
 * - This transition is O(1) per digit
 * - Base case: if started=1 and rem==0 → valid (divisible by K)
 * - started ensures we don't count 0 as a valid number
 *   (or count it if problem asks for non-negative integers)
 */

string num;
int K;
long long memo[20][2][2][10001];  // rem up to K-1, max K=10000

long long solve(int pos, int tight, int started, int rem) {
    if (pos == (int)num.size())
        return (started && rem == 0) ? 1 : 0;

    if (memo[pos][tight][started][rem] != -1)
        return memo[pos][tight][started][rem];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);
        // Update remainder: if not started and d==0, remain 0
        int newRem     = newStarted ? (rem * 10 + d) % K : 0;

        result += solve(pos + 1, newTight, newStarted, newRem);
    }

    return memo[pos][tight][started][rem] = result;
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
