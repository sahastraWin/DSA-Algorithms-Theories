/*
 * Problem:
 * Given two integers L and R, count how many integers
 * in the range [L, R] do NOT contain the digit 4.
 *
 * Input:
 * L = 1, R = 20
 * Output: 18
 * (Only 4 and 14 contain digit 4, so 20-2 = 18)
 *
 * Input:
 * L = 1, R = 100
 * Output: 81
 *
 * Intuition:
 * - Build number digit by digit, left to right
 * - At each position, try digits 0-9 EXCEPT 4
 * - tight=1 means we are bounded by N's prefix
 *   so we can only go up to digit[pos] at this position
 * - tight=0 means we're already below N, can use 0-9 (except 4)
 * - started handles leading zeros (000017 = 17, leading 0s don't count)
 * - State: (pos, tight, started) — no extra state needed
 * - count(L,R) = countUpTo(R) - countUpTo(L-1)
 *
 * TC: O(log(R) * 2 * 2 * 10) = O(log R)
 * SC: O(log(R) * 2 * 2) = O(log R)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - solve(pos, tight, started):
 *   pos     = current digit index (0-based, left to right)
 *   tight   = 1 if number formed so far equals prefix of N
 *             (constrains next digit to be <= digit[pos])
 *   started = 1 if we have placed at least one non-zero digit
 *             (handles leading zeros: "04" should be treated as "4")
 * - At each step try digit d from 0 to limit (limit=digit[pos] if tight else 9)
 * - SKIP d=4 (the forbidden digit)
 * - Accumulate count of valid complete numbers
 */

string num;
long long memo[20][2][2];

long long solve(int pos, int tight, int started) {
    if (pos == (int)num.size())
        return started ? 1 : 0;  // valid complete number if it has started

    if (memo[pos][tight][started] != -1)
        return memo[pos][tight][started];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        if (d == 4) continue;  // skip digit 4

        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);

        result += solve(pos + 1, newTight, newStarted);
    }

    return memo[pos][tight][started] = result;
}

long long countUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(memo, -1, sizeof(memo));
    return solve(0, 1, 0);
}

int main() {
    long long L, R;
    cin >> L >> R;
    cout << countUpTo(R) - countUpTo(L - 1) << "\n";

    /*
     * TC: O(log(R) * 2 * 2 * 10) = O(log R)
     * SC: O(log(R) * 4) = O(log R)
     */
}
