/*
 * Problem:
 * A stepping number is one where adjacent digits differ by exactly 1.
 * Example: 123, 321, 210, 8987 are stepping numbers.
 * Count stepping numbers in [L, R].
 *
 * Input:
 * L = 1, R = 100
 * Output: 26
 * 1-digit (1-9): 9 numbers
 * 2-digit: 10,12,21,23,32,34,43,45,54,56,65,67,76,78,87,89,98 = 17 numbers
 * 100: digits 1,0,0 → |0-0| = 0 → not stepping
 * Total = 9 + 17 = 26
 *
 * Intuition:
 * - Extra state: last digit placed
 * - At each position, digit d must satisfy |d - last| == 1
 *   (or any digit if it's the first digit)
 * - State: (pos, tight, started, last)
 *   last = last digit (0-9), or 10 as sentinel for "not started"
 * - Transition: only allow d where |d - last| == 1 (when started)
 *   When not started: any non-zero digit is fine (first digit)
 *
 * TC: O(log(R) * 2 * 2 * 11 * 10) = O(log R)
 * SC: O(log(R) * 2 * 2 * 11) = O(log R)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - last = last digit placed (10 = haven't started)
 * - When placing digit d at position pos:
 *   → If not started (last==10): any d from 1-9 starts the number
 *     (d=0 is leading zero, skip for started purposes)
 *   → If started: d must satisfy |d - last| == 1 exactly
 * - Count all such valid complete numbers
 */

string num;
long long memo[20][2][2][11];

long long solve(int pos, int tight, int started, int last) {
    if (pos == (int)num.size())
        return started ? 1 : 0;

    if (memo[pos][tight][started][last] != -1)
        return memo[pos][tight][started][last];

    int limit = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        // If started: adjacent digits must differ by exactly 1
        if (started && abs(d - last) != 1) continue;

        // Leading zero: d=0 and not started → still a leading zero, skip
        if (!started && d == 0) continue;
        // Note: we allow d=0 only when started (e.g., 10, 210)

        int newTight   = tight && (d == limit);
        int newStarted = 1;  // we always start here (skipped d==0 above when not started)
        int newLast    = d;

        result += solve(pos + 1, newTight, newStarted, newLast);
    }

    // Also count: leading zero continuation (number hasn't started, place 0)
    // This represents numbers with fewer digits (e.g., 05 = 5)
    if (!started) {
        // Try leading zero: number hasn't started
        // tight becomes 0 if digit[pos] > 0, else stays tight
        int newTight = tight && (num[pos] == '0');
        result += solve(pos + 1, newTight, 0, 10);
    }

    return memo[pos][tight][started][last] = result;
}

long long countUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(memo, -1, sizeof(memo));
    // Start with not-started state, last=10 (sentinel)
    return solve(0, 1, 0, 10);
}

// Cleaner version without the leading zero split:
long long memo2[20][2][2][11];
string num2;

long long solve2(int pos, int tight, int started, int last) {
    if (pos == (int)num2.size())
        return started ? 1 : 0;

    if (memo2[pos][tight][started][last] != -1)
        return memo2[pos][tight][started][last];

    int limit = tight ? (num2[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= limit; d++) {
        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);

        if (!started && d == 0) {
            // Leading zero: carry on without constraint
            result += solve2(pos + 1, newTight, 0, 10);
            continue;
        }
        // Started or starting now with d != 0
        // If already started: must satisfy |d - last| == 1
        if (started && abs(d - last) != 1) continue;

        result += solve2(pos + 1, newTight, newStarted, d);
    }

    return memo2[pos][tight][started][last] = result;
}

long long countUpTo2(long long N) {
    if (N < 0) return 0;
    num2 = to_string(N);
    memset(memo2, -1, sizeof(memo2));
    return solve2(0, 1, 0, 10);
}

int main() {
    long long L, R;
    cin >> L >> R;
    cout << countUpTo2(R) - countUpTo2(L - 1) << "\n";

    /*
     * TC: O(log(R) * 2 * 2 * 11 * 10) = O(log R)
     * SC: O(log(R) * 44) = O(log R)
     */
}
