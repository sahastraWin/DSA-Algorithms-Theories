/*
 * Problem:
 * Count integers in [L, R] that have exactly K non-zero digits.
 * Example: K=2, number=1200 → non-zero digits: 1,2 → count=2 ✓
 *          number=1020 → non-zero digits: 1,2 → count=2 ✓
 *          number=1000 → non-zero digits: 1 → count=1 ✗
 *
 * Input:
 * L=1, R=100, K=2
 * Output: 81
 * Two-digit numbers with both digits non-zero: 9 * 9 = 81
 * 100 has only one non-zero digit, so it does not count
 *
 * Intuition:
 * - Extra state: count of non-zero digits placed so far
 * - State: (pos, tight, started, nonZeroCount)
 * - At each position, if d != 0: increment nonZeroCount
 * - Base: if started and nonZeroCount == K → valid
 * - nonZeroCount can be at most min(pos, K) → state space manageable
 *
 * TC: O(log(R) * 2 * 2 * (K+1) * 10)
 * SC: O(log(R) * 4 * (K+1))
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - nonZero = count of non-zero digits placed so far
 * - Increment nonZero when we place d != 0 (and we've started)
 * - At base: valid if started=1 and nonZero == K
 * - Early pruning: if nonZero > K → already invalid, return 0
 *   if nonZero + (remaining positions) < K → can't reach K, return 0
 *   (these are implicit in the DP structure)
 */

string num;
int K;
long long memo[20][2][2][20];  // nonZero up to 19 (max digits)

long long solve(int pos, int tight, int started, int nonZero) {
    if (nonZero > K) return 0;  // exceeded K non-zero digits

    if (pos == (int)num.size())
        return (started && nonZero == K) ? 1 : 0;

    if (memo[pos][tight][started][nonZero] != -1)
        return memo[pos][tight][started][nonZero];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        int newTight    = tight && (d == limit);
        int newStarted  = started || (d != 0);
        // Only count non-zero digits after number has started
        int newNonZero  = nonZero + (newStarted && d != 0 ? 1 : 0);

        result += solve(pos + 1, newTight, newStarted, newNonZero);
    }

    return memo[pos][tight][started][nonZero] = result;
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
     * TC: O(log(R) * 2 * 2 * (K+1) * 10)
     * SC: O(log(R) * 4 * (K+1))
     */
}
