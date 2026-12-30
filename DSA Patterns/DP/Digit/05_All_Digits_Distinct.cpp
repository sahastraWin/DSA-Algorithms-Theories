/*
 * Problem:
 * Count numbers in [L, R] where all digits are distinct
 * (no digit appears more than once).
 * Example: 123 is valid, 112 is NOT (1 appears twice).
 *
 * Input:
 * L = 1, R = 20
 * Output: 19  (only 11 is invalid → 20 - 1 = 19)
 *
 * Input:
 * L = 1, R = 100
 * Output: 90  (invalid: 11,22,33,44,55,66,77,88,99 and 100 → 100 - 10 = 90)
 *
 * Intuition:
 * - Extra state: bitmask of which digits (0-9) have been used so far
 * - State: (pos, tight, started, usedMask)
 *   usedMask: bit d set = digit d has been used
 * - At each position, try digit d:
 *   if (usedMask >> d) & 1 → digit d already used → SKIP
 * - For leading zeros: if not started and d==0 → don't set bit 0 in mask
 *   (leading 0s don't count as using digit 0)
 *   For this problem: 10 has digits 1 and 0, both distinct → valid
 *   But 01 (with leading zero) is just 1 → fine
 *   Treat leading zeros carefully: only mark digit as used when started
 *
 * TC: O(log(R) * 2 * 2 * 2^10 * 10) = O(1024 * log R)
 * SC: O(log(R) * 2 * 2 * 1024) = O(1024 * log R)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - usedMask is a 10-bit mask: bit d set means digit d is already used
 * - When we place digit d at current position:
 *   → If d is in usedMask and we've started: INVALID, skip
 *   → If not started and d==0: leading zero, don't set bit, keep usedMask same
 *   → Otherwise: set bit d in usedMask
 * - This ensures all digits in the final number are distinct
 * - Memo: memo[pos][tight][started][usedMask]
 */

string num;
long long memo[20][2][2][1024];

long long solve(int pos, int tight, int started, int usedMask) {
    if (pos == (int)num.size())
        return started ? 1 : 0;

    if (memo[pos][tight][started][usedMask] != -1)
        return memo[pos][tight][started][usedMask];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        // If started and digit already used → skip
        if (started && (usedMask >> d) & 1) continue;

        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);
        // Only mark digit used if we've started (ignore leading zeros)
        int newMask    = (newStarted) ? (usedMask | (1 << d)) : usedMask;

        result += solve(pos + 1, newTight, newStarted, newMask);
    }

    return memo[pos][tight][started][usedMask] = result;
}

long long countUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(memo, -1, sizeof(memo));
    return solve(0, 1, 0, 0);
}

int main() {
    long long L, R;
    cin >> L >> R;
    cout << countUpTo(R) - countUpTo(L - 1) << "\n";

    /*
     * TC: O(log(R) * 2 * 2 * 1024 * 10) ≈ O(40000 * log R)
     * SC: O(log(R) * 4 * 1024) ≈ O(4096 * log R)
     */
}
