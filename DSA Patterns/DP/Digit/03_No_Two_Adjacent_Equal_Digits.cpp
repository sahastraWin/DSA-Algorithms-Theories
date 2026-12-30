/*
 * Problem:
 * Count integers in [L, R] such that no two adjacent
 * digits are the same.
 * (e.g., 1234 is valid, 1123 is NOT because "11" has adjacent same digits)
 *
 * Input:
 * L = 1, R = 100
 * Output: 90
 * Invalid: 11,22,33,44,55,66,77,88,99 and 100 (its last two digits are equal)
 * So 100 - 10 = 90
 *
 * Intuition:
 * - Extra state: last digit placed (to check if current == last)
 * - State: (pos, tight, started, last)
 *   last = last digit placed (-1 if not started yet)
 * - At each position, try digit d:
 *   if started and d == last → SKIP (adjacent same digits)
 * - When not started (leading zero phase), last = -1
 *   first real digit sets last
 *
 * TC: O(log(R) * 2 * 2 * 11 * 10) = O(log R)
 *     (last has 11 values: -1 and 0-9)
 * SC: O(log(R) * 2 * 2 * 11) = O(log R)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - State: (pos, tight, started, last)
 *   last = last digit placed (0-9), or 10 as sentinel for "not started"
 * - At each step: if started and d == last → invalid, skip
 * - If not started (last==10): any digit is fine (starting the number)
 * - When not started and d==0: still leading zero, last stays 10
 * - When not started and d!=0: number starts, last becomes d
 */

string num;
long long memo[20][2][2][11];
// last: 0-9 = actual last digit, 10 = not started

long long solve(int pos, int tight, int started, int last) {
    if (pos == (int)num.size())
        return started ? 1 : 0;

    if (memo[pos][tight][started][last] != -1)
        return memo[pos][tight][started][last];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        // Skip if this digit equals the previous digit (adjacent same)
        if (started && d == last) continue;

        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);
        // If d==0 and not started: still leading zero, last stays 10
        int newLast    = (d == 0 && !started) ? 10 : d;

        result += solve(pos + 1, newTight, newStarted, newLast);
    }

    return memo[pos][tight][started][last] = result;
}

long long countUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(memo, -1, sizeof(memo));
    return solve(0, 1, 0, 10);  // 10 = no last digit yet
}

int main() {
    long long L, R;
    cin >> L >> R;
    cout << countUpTo(R) - countUpTo(L - 1) << "\n";

    /*
     * TC: O(log(R) * 2 * 2 * 11 * 10) = O(log R)
     * SC: O(log(R) * 44) = O(log R)
     */
}
